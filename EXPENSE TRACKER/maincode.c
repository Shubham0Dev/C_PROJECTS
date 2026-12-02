#include <stdio.h>

struct expense
{
    char category[20];
    double amount;
};

void printExpense(struct expense e)
{
    printf("%-15s %8.2f\n", e.category, e.amount);
}

int main()
{
    struct expense list[3];
    double total = 0;

    for (int i = 0; i < 3; i++)
    {
        printf("Expense %d category: ", i + 1);
        scanf("%19s", list[i].category);

        printf("Expense %d amount: ", i + 1);
        scanf("%lf", &list[i].amount);
    }

    printf("\n--- ALL EXPENSES ---\n");

    for (int i = 0; i < 3; i++)
    {
        printExpense(list[i]);
        total += list[i].amount;
    }

    printf("--------------------\n");
    printf("%-15s %8.2f\n", "TOTAL", total);

    return 0;
}