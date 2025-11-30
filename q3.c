#include <stdio.h>
#include <string.h>

struct Employee
{
    int id;
    char name[50];
    char dept[20];
    char desig[20];
    float salary;
    int joinYear;
    char phone[20];
    char email[50];
};

struct Employee e[100];
int n = 0;
int currentYear = 2025;

int calcExp(int y)
{
    return currentYear - y;
}

void addEmployee()
{
    printf("Enter employee id: ");
    scanf("%d", &e[n].id);

    printf("Enter name: ");
    scanf("%s", e[n].name);

    printf("Enter department (IT/HR/Finance/Marketing/Operations): ");
    scanf("%s", e[n].dept);

    printf("Enter designation (Intern/Junior/Senior/Manager/Director): ");
    scanf("%s", e[n].desig);

    printf("Enter salary: ");
    scanf("%f", &e[n].salary);

    printf("Enter joining year: ");
    scanf("%d", &e[n].joinYear);

    printf("Enter phone: ");
    scanf("%s", e[n].phone);

    printf("Enter email: ");
    scanf("%s", e[n].email);

    n++;
}

void showAll()
{
    int i;
    for (i = 0; i < n; i++)
    {
        printf("%d  %s  %s  %s  %.2f  %d  %s  %s\n",
               e[i].id, e[i].name, e[i].dept, e[i].desig,
               e[i].salary, e[i].joinYear, e[i].phone, e[i].email);
    }
}

void searchDept()
{
    char d[20];
    int i;
    printf("Enter department: ");
    scanf("%s", d);

    for (i = 0; i < n; i++)
        if (strcmp(e[i].dept, d) == 0)
            printf("%s %.2f %s\n", e[i].name, e[i].salary, e[i].desig);
}

void searchDesig()
{
    char d[20];
    int i;
    printf("Enter designation: ");
    scanf("%s", d);

    for (i = 0; i < n; i++)
        if (strcmp(e[i].desig, d) == 0)
            printf("%s %.2f %s\n", e[i].name, e[i].salary, e[i].dept);
}

void searchExp()
{
    int exp, i;
    printf("Enter minimum years of experience: ");
    scanf("%d", &exp);

    for (i = 0; i < n; i++)
        if (calcExp(e[i].joinYear) >= exp)
            printf("%s %d years\n", e[i].name, calcExp(e[i].joinYear));
}

void deptSalaryStats()
{
    char d[20];
    int count = 0;
    float sum = 0;
    int i;

    printf("Enter department: ");
    scanf("%s", d);

    for (i = 0; i < n; i++)
    {
        if (strcmp(e[i].dept, d) == 0)
        {
            sum += e[i].salary;
            count++;
        }
    }

    if (count == 0)
    {
        printf("No employees in this department.\n");
        return;
    }

    printf("Total salary: %.2f\n", sum);
    printf("Average salary: %.2f\n", sum / count);
}

void appraisal()
{
    int id, i, inc;
    printf("Enter employee ID: ");
    scanf("%d", &id);

    for (i = 0; i < n; i++)
    {
        if (e[i].id == id)
        {
            printf("Enter increment percent (5-15): ");
            scanf("%d", &inc);

            float add = (e[i].salary * inc) / 100.0;
            e[i].salary += add;

            printf("New salary: %.2f\n", e[i].salary);
            return;
        }
    }

    printf("Employee not found.\n");
}

void promotion()
{
    int i;
    printf("Employees eligible for promotion (3+ years):\n");

    for (i = 0; i < n; i++)
    {
        if (calcExp(e[i].joinYear) >= 3)
            printf("%s  %s  %d years\n",
                   e[i].name, e[i].desig, calcExp(e[i].joinYear));
    }
}

int main()
{
    int choice;

    while (1)
    {
        printf("\n1.Add Employee\n2.Show All\n3.Search by Department\n4.Search by Designation\n5.Search by Experience\n6.Department Salary Stats\n7.Appraisal\n8.Promotion List\n9.Exit\n");
        printf("Choice: ");
        scanf("%d", &choice);

        if (choice == 1)
            addEmployee();
        else if (choice == 2)
            showAll();
        else if (choice == 3)
            searchDept();
        else if (choice == 4)
            searchDesig();
        else if (choice == 5)
            searchExp();
        else if (choice == 6)
            deptSalaryStats();
        else if (choice == 7)
            appraisal();
        else if (choice == 8)
            promotion();
        else if (choice == 9)
            break;
    }

    return 0;
}
