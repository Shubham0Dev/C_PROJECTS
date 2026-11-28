#include <stdio.h>
#include <math.h>
#include <stdlib.h>

void menu();
double division(double, double);
double modulus(double, double);
void clear_buffer();

#ifdef _WIN32
#define CLEAR() system("cls")
#else
#define CLEAR() system("clear")
#endif

void pause_screen()
{
  printf("Press enter to continue...");
  getchar();
}

int main()
{
  double first, second, result;
  int choice;
  while (1)
  {
    CLEAR();

    printf("\n--- Welcome to the simple calculator ---\n");

    menu();

    if (!isnan(result))
    {
      printf("\nYour result is : %.2lf\n", result);
    }

    printf("\nPlease enter your choice here : ");
    scanf("%d", &choice);

    if (choice == 7)
    {
      break;
    }

    if (choice < 1 || choice > 7)
    {
      fprintf(stderr, "\n\nInvalid menu option entered\n\n");
      continue;
    }

    printf("Kindly enter the first number : ");
    if (scanf("%lf", &first) != 1)
    {
      fprintf(stderr, "\nInvalid number\n");
      clear_buffer();
      pause_screen();
      continue;
    }
    printf("Kindly enter the second number : ");
    if (scanf("%lf", &second) != 1)
    {
      fprintf(stderr, "\nInvalid number\n");
      clear_buffer();
      pause_screen();
      continue;
    }

    switch (choice)
    {
    case 1:
      result = first + second;
      break;
    case 2:
      result = first - second;
      break;
    case 3:
      result = division(first, second);
      break;
    case 4:
      result = first * second;
      break;
    case 5:
      result = modulus(first, second);
      break;
    case 6:
      result = pow(first, second);
      break;
    case 7:
      break;
    }
  }

  return 0;
}

void menu()
{
  printf("Kindly select the desire menu form the below option\n");

  printf("1. Addition\n");
  printf("2. Subtraction\n");
  printf("3. Division\n");
  printf("4. Multiplication\n");
  printf("5. Remainder\n");
  printf("6. Power\n");
  printf("7. Exit\n");
}

double division(double a, double b)
{
  if (b == 0)
  {
    fprintf(stderr, "\nInvalid argument for Division\n");
    return NAN;
  }
  else
    return a / b;
}

double modulus(double a, double b)
{
  if (b == 0)
  {
    fprintf(stderr, "\nInvalid argument for Modulus\n");
    return NAN;
  }
  else
    return fmod(a, b);
}

void clear_buffer()
{
  int c;
  while ((c = getchar()) != '\n' && c != EOF)
    ;
}