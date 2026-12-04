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

int isValidDate(const char date[])
{
    if (strlen(date) != 10)
    {
        return 0;
    }

    for (int i; i < 10; i++)
    {
        if (i == 4 || i == 7)
        {
            if (date[i] != '-')
            {
                return 0;
            }
        }

        else if (date[i] < '0' || date[i] > '9')
        {
            return 0;
        }
    }

    int month = (date[5] - '0') * 10 + (date[6] - '0');
    int day = (date[8] - '0') * 10 + (date[9] - '0');

    if (month < 1 || month > 12)
    {
        return 0;
    }

    if (day < 1 || day > 31)
    {
        return 0;
    }

    return 1;
}

int readText(const char prompt[], char buffer[], int size)
{
    while (1)
    {
        printf("%s", prompt);

        if (!readLine(buffer, size))
        {
            return 0;
        }

        if (buffer[0] != '\0')
        {
            return 1;
        }

        printf("This cannot be empty.\n");
    }
}

int readDate(char date[], int size)
{
    while (1)
    {
        printf("Date (YYYY-MM-DD) : ");

        if (!readLine(date, size))
        {
            return 0;
        }

        if (isValidDate(date))
        {
            return 1;
        }

        printf("Invalid date. Example: 20226-12-05\n");
    }
}

double readAmount(void)
{
    char line[50];
    double value;
    char extra;

    while (1)
    {
        printf("Amount: \n");

        if (!readLine(line, sizeof(line)))
        {
            return -1;
        }

        if (sscanf(line, "%lf %c", &value, &extra) == 1 && value > 0 && value < 1000000000)
        {
            return value;
        }

        printf("Invalid amount. Enter a positive or a valid number, e.g. 120.5\n");
    }
}

int addExpense(struct expense list[], int count, int id)
{
    struct expense e;
    double amount;

    e.id = id;

    if (!readDate(e.date, sizeof(e.date)))
    {
        return 0;
    }

    if (!readText("Category: ", e.category, sizeof(e.category)))
    {
        return 0;
    }

    amount = readAmount();
    if (amount < 0)
    {
        return 0;
    }

    e.amount = amount;

    printf("Note (Optional) : ");
    if (!readLine(e.note, sizeof(e.note)))
    {
        return 0;
    }

    list[count] = e;
    return 1;
}

void viewExpenses(const struct expense list[], int count)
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
    printf("Total expenses : %d", count);
}

void printMenu(void)
{
    printf("\n--- EXPENSE TRACKER ---\n");
    printf("1. Add expenses\n");
    printf("2. View all expenses\n");
    printf("0. Exit\n");
    printf("> Choose: ");
}

int readChoice(void)
{
    int line[50];
    int choice;
    if (!readLine(line, sizeof(line)))
    {
        return 0;
    }

    if (sscanf(line, "%d", &choice) != 1)
    {
        return -1;
    }

    return choice;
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