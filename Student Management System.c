#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

struct Student
{
    int roll;
    char name[50];
    float marks[7];
    float average;
};

int isValidName(char name[])
{
    int i;
    for (i = 0; i < strlen(name); i++)
    {
        if (!isalpha(name[i]) && name[i] != ' ')
        {
            return 0;
        }
    }
    return 1;
}

int getValidRoll()
{
    int roll;
    while (1)
    {
        if (scanf("%d", &roll) == 1 && roll > 0)
        {
            return roll;
        }
        else
        {
            printf("Invalid! Please enter a number for Roll No: ");
            while (getchar() != '\n')
                ;
        }
    }
}

float getValidMarks(char subject[])
{
    float marks;
    while (1)
    {
        if (scanf("%f", &marks) == 1 && marks >= 0 && marks <= 100)
        {
            return marks;
        }
        else
        {
            printf("Invalid! Marks must be between 0 and 100. Enter Marks of %s: ", subject);
            while (getchar() != '\n')
                ;
        }
    }
}

void displayReport(struct Student s, char subjects[7][20])
{
    int i;
    int failed = 0;
    char grade;

    printf("\n=============================\n");
    printf("       STUDENT REPORT CARD    \n");
    printf("=============================\n");
    printf("Roll No : %d\n", s.roll);
    printf("Name    : %s\n", s.name);
    printf("-----------------------------\n");
    printf("%-15s %s\n", "Subject", "Marks");
    printf("-----------------------------\n");

    for (i = 0; i < 7; i++)
    {
        printf("%-15s %.2f\n", subjects[i], s.marks[i]);
    }

    if (s.average < 32)
        failed = 1;

    printf("-----------------------------\n");

    if (s.average >= 90)
        grade = 'A';
    else if (s.average >= 75)
        grade = 'B';
    else if (s.average >= 60)
        grade = 'C';
    else if (s.average >= 45)
        grade = 'D';
    else
        grade = 'F';

    printf("Percentage : %.2f%%\n", s.average);
    printf("Grade      : %c\n", grade);

    if (failed)
        printf("Result  : FAIL\n");
    else
        printf("Result  : PASS\n");

    printf("=============================\n");
}

void searchByRoll(struct Student s[], int count, char subjects[7][20])
{
    int roll, i, found = 0;

    printf("Enter Roll No to search: ");
    scanf("%d", &roll);

    for (i = 0; i < count; i++)
    {
        if (s[i].roll == roll)
        {
            displayReport(s[i], subjects);
            found = 1;
            break;
        }
    }

    if (!found)
        printf("\nNo student found with Roll No %d!\n", roll);
}

void searchByName(struct Student s[], int count, char subjects[7][20])
{
    char name[50];
    int i, found = 0;

    printf("Enter Name to search: ");
    scanf("%s", name);

    for (i = 0; i < count; i++)
    {
        if (strcasecmp(s[i].name, name) == 0)
        {
            displayReport(s[i], subjects);
            found = 1;
        }
    }

    if (!found)
        printf("\nNo student found with name %s!\n", name);
}

void sortStudents(struct Student s[], int count)
{
    int i, j, orderChoice;
    struct Student temp;

    printf("\n--- Sort Roll No ---\n");
    printf("1. Ascending\n");
    printf("2. Descending\n");
    printf("Enter choice: ");
    scanf("%d", &orderChoice);

    while (orderChoice != 1 && orderChoice != 2)
    {
        printf("Invalid! Enter 1 or 2: ");
        scanf("%d", &orderChoice);
    }

    for (i = 0; i < count - 1; i++)
    {
        for (j = 0; j < count - i - 1; j++)
        {

            int swapNeeded = 0;

            if (orderChoice == 1 && s[j].roll > s[j + 1].roll)
                swapNeeded = 1;
            else if (orderChoice == 2 && s[j].roll < s[j + 1].roll)
                swapNeeded = 1;

            if (swapNeeded)
            {
                temp = s[j];
                s[j] = s[j + 1];
                s[j + 1] = temp;
            }
        }
    }

    printf("\nStudents sorted by Roll No successfully!\n");
}

void saveToFile(struct Student s[], int count, char subjects[7][20])
{
    int i, j;
    FILE *fp;

    fp = fopen("students.txt", "w");

    if (fp == NULL)
    {
        printf("\nError! Could not save file.\n");
        return;
    }

    fprintf(fp, "Total Students: %d\n", count);
    fprintf(fp, "==============================\n");

    for (i = 0; i < count; i++)
    {
        fprintf(fp, "\nRoll No    : %d\n", s[i].roll);
        fprintf(fp, "Name       : %s\n", s[i].name);
        fprintf(fp, "------------------------------\n");
        fprintf(fp, "%-15s %s\n", "Subject", "Marks");
        fprintf(fp, "------------------------------\n");

        for (j = 0; j < 7; j++)
        {
            fprintf(fp, "%-15s %.2f\n", subjects[j], s[i].marks[j]);
        }

        fprintf(fp, "------------------------------\n");
        fprintf(fp, "Percentage : %.2f%%\n", s[i].average);

        char grade;
        if (s[i].average >= 90)
            grade = 'A';
        else if (s[i].average >= 75)
            grade = 'B';
        else if (s[i].average >= 60)
            grade = 'C';
        else if (s[i].average >= 45)
            grade = 'D';
        else
            grade = 'F';

        fprintf(fp, "Grade      : %c\n", grade);

        if (s[i].average < 32)
            fprintf(fp, "Result     : FAIL\n");
        else
            fprintf(fp, "Result     : PASS\n");

        fprintf(fp, "==============================\n");
    }

    fclose(fp);
    printf("\nData saved to students.txt successfully!\n");
}

int loadFromFile(struct Student s[], char subjects[7][20])
{
    int i, j, count = 0;
    FILE *fp;

    fp = fopen("students.txt", "r");

    if (fp == NULL)
    {
        printf("\nNo saved data found. Starting fresh!\n");
        return 0;
    }

    fscanf(fp, "Total Students: %d\n", &count);
    fscanf(fp, "==============================\n");

    for (i = 0; i < count; i++)
    {
        fscanf(fp, "\nRoll No    : %d\n", &s[i].roll);
        fscanf(fp, "Name       : %s\n", s[i].name);
        fscanf(fp, "------------------------------\n");
        fscanf(fp, "%-15s %s\n", "Subject", "Marks");
        fscanf(fp, "------------------------------\n");

        for (j = 0; j < 7; j++)
        {
            char tempSubject[20];
            fscanf(fp, "%s %f\n", tempSubject, &s[i].marks[j]);
        }

        fscanf(fp, "------------------------------\n");
        fscanf(fp, "Percentage : %f%%\n", &s[i].average);

        char grade;
        fscanf(fp, "Grade      : %c\n", &grade);

        char result[10];
        fscanf(fp, "Result     : %s\n", result);
        fscanf(fp, "==============================\n");
    }

    fclose(fp);
    printf("\n%d student(s) loaded from file successfully!\n", count);
    return count;
}

void deleteStudent(struct Student s[], int *count)
{
    int roll, i, j, found = 0;

    printf("Enter Roll No to delete: ");
    scanf("%d", &roll);

    for (i = 0; i < *count; i++)
    {
        if (s[i].roll == roll)
        {
            found = 1;

            char confirm;
            printf("Are you sure you want to delete %s? (y/n): ", s[i].name);
            scanf(" %c", &confirm);

            if (confirm == 'y' || confirm == 'Y')
            {
                for (j = i; j < *count - 1; j++)
                {
                    s[j] = s[j + 1];
                }
                (*count)--;
                printf("\nStudent deleted successfully!\n");
            }
            else
            {
                printf("\nDelete cancelled!\n");
            }
            break;
        }
    }

    if (!found)
        printf("\nNo student found with Roll No %d!\n", roll);
}

int main()
{
    int i, j, n, choice;
    float sum;
    int count = 0;
    char subjects[7][20] = {"English", "Hindi", "Marathi", "Chemistry", "Physics", "Biology", "Maths"};

    struct Student s[100];

    count = loadFromFile(s, subjects);

    while (1)
    {
        printf("\n==============================\n");
        printf("   STUDENT MANAGEMENT SYSTEM  \n");
        printf("==============================\n");
        printf("1. Add Students\n");
        printf("2. View All Reports\n");
        printf("3. Search Student\n");
        printf("4. Sort Students\n");
        printf("5. Save to File\n");
        printf("6. Load from File\n");
        printf("7. Delete Student\n");
        printf("8. Exit\n");
        printf("------------------------------\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {

        case 1:
            printf("Enter number of students to add: ");
            while (scanf("%d", &n) != 1 || n <= 0)
            {
                printf("Invalid! Enter a valid number: ");
                while (getchar() != '\n')
                    ;
            }

            while (count + n > 100)
            {
                printf("Cannot add %d students! You have %d students already.\n", n, count);
                printf("You can only add %d more student(s).\n", 100 - count);
                printf("Enter number of students to add: ");
                while (scanf("%d", &n) != 1 || n <= 0)
                {
                    printf("Invalid! Enter a valid number: ");
                    while (getchar() != '\n')
                        ;
                }
            }

            for (j = 0; j < n; j++)
            {
                printf("\n--- Enter details for Student %d ---\n", count + 1);

                printf("Enter Roll No: ");
                s[count].roll = getValidRoll();

                printf("Enter Name: ");
                scanf("%s", s[count].name);
                while (!isValidName(s[count].name))
                {
                    printf("Invalid! Name must contain only letters. Enter Name: ");
                    scanf("%s", s[count].name);
                }

                sum = 0;
                for (i = 0; i < 7; i++)
                {
                    printf("Enter Marks of %s: ", subjects[i]);
                    s[count].marks[i] = getValidMarks(subjects[i]);
                    sum += s[count].marks[i];
                }

                s[count].average = (sum / 700) * 100;
                count++;

                if (count >= 100)
                {
                    printf("Maximum 100 students reached!\n");
                    break;
                }
            }
            printf("\n%d student(s) added successfully!\n", n);
            break;

        case 2:
            if (count == 0)
            {
                printf("\nNo students added yet!\n");
            }
            else
            {
                for (j = 0; j < count; j++)
                {
                    displayReport(s[j], subjects);
                }
            }
            break;

        case 3:
            if (count == 0)
            {
                printf("\nNo students added yet!\n");
            }
            else
            {
                printf("\n--- Search By ---\n");
                printf("1. Roll Number\n");
                printf("2. Name\n");
                printf("Enter choice: ");
                int searchChoice;
                scanf("%d", &searchChoice);

                if (searchChoice == 1)
                    searchByRoll(s, count, subjects);
                else if (searchChoice == 2)
                    searchByName(s, count, subjects);
                else
                    printf("Invalid choice!\n");
            }
            break;

        case 4:
            if (count == 0)
            {
                printf("\nNo students added yet!\n");
            }
            else if (count == 1)
            {
                printf("\nOnly one student, no need to sort!\n");
            }
            else
            {
                sortStudents(s, count);
            }
            break;

        case 5:
            if (count == 0)
            {
                printf("\nNo students to save!\n");
            }
            else
            {
                saveToFile(s, count, subjects);
            }
            break;

        case 6:
            count = loadFromFile(s, subjects);
            break;

        case 7:
            if (count == 0)
            {
                printf("\nNo students to delete!\n");
            }
            else
            {
                deleteStudent(s, &count);
            }
            break;

        case 8:
            printf("\nExiting... Goodbye!\n");
            exit(0);

        default:
            printf("\nInvalid choice! Please enter 1 to 8.\n");
        }
    }

    return 0;
}
