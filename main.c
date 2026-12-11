
#include <stdio.h>
#include "savings.h"

int main(void) {

    SavingsGoal goal;
    int choice;

    // Load previously saved data
    loadGoal(&goal);

    do {
        printf("\n===== SAVINGS GOAL TRACKER =====\n");
        printf("1. Create Savings Goal\n");
        printf("2. Add Savings\n");
        printf("3. View Savings Details\n");
        printf("4. View Transaction History\n");
        printf("5. Check Goal Progress\n");
        printf("6. Reset Savings\n");
        printf("0. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {

            case 1:
                createGoal(&goal);
                break;

            case 2:
                addSavings(&goal);
                break;

            case 3:
                viewDetails(&goal);
                break;

            case 4:
                viewHistory();
                break;

            case 5:
                checkProgress(&goal);
                break;

            case 6:
                resetSavings(&goal);
                break;

            case 0:
                saveGoal(&goal);
                printf("Thank you for using the tracker!\n");
                break;

            default:
                printf("Invalid choice!\n");
        }

    } while(choice != 0);

    return 0;
}
