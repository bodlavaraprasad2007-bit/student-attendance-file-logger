
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

struct Attendance
{
    char rollNo[30];
    char name[50];
    char status;
};

// Function to calculate attendance percentage
float calculatePercentage(struct Attendance *a, int n)
{
    int present = 0;

    for (int i = 0; i < n; i++)
    {
        if (a[i].status == 'P')
        {
            present++;
        }
    }

    return (float)present / n * 100;
}

// Function to display attendance
void displayAttendance(struct Attendance *a, int n)
{
    printf("\n--------- ATTENDANCE REPORT ---------\n");
    printf("Roll Number\tName\t\tStatus\n");

    for (int i = 0; i < n; i++)
    {
        printf("%s\t%s\t\t%s\n",
               a[i].rollNo,
               a[i].name,
               a[i].status == 'P' ? "Present" : "Absent");
    }
}

// Main function
int main()
{
    struct Attendance students[MAX];
    int n = 0;
    char choice;

    FILE *fp;

    // Open roster file
    fp = fopen("roster.txt", "r");

    if (fp == NULL)
    {
        printf("Error opening roster.txt file!\n");
        return 1;
    }

    // Read student details from file
    while (n < MAX &&
           fscanf(fp, "%29[^,],%49[^\n]\n",
                  students[n].rollNo,
                  students[n].name) == 2)
    {
        students[n].status = 'A';
        n++;
    }

    fclose(fp);

    if (n == 0)
    {
        printf("No student records found!\n");
        return 1;
    }

    printf("Total Students: %d\n", n);

    // Mark attendance
    printf("\nEnter P for Present and A for Absent\n");

    for (int i = 0; i < n; i++)
    {
        printf("\n%s - %s: ",
               students[i].rollNo,
               students[i].name);

        scanf(" %c", &choice);

        while (choice != 'P' && choice != 'p' &&
               choice != 'A' && choice != 'a')
        {
            printf("Invalid input! Enter P or A: ");
            scanf(" %c", &choice);
        }

        if (choice == 'P' || choice == 'p')
        {
            students[i].status = 'P';
        }
        else
        {
            students[i].status = 'A';
        }
    }

    // Display attendance
    displayAttendance(students, n);

    // Calculate percentage using pointer function
    float percentage = calculatePercentage(students, n);

    printf("\nOverall Attendance Percentage: %.2f%%\n",
           percentage);

    // Get current date
    time_t now;
    time(&now);

    struct tm *date = localtime(&now);

    char filename[50];

    sprintf(filename, "Attendance_%04d-%02d-%02d.txt",
            date->tm_year + 1900,
            date->tm_mon + 1,
            date->tm_mday);

    // Save report to file
    fp = fopen(filename, "w");

    if (fp == NULL)
    {
        printf("Error creating report file!\n");
        return 1;
    }

    fprintf(fp, "STUDENT ATTENDANCE REPORT\n");
    fprintf(fp, "Date: %02d-%02d-%04d\n\n",
            date->tm_mday,
            date->tm_mon + 1,
            date->tm_year + 1900);

    fprintf(fp, "Roll Number\tName\t\tStatus\n");

    for (int i = 0; i < n; i++)
    {
        fprintf(fp, "%s\t%s\t\t%s\n",
                students[i].rollNo,
                students[i].name,
                students[i].status == 'P' ?
                "Present" : "Absent");
    }

    fprintf(fp, "\nOverall Attendance Percentage: %.2f%%\n",
            percentage);

    fclose(fp);

    printf("\nAttendance report saved successfully!");
    printf("\nFile Name: %s\n", filename);

    return 0;
}
