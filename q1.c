#include <stdio.h>
#include <string.h>

struct Student
{
    char name[50];
    int roll;
    int m1, m2, m3;
    float percent;
    char grade[3];
};

struct Student s[100];
int n = 0;

void findGrade(float p, char g[])
{
    if (p >= 90)
        strcpy(g, "A+");
    else if (p >= 80)
        strcpy(g, "A");
    else if (p >= 70)
        strcpy(g, "B+");
    else if (p >= 60)
        strcpy(g, "B");
    else if (p >= 50)
        strcpy(g, "C");
    else
        strcpy(g, "F");
}

void flushInput()
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF); 
}

void addStudent()
{
    flushInput(); 
    printf("Enter name: ");
    fgets(s[n].name, sizeof(s[n].name), stdin);
    s[n].name[strcspn(s[n].name, "\n")] = '\0'; 

    printf("Enter roll number: ");
    scanf("%d", &s[n].roll);

    printf("Enter marks in 3 subjects: ");
    scanf("%d %d %d", &s[n].m1, &s[n].m2, &s[n].m3);

    if (s[n].m1 < 0 || s[n].m1 > 100 ||
        s[n].m2 < 0 || s[n].m2 > 100 ||
        s[n].m3 < 0 || s[n].m3 > 100)
    {
        printf("Invalid marks.\n");
        return;
    }

    s[n].percent = (s[n].m1 + s[n].m2 + s[n].m3) / 3.0;
    findGrade(s[n].percent, s[n].grade);

    n++;
}

void showAll()
{
    for (int i = 0; i < n; i++)
    {
        printf("%s  Roll:%d  Percent:%.2f  Grade:%s\n",
               s[i].name, s[i].roll, s[i].percent, s[i].grade);
    }
}

void searchByRoll()
{
    int r;
    printf("Enter roll: ");
    scanf("%d", &r);

    for (int i = 0; i < n; i++)
    {
        if (s[i].roll == r)
        {
            printf("%s %.2f %s\n", s[i].name, s[i].percent, s[i].grade);
            return;
        }
    }
    printf("Not found.\n");
}

void searchByName()
{
    char nm[50];
    flushInput();
    printf("Enter name: ");
    fgets(nm, sizeof(nm), stdin);
    nm[strcspn(nm, "\n")] = '\0'; 

    for (int i = 0; i < n; i++)
    {
        if (strcmp(s[i].name, nm) == 0)
        {
            printf("%s %.2f %s\n", s[i].name, s[i].percent, s[i].grade);
            return;
        }
    }
    printf("Not found.\n");
}

void findByGrade()
{
    char g[3];
    printf("Enter grade (A+, A, B+, B, C, F): ");
    scanf("%s", g);

    for (int i = 0; i < n; i++)
    {
        if (strcmp(s[i].grade, g) == 0)
            printf("%s %.2f\n", s[i].name, s[i].percent);
    }
}

void classAverage()
{
    float sum = 0;
    for (int i = 0; i < n; i++)
        sum += s[i].percent;

    float avg = sum / n;
    printf("Class average: %.2f\n", avg);

    printf("Above average:\n");
    for (int i = 0; i < n; i++)
        if (s[i].percent > avg)
            printf("%s %.2f\n", s[i].name, s[i].percent);

    printf("Below average:\n");
    for (int i = 0; i < n; i++)
        if (s[i].percent < avg)
            printf("%s %.2f\n", s[i].name, s[i].percent);
}

void showRank()
{
    struct Student temp;
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = i + 1; j < n; j++)
        {
            if (s[j].percent > s[i].percent)
            {
                temp = s[i];
                s[i] = s[j];
                s[j] = temp;
            }
        }
    }

    printf("Rank List:\n");
    for (int i = 0; i < n; i++)
        printf("%d. %s %.2f %s\n", i + 1, s[i].name, s[i].percent, s[i].grade);
}

int main()
{
    int choice;
    while (1)
    {
        printf("\nEnter your choice:\n1.Add Student\n2.Show All\n3.Search by Roll\n4.Search by Name\n5.Find by Grade\n6.Class Average\n7.Show Rank\n8.Exit\n");
        scanf("%d", &choice);

        if (choice == 1)
            addStudent();
        else if (choice == 2)
            showAll();
        else if (choice == 3)
            searchByRoll();
        else if (choice == 4)
            searchByName();
        else if (choice == 5)
            findByGrade();
        else if (choice == 6)
            classAverage();
        else if (choice == 7)
            showRank();
        else if (choice == 8)
            break;
    }
    return 0;
}
