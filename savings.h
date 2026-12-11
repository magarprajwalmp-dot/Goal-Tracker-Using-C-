
#ifndef SAVINGS_H
#define SAVINGS_H

// Structure declaration
typedef struct
{
    char goalName[50];
    double targetAmount;
    double savedAmount;
    int goalCreated;
} SavingsGoal;

// Function declarations
void createGoal(SavingsGoal *goal);
void addSavings(SavingsGoal *goal);
void viewDetails(SavingsGoal *goal);
void viewHistory(void);
void checkProgress(SavingsGoal *goal);
void resetSavings(SavingsGoal *goal);

void saveGoal(SavingsGoal *goal);
void loadGoal(SavingsGoal *goal);

#endif
