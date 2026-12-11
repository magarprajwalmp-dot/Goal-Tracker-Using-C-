#include <stdio.h>
#include <string.h>
#include "savings.h"

// Create a new savings goal
void createGoal(SavingsGoal *goal)
{
    if (goal->goalCreated == 1)
    {
        printf("A savings goal already exists!\n");
        printf("Reset the existing goal before creating another.\n");
        return;
    }

    printf("Enter the Goal: ");

    // Consume leftover newline from previous scanf
    getchar();

    if (fgets(goal->goalName, 50, stdin) == NULL)
    {
        printf("Unable to read goal name!\n");
        return;
    }

    goal->goalName[strcspn(goal->goalName, "\n")] = '\0';

    if (strlen(goal->goalName) == 0)
    {
        printf("Goal name cannot be empty!\n");
        return;
    }

    printf("Enter the target amount: ");

    if (scanf("%lf", &goal->targetAmount) != 1)
    {
        printf("Invalid amount!\n");
        goal->targetAmount = 0;
        return;
    }

    if (goal->targetAmount <= 0)
    {
        printf("Entered amount is invalid!\n");
        goal->targetAmount = 0;
        return;
    }

    goal->savedAmount = 0;
    goal->goalCreated = 1;

    saveGoal(goal);

    printf("Goal created successfully!\n");
}


// Add savings to the goal
void addSavings(SavingsGoal *goal)
{
    double contribution;
    FILE *fp;

    if (goal->goalCreated == 0)
    {
        printf("No savings goal found!\n");
        return;
    }

    printf("Enter contribution amount: ");

    if (scanf("%lf", &contribution) != 1)
    {
        printf("Invalid input!\n");
        return;
    }

    if (contribution <= 0)
    {
        printf("Invalid contribution!\n");
        return;
    }

    // Open transaction file in append mode
    fp = fopen("transactions.txt", "a");

    if (fp == NULL)
    {
        printf("Unable to save transaction history!\n");
        return;
    }

    fprintf(fp, "%.2lf\n", contribution);
    fclose(fp);

    // Update total savings only after recording transaction
    goal->savedAmount += contribution;

    saveGoal(goal);

    printf("Savings added successfully!\n");
    printf("Total saved: %.2lf\n", goal->savedAmount);
}


// View savings details
void viewDetails(SavingsGoal *goal)
{
    double remaining;

    if (goal->goalCreated == 0)
    {
        printf("No goal found!\n");
        return;
    }

    remaining = goal->targetAmount - goal->savedAmount;

    if (remaining < 0)
    {
        remaining = 0;
    }

    printf("\n===== GOAL DETAILS =====\n");
    printf("Goal: %s\n", goal->goalName);
    printf("Target: %.2lf\n", goal->targetAmount);
    printf("Saved: %.2lf\n", goal->savedAmount);
    printf("Remaining: %.2lf\n", remaining);
}


// Check goal progress
void checkProgress(SavingsGoal *goal)
{
    double progress;

    if (goal->goalCreated == 0)
    {
        printf("No goal found!\n");
        return;
    }

    progress = (goal->savedAmount / goal->targetAmount) * 100;

    printf("\n===== GOAL PROGRESS =====\n");
    printf("Goal Progress: %.2lf%%\n", progress);

    if (goal->savedAmount >= goal->targetAmount)
    {
        printf("Congratulations! Goal completed!\n");
    }
    else
    {
        printf("Goal is still in progress.\n");
    }
}


// View transaction history
void viewHistory(void)
{
    FILE *fp;
    double amount;

    fp = fopen("transactions.txt", "r");

    if (fp == NULL)
    {
        printf("No transaction history found!\n");
        return;
    }

    printf("\n===== TRANSACTION HISTORY =====\n");

    while (fscanf(fp, "%lf", &amount) == 1)
    {
        printf("Contribution: %.2lf\n", amount);
    }

    fclose(fp);
}


// Reset current savings
void resetSavings(SavingsGoal *goal)
{
    char confirmation;

    if (goal->goalCreated == 0)
    {
        printf("No goal found!\n");
        return;
    }

    printf("Are you sure you want to reset savings? (Y/N): ");

    if (scanf(" %c", &confirmation) != 1)
    {
        printf("Invalid input!\n");
        return;
    }

    if (confirmation == 'Y' || confirmation == 'y')
    {
        goal->savedAmount = 0;

        saveGoal(goal);

        printf("Savings reset successfully!\n");
        printf("Transaction history has been preserved.\n");
    }
    else
    {
        printf("Reset cancelled.\n");
    }
}


// Save goal data to file
void saveGoal(SavingsGoal *goal)
{
    FILE *fp;

    fp = fopen("goals.txt", "w");

    if (fp == NULL)
    {
        printf("Unable to save goal!\n");
        return;
    }

    fprintf(fp, "%s\n", goal->goalName);
    fprintf(fp, "%.2lf\n", goal->targetAmount);
    fprintf(fp, "%.2lf\n", goal->savedAmount);
    fprintf(fp, "%d\n", goal->goalCreated);

    fclose(fp);
}


// Load previously saved goal data
void loadGoal(SavingsGoal *goal)
{
    FILE *fp;

    fp = fopen("goals.txt", "r");

    if (fp == NULL)
    {
        goal->goalName[0] = '\0';
        goal->targetAmount = 0;
        goal->savedAmount = 0;
        goal->goalCreated = 0;

        return;
    }

    if (fgets(goal->goalName, 50, fp) == NULL ||
        fscanf(fp, "%lf", &goal->targetAmount) != 1 ||
        fscanf(fp, "%lf", &goal->savedAmount) != 1 ||
        fscanf(fp, "%d", &goal->goalCreated) != 1)
    {
        // Initialize values if file data is invalid
        goal->goalName[0] = '\0';
        goal->targetAmount = 0;
        goal->savedAmount = 0;
        goal->goalCreated = 0;
    }
    else
    {
        goal->goalName[strcspn(goal->goalName, "\n")] = '\0';

        if (goal->targetAmount <= 0 ||
            goal->savedAmount < 0 ||
            (goal->goalCreated != 0 && goal->goalCreated != 1))
        {
            goal->goalName[0] = '\0';
            goal->targetAmount = 0;
            goal->savedAmount = 0;
            goal->goalCreated = 0;
        }
    }

    fclose(fp);
}