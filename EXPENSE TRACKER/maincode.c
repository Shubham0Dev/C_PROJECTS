#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#ifdef _WIN32
#include <windows.h>
#endif

#define FILE_NAME "expenses.txt"
#define INITIAL_CAPACITY 4

#define BOX_WIDTH 38

#define RED "\033[31m"
#define GREEN "\033[32m"
#define YELLOW "\033[33m"
#define CYAN "\033[36m"
#define BOLD "\033[1m"
#define RESET "\033[0m"

struct expense
{
    int id;
    char date[11];
    char category[20];
    double amount;
    char note[50];
};

struct categoryTotal
{
    char name[20];
    int count;
    double total;
};

struct monthTotal
{
    char month[8];
    int count;
    double total;
};

struct expenseList
{
    struct expense *item;
    int count;
    int capacity;
};

void setupConsole(void)
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    GetConsoleMode(h, &mode);
    SetConsoleMode(h, mode | 0x0004);
#endif
}

void clearScreen(void)
{
    printf("\033[2J\033[H");
}

void printOk(const char message[])
{
    printf(GREEN "%s\n" RESET, message);
}

void printWarn(const char *message)
{
    printf(YELLOW "%s\n" RESET, message);
}

void printErr(const char *message)
{
    printf(RED "%s\n" RESET, message);
}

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

void waitForEnter(void)
{
    char line[10];

    printf("\n\nPress Enter to return to the manu...");
    readLine(line, sizeof(line));
}

int isValidDate(const char date[])
{
    if (strlen(date) != 10)
    {
        return 0;
    }

    for (int i = 0; i < 10; i++)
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

    int year = (date[0] - '0') * 1000 + (date[1] - '0') * 100 + (date[2] - '0') * 10 + (date[3] - '0');
    int month = (date[5] - '0') * 10 + (date[6] - '0');
    int day = (date[8] - '0') * 10 + (date[9] - '0');

    if (year < 1 || year > 2100 || month < 1 || month > 12)
    {
        return 0;
    }

    int daysInMonth[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    if ((year % 4 == 0 && year % 100 != 0) || year % 400 == 0)
    {
        daysInMonth[1] = 29;
    }

    if (day < 1 || day > daysInMonth[month - 1])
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

        printWarn("This cannot be empty.");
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

        printErr("Invalid date. Example: 2026-12-05");
    }
}

double readAmount(void)
{
    char line[50];
    double value;
    char extra;

    while (1)
    {
        printf("Amount: ");

        if (!readLine(line, sizeof(line)))
        {
            return -1;
        }

        if (sscanf(line, "%lf %c", &value, &extra) == 1 && value > 0 && value < 1000000000)
        {
            return value;
        }

        printErr("Invalid amount. Enter a positive or a valid number, e.g. 120.5");
    }
}

void removePipes(char text[])
{
    for (int i = 0; text[i] != '\0'; i++)
    {
        if (text[i] == '|')
        {
            text[i] = ' ';
        }
    }
}

int initList(struct expenseList *list)
{
    list->item = malloc(INITIAL_CAPACITY * sizeof(struct expense));
    list->count = 0;
    list->capacity = INITIAL_CAPACITY;

    if (list->item == NULL)
    {
        list->capacity = 0;
        return 0;
    }

    return 1;
}

int ensureCapacity(struct expenseList *list)
{
    if (list->count < list->capacity)
    {
        return 1;
    }

    int newCapacity = list->capacity * 2;
    struct expense *bigger = realloc(list->item, newCapacity * sizeof(struct expense));

    if (bigger == NULL)
    {
        return 0;
    }

    list->item = bigger;
    list->capacity = newCapacity;

    return 1;
}

void freeList(struct expenseList *list)
{
    free(list->item);
    list->item = NULL;
    list->capacity = 0;
    list->count = 0;
}

int saveExpenses(const struct expenseList *list)
{
    FILE *fp = fopen(FILE_NAME, "w");

    if (fp == NULL)
    {
        return 0;
    }

    for (int i = 0; i < list->count; i++)
    {
        const struct expense *e = &list->item[i];
        fprintf(fp, "%d|%s|%s|%.2f|%s\n", e->id, e->date, e->category, e->amount, e->note);
    }

    fclose(fp);
    return 1;
}

int loadExpenses(struct expenseList *list)
{
    FILE *fp = fopen(FILE_NAME, "r");
    char line[200];

    if (fp == NULL)
    {
        return 1;
    }

    while (fgets(line, sizeof(line), fp) != NULL)
    {
        struct expense e;
        e.note[0] = '\0';

        int n = sscanf(line, "%d|%10[^|]|%19[^|]|%lf|%49[^\n]", &e.id, e.date, e.category, &e.amount, e.note);

        e.note[strcspn(e.note, "\r\n")] = '\0';

        if (n >= 4 && isValidDate(e.date) && e.amount > 0)
        {
            if (!ensureCapacity(list))
            {
                fclose(fp);
                return 0;
            }

            list->item[list->count] = e;
            list->count++;
        }
    }

    fclose(fp);
    return 1;
}

int getNextId(const struct expenseList *list)
{
    int max = 0;

    for (int i = 0; i < list->count; i++)
    {
        if (list->item[i].id > max)
        {
            max = list->item[i].id;
        }
    }
    return max + 1;
}

int addExpense(struct expenseList *list, int id)
{
    struct expense e;
    double amount;

    e.id = id;

    printf(CYAN "\n--- ADD EXPENSE ---\n" RESET);

    if (!readDate(e.date, sizeof(e.date)))
    {
        return 0;
    }

    if (!readText("Category: ", e.category, sizeof(e.category)))
    {
        return 0;
    }
    removePipes(e.category);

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
    removePipes(e.note);

    if (!ensureCapacity(list))
    {
        return -1;
    }

    list->item[list->count] = e;
    list->count++;
    return 1;
}

void printTableHeader(void)
{
    printf("\n%-4s %-12s %-21s %10s  %s\n", "ID", "Date", "Category", "Amount", "Note");
    printf("-----------------------------------------------------------\n");
}

void printRow(struct expense e)
{
    printf("%-4d %-12s %-21s " GREEN "%10.2lf" RESET "  %s\n", e.id, e.date, e.category, e.amount, e.note);
}

void viewExpenses(const struct expenseList *list)
{
    if (list->count == 0)
    {
        printWarn("\n***NO EXPENSES YET***");
        return;
    }

    printTableHeader();

    double grand = 0;

    for (int i = 0; i < list->count; i++)
    {
        grand += list->item[i].amount;
    }

    for (int i = 0; i < list->count; i++)
    {
        printRow(list->item[i]);
    }

    printf("-----------------------------------------------------------\n");

    printf("%-4s " YELLOW "%41.2f" RESET "", "TOTAL", grand);

    printf(GREEN "\nTotal expenses : %d\n" RESET, list->count);
}

int readId(void)
{
    char line[50];
    int id;

    printf("Enter expense ID: ");

    if (!readLine(line, sizeof(line)))
    {
        return -1;
    }

    if (sscanf(line, "%d", &id) != 1)
    {
        return -1;
    }

    return id;
}

int findIndexById(const struct expenseList *list, int id)
{
    for (int i = 0; i < list->count; i++)
    {
        if (list->item[i].id == id)
        {
            return i;
        }
    }

    return -1;
}

int deleteExpense(struct expenseList *list)
{
    char answer[10];

    if (list->count == 0)
    {
        printWarn("Nothing to delete.");
        return 0;
    }

    viewExpenses(list);

    int id = readId();
    int index = findIndexById(list, id);

    if (index == -1)
    {
        printWarn("No expense with that ID.");
        return 0;
    }

    printf("You are about to delete:\n");
    printTableHeader();
    printRow(list->item[index]);

    printf(YELLOW "Do you want to delete this expense (y/n): " RESET);

    if (!readLine(answer, sizeof(answer)) || (answer[0] != 'y' && answer[0] != 'Y'))
    {
        printf("Canceled.\n");
        return 0;
    }

    for (int i = index; i < list->count - 1; i++)
    {
        list->item[i] = list->item[i + 1];
    }

    list->count--;
    printOk("Expense deleted.");

    return 1;
}

void toLowerText(char text[])
{
    for (int i = 0; text[i] != '\0'; i++)
    {
        text[i] = tolower((unsigned char)text[i]);
    }
}

void searchExpenses(const struct expenseList *list)
{
    char keyword[20];
    int found = 0;
    double total = 0;

    printf(CYAN "\n-- SEARCH --\n" RESET);

    if (!readText("Category to search: ", keyword, sizeof(keyword)))
    {
        return;
    }

    toLowerText(keyword);

    for (int i = 0; i < list->count; i++)
    {
        char category[20];
        strcpy(category, list->item[i].category);
        toLowerText(category);

        if (strstr(category, keyword) != NULL)
        {
            if (found == 0)
            {
                printf("\n");
                printTableHeader();
            }

            printRow(list->item[i]);
            found++;
            total += list->item[i].amount;
        }
    }

    printf("-----------------------------------------------------------\n");

    if (found == 0)
    {
        printWarn("No expenses found for the category.");
    }

    else
        printf(GREEN "\n Found %d expenses, total amount: " YELLOW "%.2f" RESET "" RESET, found, total);
}

int equalIgnoreCase(const char a[], const char b[])
{
    int i = 0;

    while (a[i] != '\0' && b[i] != '\0')
    {
        if (tolower((unsigned char)a[i]) != tolower((unsigned char)b[i]))
        {
            return 0;
        }
        i++;
    }

    return a[i] == b[i];
}

int compareIgnoreCase(const char a[], const char b[])
{
    int i = 0;

    while (a[i] != '\0' && b[i] != '\0')
    {
        int ca = tolower((unsigned char)a[i]);
        int cb = tolower((unsigned char)b[i]);

        if (ca != cb)
        {
            return ca - cb;
        }
        i++;
    }

    return (unsigned char)a[i] - (unsigned char)b[i];
}

int compareAmount(const void *a, const void *b)
{
    const struct expense *x = a;
    const struct expense *y = b;

    if (x->amount < y->amount)
    {
        return 1;
    }

    if (x->amount > y->amount)
    {
        return -1;
    }

    return x->id - y->id;
}

int compareDate(const void *a, const void *b)
{
    const struct expense *x = a;
    const struct expense *y = b;

    int result = strcmp(y->date, x->date);

    if (result != 0)
    {
        return result;
    }

    return x->id - y->id;
}

int compareCategory(const void *a, const void *b)
{
    const struct expense *x = a;
    const struct expense *y = b;

    int result = compareIgnoreCase(x->category, y->category);

    if (result != 0)
    {
        return result;
    }

    return x->id - y->id;
}

void showSorted(const struct expenseList *list)
{
    char line[20];
    int choice;

    if (list->count == 0)
    {
        printf("\nNo expense added yet.\n");
        return;
    }

    printf(CYAN "\n--- SORT EXPENSES ---\n" RESET);
    printf("1. Amount (High to Low)\n");
    printf("2. Date (Newest to oldest)\n");
    printf("3. Category (A to Z)\n");
    printf("> Choose: ");

    if (!readLine(line, sizeof(line)) || sscanf(line, "%d", &choice) != 1 || choice < 1 || choice > 3)
    {
        printf("Invalid choice\n");
        return;
    }

    struct expense *copy = malloc(list->count * sizeof(struct expense));

    if (copy == NULL)
    {
        printErr("Out of memory");
        return;
    }

    memcpy(copy, list->item, list->count * sizeof(struct expense));

    if (choice == 1)
    {
        qsort(copy, list->count, sizeof(struct expense), compareAmount);
    }

    else if (choice == 2)
    {
        qsort(copy, list->count, sizeof(struct expense), compareDate);
    }

    else
    {
        qsort(copy, list->count, sizeof(struct expense), compareCategory);
    }

    printTableHeader();

    for (int i = 0; i < list->count; i++)
    {
        printRow(copy[i]);
    }

    printf("-----------------------------------------------------------\n");
    free(copy);
}

int compareMonth(const void *a, const void *b)
{
    const struct monthTotal *x = a;
    const struct monthTotal *y = b;

    return strcmp(x->month, y->month);
}

void showMonthly(const struct expenseList *list)
{
    if (list->count == 0)
    {
        printf("\nNo expenses added yet.\n");
        return;
    }

    struct monthTotal *months = malloc(list->count * sizeof(struct monthTotal));

    if (months == NULL)
    {
        printf("Out of memory.\n");
        return;
    }

    int monthcount = 0;

    for (int i = 0; i < list->count; i++)
    {
        int found = -1;

        for (int j = 0; j < monthcount; j++)
        {
            if (strncmp(months[j].month, list->item[i].date, 7) == 0)
            {
                found = j;
                break;
            }
        }

        if (found == -1)
        {
            strncpy(months[monthcount].month, list->item[i].date, 7);
            months[monthcount].month[7] = '\0';
            months[monthcount].count = 0;
            months[monthcount].total = 0;
            found = monthcount;
            monthcount++;
        }

        months[found].count++;
        months[found].total += list->item[i].amount;
    }

    qsort(months, monthcount, sizeof(struct monthTotal), compareMonth);

    double highest = 0;
    int highestIndex = 0;

    for (int j = 0; j < monthcount; j++)
    {
        if (months[j].total > highest)
        {
            highest = months[j].total;
            highestIndex = j;
        }
    }

    printf("\n--- MONTHLY SUMMARY ---\n");
    printf("%-9s %5s %10s\n", "MONTH", "COUNT", "TOTAL");

    for (int j = 0; j < monthcount; j++)
    {
        int filled = (int)(months[j].total / highest * 20 + 0.5);

        printf("%-9s %5d " GREEN "%10.2f" RESET "  ", months[j].month, months[j].count, months[j].total);

        for (int k = 0; k < 20; k++)
        {
            printf(k < filled ? CYAN "█" RESET : CYAN "░");
        }
        printf(RESET "\n");
    }

    printf("\nHighest spending month: " YELLOW "%s" RESET "(" GREEN "%.2f" RESET ")\n", months[highestIndex].month, highest);

    free(months);
}

void showtotal(const struct expenseList *list)
{
    if (list->count == 0)
    {
        printf("No expenses added yet.\n");
        return;
    }

    struct categoryTotal *cats = malloc(list->count * sizeof(struct categoryTotal));

    if (cats == NULL)
    {
        printf("Out of memory.\n");
        return;
    }

    int catcount = 0;
    double grand = 0;
    int biggest = 0;

    for (int i = 0; i < list->count; i++)
    {
        int found = -1;

        for (int j = 0; j < catcount; j++)
        {
            if (equalIgnoreCase(cats[j].name, list->item[i].category))
            {
                found = j;
                break;
            }
        }

        if (found == -1)
        {
            strcpy(cats[catcount].name, list->item[i].category);
            cats[catcount].count = 0;
            cats[catcount].total = 0;
            found = catcount;
            catcount++;
        }

        cats[found].count++;
        cats[found].total += list->item[i].amount;
        grand += list->item[i].amount;

        if (list->item[i].amount > list->item[biggest].amount)
        {
            biggest = i;
        }
    }

    printf(CYAN "\n--- TOTALS BY CATEGORY ---\n" RESET);
    printf("%-15s %5s %10s %6s\n", "CATEGORY", "COUNT", "TOTAL", "SHARE");

    for (int j = 0; j < catcount; j++)
    {
        double share = cats[j].total / grand;
        int percent = (int)(share * 100 + 0.5);
        int filled = (int)(share * 20 + 0.5);

        printf("%-15s %5d " GREEN "%10.2f" RESET " %5d%%  ", cats[j].name, cats[j].count, cats[j].total, percent);

        for (int k = 0; k < 20; k++)
        {
            printf(k < filled ? CYAN "█" RESET : CYAN "░");
        }

        printf(RESET "\n");
    }

    printf("------------------------------------------------------------\n");
    printf("%-15s %5d " YELLOW "%10.2f\n" RESET "", "TOTAL", list->count, grand);

    printf("\nAverage per expense: " YELLOW "%.2f\n" RESET "", grand / list->count);

    printf("Biggest expense ID %d, " YELLOW "%.2f" RESET " (%s)\n", list->item[biggest].id, list->item[biggest].amount, list->item[biggest].category);

    free(cats);
}

void printBoxEdge(const char *left, const char *right)
{
    printf(CYAN "%s", left);

    for (int i = 0; i < BOX_WIDTH; i++)
    {
        printf("═");
    }

    printf("%s\n" RESET, right);
}

void printBoxLine(const char text[])
{
    printf(CYAN "║" RESET "  %-36s" CYAN "║\n" RESET, text);
}

void printBoxCenter(const char text[])
{
    int len = strlen(text);
    int left = (BOX_WIDTH - len) / 2;
    int right = BOX_WIDTH - len - left;

    printf(CYAN "║" RESET BOLD "%*s%s%*s" RESET CYAN "║\n" RESET, left, "", text, right, "");
}

void printMenu(int count)
{
    char status[40];
    snprintf(status, sizeof(status), "Saved expense: %d", count);

    printf("\n");
    printBoxEdge("╔", "╗");
    printBoxCenter("EXPENSE TRACKER");
    printBoxEdge("╠", "╣");
    printBoxLine("1. Add expenses");
    printBoxLine("2. View all expenses");
    printBoxLine("3. Search by category");
    printBoxLine("4. Delete expense");
    printBoxLine("5. Show total");
    printBoxLine("6. Sort expenses");
    printBoxLine("7. Monthly summary");
    printBoxLine("0. Exit");
    printBoxEdge("╠", "╣");
    printBoxLine(status);
    printBoxEdge("╚", "╝");
    printf("> Choose: ");
}

int readChoice(void)
{
    char line[50];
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
    setupConsole();

    struct expenseList list;
    int choice = -1;

    if (!initList(&list))
    {
        printf("Out of memory. \n");
        return 1;
    }

    if (!loadExpenses(&list))
    {
        printf("Out of memory, while loading.\n");
        freeList(&list);
        return 1;
    }

    int nextId = getNextId(&list);

    while (choice != 0)
    {
        clearScreen();
        printMenu(list.count);
        choice = readChoice();
        clearScreen();

        if (choice == 1)
        {
            int result = addExpense(&list, nextId);

            if (result == 1)
            {
                nextId++;

                if (saveExpenses(&list))
                {
                    printOk("Expense added!");
                }

                else
                {
                    printf("Expense added, but could not save the file.\n");
                }
            }

            else if (result == 0)
            {
                printf("\nInput ended. Exiting.\n");
                choice = 0;
            }

            else
            {
                printf("\nOut of memory. Exiting.\n");
                choice = 0;
            }
        }

        else if (choice == 2)
        {
            viewExpenses(&list);
        }

        else if (choice == 3)
        {
            searchExpenses(&list);
        }

        else if (choice == 4)
        {
            if (deleteExpense(&list))
            {
                if (saveExpenses(&list))
                {
                    printOk("Changes saved.");
                }

                else
                {
                    printf("could not save the file.\n");
                }
            }
        }

        else if (choice == 5)
        {
            showtotal(&list);
        }

        else if (choice == 6)
        {
            showSorted(&list);
        }

        else if (choice == 7)
        {
            showMonthly(&list);
        }

        else if (choice != 0)
        {
            printf("Invalid choice, Try again\n");
        }

        if (choice != 0)
        {
            waitForEnter();
        }
    }

    printf(GREEN "\nsaved %d expenses to %s\n" RESET, list.count, FILE_NAME);
    printf("Goodbye!\n");
    freeList(&list);
    return 0;
}