#include <stdio.h>
#include <string.h>

struct Transaction
{
    char date[20];
    char type[20];
    float amount;
};

struct Account
{
    char name[50];
    int accNo;
    char type[20];
    float balance;
    char createdDate[20];
    char lastDate[20];
    struct Transaction history[50];
    int tCount;
};

struct Account a[50];
int n = 0;

// Clear input buffer
void flushInput()
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;
}

float getMin(char type[])
{
    if (strcmp(type, "Savings") == 0)
        return 1000;
    if (strcmp(type, "Current") == 0)
        return 5000;
    if (strcmp(type, "Fixed") == 0)
        return 10000;
    return 0;
}

float getInterest(char type[])
{
    if (strcmp(type, "Savings") == 0)
        return 0.04;
    if (strcmp(type, "Fixed") == 0)
        return 0.07;
    return 0.0;
}

void addAccount()
{
    flushInput();
    printf("Enter account holder name: ");
    fgets(a[n].name, sizeof(a[n].name), stdin);
    a[n].name[strcspn(a[n].name, "\n")] = '\0';

    printf("Enter account number: ");
    scanf("%d", &a[n].accNo);

    flushInput();
    printf("Enter account type (Savings/Current/Fixed): ");
    fgets(a[n].type, sizeof(a[n].type), stdin);
    a[n].type[strcspn(a[n].type, "\n")] = '\0';

    printf("Enter opening date (dd/mm/yyyy): ");
    fgets(a[n].createdDate, sizeof(a[n].createdDate), stdin);
    a[n].createdDate[strcspn(a[n].createdDate, "\n")] = '\0';

    a[n].balance = getMin(a[n].type);
    strcpy(a[n].lastDate, a[n].createdDate);
    a[n].tCount = 0;

    printf("Account created with balance %.2f\n", a[n].balance);
    n++;
}

void deposit()
{
    int ac, i;
    float amt;
    char d[20];

    printf("Enter account number: ");
    scanf("%d", &ac);

    for (i = 0; i < n; i++)
    {
        if (a[i].accNo == ac)
        {
            printf("Enter amount to deposit: ");
            scanf("%f", &amt);

            flushInput();
            printf("Enter date (dd/mm/yyyy): ");
            fgets(d, sizeof(d), stdin);
            d[strcspn(d, "\n")] = '\0';

            a[i].balance += amt;
            strcpy(a[i].lastDate, d);

            strcpy(a[i].history[a[i].tCount].date, d);
            strcpy(a[i].history[a[i].tCount].type, "Deposit");
            a[i].history[a[i].tCount].amount = amt;
            a[i].tCount++;

            printf("Amount added. New balance: %.2f\n", a[i].balance);
            return;
        }
    }
    printf("Account not found.\n");
}

void withdraw()
{
    int ac, i;
    float amt;
    char d[20];

    printf("Enter account number: ");
    scanf("%d", &ac);

    for (i = 0; i < n; i++)
    {
        if (a[i].accNo == ac)
        {
            printf("Enter amount to withdraw: ");
            scanf("%f", &amt);

            float minBalance = getMin(a[i].type);
            if (a[i].balance - amt < minBalance)
            {
                printf("Not enough balance.\n");
                return;
            }

            flushInput();
            printf("Enter date (dd/mm/yyyy): ");
            fgets(d, sizeof(d), stdin);
            d[strcspn(d, "\n")] = '\0';

            a[i].balance -= amt;
            strcpy(a[i].lastDate, d);

            strcpy(a[i].history[a[i].tCount].date, d);
            strcpy(a[i].history[a[i].tCount].type, "Withdraw");
            a[i].history[a[i].tCount].amount = amt;
            a[i].tCount++;

            printf("Amount withdrawn. New balance: %.2f\n", a[i].balance);
            return;
        }
    }
    printf("Account not found.\n");
}

void showAccount()
{
    int ac, i, j;
    printf("Enter account number: ");
    scanf("%d", &ac);

    for (i = 0; i < n; i++)
    {
        if (a[i].accNo == ac)
        {
            printf("Name: %s\n", a[i].name);
            printf("Type: %s\n", a[i].type);
            printf("Balance: %.2f\n", a[i].balance);
            printf("Created: %s\n", a[i].createdDate);
            printf("Last transaction: %s\n", a[i].lastDate);

            printf("History:\n");
            for (j = 0; j < a[i].tCount; j++)
            {
                printf("%s  %s  %.2f\n",
                       a[i].history[j].date,
                       a[i].history[j].type,
                       a[i].history[j].amount);
            }
            return;
        }
    }
    printf("Account not found.\n");
}

void interestCheck()
{
    int ac, i;
    printf("Enter account number: ");
    scanf("%d", &ac);

    for (i = 0; i < n; i++)
    {
        if (a[i].accNo == ac)
        {
            float rate = getInterest(a[i].type);
            float interest = a[i].balance * rate;
            printf("Interest for this year: %.2f\n", interest);
            return;
        }
    }
    printf("Account not found.\n");
}

int main()
{
    int choice;

    while (1)
    {
        printf("\n1. Create Account\n2. Deposit\n3. Withdraw\n4. Show Account\n5. Interest Check\n6. Exit\n");
        printf("Choice: ");
        if (scanf("%d", &choice) != 1)
        { // handle non-number input
            printf("Invalid input. Try again.\n");
            flushInput();
            continue;
        }

        switch (choice)
        {
        case 1:
            addAccount();
            break;
        case 2:
            deposit();
            break;
        case 3:
            withdraw();
            break;
        case 4:
            showAccount();
            break;
        case 5:
            interestCheck();
            break;
        case 6:
            return 0;
        default:
            printf("Invalid choice.\n");
        }
    }
}
