#include <stdio.h>
#include <string.h>

#define MAX_EXPENSES 100

struct expense
{
    int id;
    char date[11];
    char category[20];
    double amount;
    char note[50];
};

int readLine(char buffer[], int size)
{
    if (fgets(buffer, size, stdin) == NULL)
    {
        buffer[0] = '\0';
        return 0;
    }

    int len = strlen(buffer);

    if (len > 0 && buffer[len - 1] == '\n')
    {
        buffer[len - 1] = '\0';
    }
    else
    {
        int c;
        while ((c = getchar()) != '\n' && c != EOF)
            ;
    }

    return 1;
}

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