#include <stdio.h>

struct student
{
    char name[30];
    long long int roll_no;
    int age;
};

int main()
{
    FILE *fp;
    struct student s;
    int choice;

    do
    {
        printf("\n--- STUDENT MANAGEMENT SYSTEM ---\n");
        printf("\n--- KINDLY SLECT THE OPTION GIVEN BELOW ---\n");
        printf("PRESS 1 TO ADD THE STUDENT DETAILS\n");
        printf("PRESS 2 TO DISPLAY THE STUDENT DETAILS\n");
        printf("PRESS 3 TO SEARCH THE STUDENT DETAILS\n");
        printf("PRESS 4 TO EXIT\n");

        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1)
        {
            while (getchar() != '\n')
                ;
            choice = 0;
        }
        switch (choice)
        {
        case 1:
            fp = fopen("student.text", "a");

            if (fp == NULL)
            {
                printf("Error in file opening\n");
                return 1;
            }

            printf("\n--- ENTER THE STUDENT DETAILS ---\n");
            printf("Enter the name of the student: ");
            scanf("%s", s.name);

            printf("Enter the roll number of the student: ");
            scanf("%lld", &s.roll_no);

            printf("Enter the age of the student: ");
            scanf("%d", &s.age);

            fprintf(fp, "\nName: %s\n", s.name);
            fprintf(fp, "Roll Number: %lld\n", s.roll_no);
            fprintf(fp, "Age: %d\n", s.age);
            fclose(fp);

            printf("\nStudent details are added successfully.\n");
            break;

        case 2:

            fp = fopen("student.text", "r");

            if (fp == NULL)
            {
                printf("Error in file opening\n");
                return 1;
            }

            printf("\n--- STUDENT DETAILS ---\n");

            while (fscanf(fp, "Name: %s\n", s.name) != EOF)
            {
                fscanf(fp, "Roll Number: %lld\n", &s.roll_no);
                fscanf(fp, "Age: %d\n", &s.age);

                printf("Name: %s\n", s.name);
                printf("Roll Number: %lld\n", s.roll_no);
                printf("Age: %d\n", s.age);
            }

            fclose(fp);
            break;

        case 3:

            fp = fopen("student.text", "r");

            if (fp == NULL)
            {
                printf("Error in file opening\n");
                return 1;
            }

            long long int serach;

            printf("Enter the roll number of the student to search:");
            scanf("%lld", &serach);

            while (fscanf(fp, "Name: %s\n", s.name) != EOF)
            {
                fscanf(fp, "Roll Number: %lld\n", &s.roll_no);
                fscanf(fp, "Age: %d\n", &s.age);

                if (s.roll_no == serach)
                {
                    printf("\n--- STUDENT DETAILS ---\n");
                    printf("Name: %s\n", s.name);
                    printf("Roll Number: %lld\n", s.roll_no);
                    printf("Age: %d\n", s.age);
                    break;
                }
            }

            fclose(fp);
            break;

        case 4:
            printf("\nExiting the program.\n");
            break;

        default:
            printf("\nInvalid choice. Please try again.\n");
        }
    }

    while (choice != 4);
}