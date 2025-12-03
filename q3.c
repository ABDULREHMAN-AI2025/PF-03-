#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct
{
    int id;
    char name[50];
    char designation[50];
    float salary;
} Employee;

void inputRecords(Employee employees[], int n)
{
    for (int i = 0; i < n; i++)
    {
        printf("--- Employee %d ---\n", i + 1);
        printf("Enter ID: ");
        scanf("%d", &employees[i].id);

        printf("Enter Name: ");
        scanf(" %[^\n]s", employees[i].name);

        printf("Enter Designation: ");
        scanf(" %[^\n]s", employees[i].designation);

        printf("Enter Salary: ");
        scanf("%f", &employees[i].salary);
    }
}

void displayEmployees(Employee employees[], int n)
{
    if (n == 0)
    {
        printf("No employee records to display.\n");
        return;
    }
    printf("\n--------------------------------------------------------------------------------\n");
    printf("| %-5s | %-20s | %-20s | %-10s |\n", "ID", "Name", "Designation", "Salary");
    printf("--------------------------------------------------------------------------------\n");
    for (int i = 0; i < n; i++)
    {
        printf("| %-5d | %-20s | %-20s | %-10.2f |\n",
               employees[i].id,
               employees[i].name,
               employees[i].designation,
               employees[i].salary);
    }
    printf("--------------------------------------------------------------------------------\n");
}

void findHighestSalary(Employee employees[], int n)
{
    if (n == 0)
    {
        printf("No employee records to analyze.\n");
        return;
    }

    int highestIndex = 0;
    for (int i = 1; i < n; i++)
    {
        if (employees[i].salary > employees[highestIndex].salary)
        {
            highestIndex = i;
        }
    }

    printf("\n--- Employee with the Highest Salary ---\n");
    printf("ID: %d\n", employees[highestIndex].id);
    printf("Name: %s\n", employees[highestIndex].name);
    printf("Designation: %s\n", employees[highestIndex].designation);
    printf("Salary: %.2f\n", employees[highestIndex].salary);
}

void searchEmployee(Employee employees[], int n)
{
    int searchType;
    printf("\nSearch By:\n1. ID\n2. Name\nEnter choice (1 or 2): ");
    scanf("%d", &searchType);

    int found = 0;

    if (searchType == 1)
    {
        int id;
        printf("Enter Employee ID: ");
        scanf("%d", &id);

        for (int i = 0; i < n; i++)
        {
            if (employees[i].id == id)
            {
                printf("\n--- Employee Found (ID %d) ---\n", id);
                printf("Name: %s\n", employees[i].name);
                printf("Designation: %s\n", employees[i].designation);
                printf("Salary: %.2f\n", employees[i].salary);
                found = 1;
                break;
            }
        }
    }
    else if (searchType == 2)
    {
        char name[50];
        printf("Enter Employee Name (case-sensitive): ");
        scanf(" %[^\n]s", name);

        for (int i = 0; i < n; i++)
        {
            if (strcmp(employees[i].name, name) == 0)
            {
                printf("\n--- Employee Found (Name: %s) ---\n", name);
                printf("ID: %d\n", employees[i].id);
                printf("Designation: %s\n", employees[i].designation);
                printf("Salary: %.2f\n", employees[i].salary);
                found = 1;
                break;
            }
        }
    }
    else
    {
        printf("Invalid search type.\n");
        return;
    }

    if (!found)
    {
        printf("Employee not found.\n");
    }
}

void applyBonus(Employee employees[], int n, float threshold, float percentage)
{
    printf("\n--- Applying %.2f%% Bonus to Salaries below %.2f ---\n", percentage, threshold);
    int updatedCount = 0;
    float factor = 1.0 + (percentage / 100.0);

    for (int i = 0; i < n; i++)
    {
        if (employees[i].salary < threshold)
        {
            employees[i].salary *= factor;
            printf("Updated %s (ID %d): New Salary %.2f\n", employees[i].name, employees[i].id, employees[i].salary);
            updatedCount++;
        }
    }
    printf("%d salaries updated.\n", updatedCount);
}

int main()
{
    int n;
    printf("Enter the number of employees (n): ");
    if (scanf("%d", &n) != 1 || n <= 0)
    {
        printf("Invalid number of employees.\n");
        return 1;
    }

    Employee *employees = (Employee *)malloc(n * sizeof(Employee));
    if (employees == NULL)
    {
        printf("Memory allocation failed.\n");
        return 1;
    }

    inputRecords(employees, n);

    displayEmployees(employees, n);

    findHighestSalary(employees, n);

    searchEmployee(employees, n);

    applyBonus(employees, n, 50000.00, 10.0);

    displayEmployees(employees, n);

    free(employees);
    return 0;
}