#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ATTEMPTS 10

#ifdef _WIN32
#include <windows.h>
#define CLEAR_SCREEN() system("cls")
#else
#define CLEAR_SCREEN() system("clear")
#endif

#define RED "\033[31m"
#define GREEN "\033[32m"
#define YELLOW "\033[33m"
#define CYAN "\033[34m"
#define RESET "\033[0m"
#define BOLD "\033[1m"

int main()
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    GetConsoleMode(h, &mode);
    SetConsoleMode(h, mode | 0x0004);
#endif
    int attemptLeft, guess, pin, c;
    int status = 0;

    attemptLeft = MAX_ATTEMPTS;
    srand(time(0));

    pin = rand() % 900 + 100;

    // printf("%d", pin);

    while (attemptLeft >= 0)
    {
        CLEAR_SCREEN();
        printf(BOLD CYAN);
        printf("╔══════════════════════════════════════╗\n");
        printf("║             BOMB DEFUSER             ║\n");
        printf("╠══════════════════════════════════════╣\n");
        printf("║  %-36s║\n", "Crack the 3-digit PIN (100-999)");
        printf("║  Attempts left : %02d/%-017d║\n", attemptLeft, MAX_ATTEMPTS);
        printf("╚══════════════════════════════════════╝\n\n");
        printf(RESET);

        if (attemptLeft == 0)
        {
            printf(RED "\n*** BOOOOM! The bomb exploded. *** \n" RESET);
            printf(GREEN "\nThe PIN was %d\n" RESET, pin);
            break;
        }

        if (status == 1)
            printf(YELLOW "Invalid input! Numbers only.\n" RESET);
        else if (status == 2)
            printf(YELLOW "Invalid input! Only a 3-digit PIN (100-999)\n" RESET);
        else if (status == 3)
            printf(RED "ACCESS DENIED. THE PIN is HIGHER\n" RESET);
        else if (status == 4)
            printf(RED "ACCESS DENIED. THE PIN is LOWER\n" RESET);

        printf("> Enter the pin: ");

        if (scanf("%d", &guess) != 1)
        {
            while ((c = getchar()) != '\n' && c != EOF)
                ;
            {
                status = 1;
                continue;
            }
        }

        if (guess < 100 || guess > 999)
        {
            status = 2;
            continue;
        }

        attemptLeft--;

        if (guess == pin)
        {
            printf(GREEN "BOMB DEFUSED! You are a hero!\n" RESET);
            break;
        }

        else if (guess < pin)
        {
            status = 3;
        }

        else
        {
            status = 4;
        }
    }

    printf("\nPRESS ENTER TO EXIT...");
    while ((c = getchar()) != '\n' && c != EOF)
        ;
    getchar();

    return 0;
}