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

int main()
{
    struct expense list[MAX_EXPENSES];
    int choice = -1;
    int count = 0;
    int nextId = 1;
    char line[50];

    while (choice != 0)
    {
        printf("\n--- EXPENSE TRACKER ---\n");
        printf("1. Add expenses\n");
        printf("2. View all expenses\n");
        printf("0. Exit\n");
        printf("> Choose: ");

        if (!readLine(line, sizeof(line)))
        {
            break;
        }

        if (sscanf(line, "%d", &choice) != 1)
        {
            choice = -1;
        }

        if (choice == 1)
        {
            if (count >= MAX_EXPENSES)
            {
                printf("LIST IS FULL\n");
            }

            else
            {
                list[count].id = nextId;

                printf("Date (YYYY-MM-DD) : ");
                readLine(list[count].date, sizeof(list[count].date));

                printf("Category: ");
                readLine(list[count].category, sizeof(list[count].category));

                printf("Amount: ");
                readLine(line, sizeof(line));
                list[count].amount = 0;
                sscanf(line, "%lf", &list[count].amount);

                printf("Note: ");
                readLine(list[count].note, sizeof(list[count].note));

                nextId++;
                count++;
                printf("Expenses added!\n");
            }
        }

        else if (choice == 2)
        {
            if (count == 0)
            {
                printf("**NO EXPENSES YET***");
            }

            else
            {
                printf("\n %-4s %-12s %-21s %10s %s\n", "ID", "Date", "Category", "Amount", "Note");
                printf("-----------------------------------------------------------\n");

                for (int i = 0; i < count; i++)
                {
                    printf("%-4d %-12s %-21s %10.2lf  %s\n", list[i].id, list[i].date, list[i].category, list[i].amount, list[i].note);
                }
            }
        }

        else if (choice != 0)
        {
            printf("Invalid choice, Try again\n");
        }
    }
    printf("Goodbye!\n");
    return 0;
}