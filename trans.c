#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct clientData
{
    unsigned int acctNum;
    char lastName[15];
    char firstName[10];
    double balance;
};

unsigned int enterChoice(void);
void textFile(FILE *readPtr);
void updateRecord(FILE *fPtr);
void newRecord(FILE *fPtr);
void deleteRecord(FILE *fPtr);
void transferFunds(FILE *fPtr);
void searchByFullName(FILE *fPtr);
void listAllAccounts(FILE *fPtr);
void sortAccounts(FILE *fPtr);
void renameAccount(FILE *fPtr);
void initializeFile(FILE *fPtr);
void clearDatabase(FILE *fPtr);

int main(void)
{
    FILE *cfPtr;
    unsigned int choice;

    if ((cfPtr = fopen("credit.dat", "rb+")) == NULL)
    {
        cfPtr = fopen("credit.dat", "wb+");
        if (cfPtr == NULL)
        {
            printf("File could not be opened.\n");
            exit(-1);
        }
        initializeFile(cfPtr);
    }

    while ((choice = enterChoice()) != 11)
    {
        switch (choice)
        {
        case 1:
            textFile(cfPtr);
            break;
        case 2:
            updateRecord(cfPtr);
            break;
        case 3:
            newRecord(cfPtr);
            break;
        case 4:
            deleteRecord(cfPtr);
            break;
        case 5:
            transferFunds(cfPtr);
            break;
        case 6:
            listAllAccounts(cfPtr);
            break;
        case 7:
            searchByFullName(cfPtr);
            break;
        case 8:
            sortAccounts(cfPtr);
            break;
        case 9:
            renameAccount(cfPtr);
            break;
        case 10:
            clearDatabase(cfPtr);
            break;
        default:
            puts("Incorrect choice");
            break;
        }
    }

    fclose(cfPtr);
    return 0;
}

void textFile(FILE *readPtr)
{
    FILE *writePtr;
    int result;
    struct clientData client = {0, "", "", 0.0};

    if ((writePtr = fopen("accounts.txt", "w")) == NULL)
    {
        puts("File could not be opened.");
    }
    else
    {
        rewind(readPtr);
        fprintf(writePtr, "%-6s%-16s%-11s%10s\n", "Acct", "Last Name", "First Name", "Balance");

        while (!feof(readPtr))
        {
            result = fread(&client, sizeof(struct clientData), 1, readPtr);

            if (result != 0 && client.acctNum != 0)
            {
                fprintf(writePtr, "%-6d%-16s%-11s%10.2f\n", client.acctNum, client.lastName, client.firstName,
                        client.balance);
            }
        }

        fclose(writePtr);
    }
}

void updateRecord(FILE *fPtr)
{
    unsigned int account;
    double transaction;
    struct clientData client = {0, "", "", 0.0};

    printf("%s", "Enter account to update ( 1 - 100 ): ");
    scanf("%d", &account);

    fseek(fPtr, (account - 1) * sizeof(struct clientData), SEEK_SET);
    fread(&client, sizeof(struct clientData), 1, fPtr);

    if (client.acctNum == 0)
    {
        printf("Account #%d has no information.\n", account);
    }
    else
    {
        printf("%-6d%-16s%-11s%10.2f\n\n", client.acctNum, client.lastName, client.firstName, client.balance);

        printf("%s", "Enter charge ( + ) or payment ( - ): ");
        scanf("%lf", &transaction);
        client.balance += transaction;

        printf("%-6d%-16s%-11s%10.2f\n", client.acctNum, client.lastName, client.firstName, client.balance);

        fseek(fPtr, -(long)sizeof(struct clientData), SEEK_CUR);
        fwrite(&client, sizeof(struct clientData), 1, fPtr);
    }
}

void deleteRecord(FILE *fPtr)
{
    struct clientData client;
    struct clientData blankClient = {0, "", "", 0};
    unsigned int accountNum;

    printf("%s", "Enter account number to delete ( 1 - 100 ): ");
    scanf("%d", &accountNum);

    fseek(fPtr, (accountNum - 1) * sizeof(struct clientData), SEEK_SET);
    fread(&client, sizeof(struct clientData), 1, fPtr);

    if (client.acctNum == 0)
    {
        printf("Account %d does not exist.\n", accountNum);
    }
    else
    {
        fseek(fPtr, (accountNum - 1) * sizeof(struct clientData), SEEK_SET);
        fwrite(&blankClient, sizeof(struct clientData), 1, fPtr);
    }
}

void newRecord(FILE *fPtr)
{
    struct clientData client = {0, "", "", 0.0};
    unsigned int accountNum;

    printf("%s", "Enter new account number ( 1 - 100 ): ");
    scanf("%d", &accountNum);

    fseek(fPtr, (accountNum - 1) * sizeof(struct clientData), SEEK_SET);
    fread(&client, sizeof(struct clientData), 1, fPtr);

    if (client.acctNum != 0)
    {
        printf("Account #%d already contains information.\n", client.acctNum);
    }
    else
    {
        printf("%s", "Enter lastname, firstname, balance\n? ");
        scanf("%14s%9s%lf", client.lastName, client.firstName, &client.balance);

        client.acctNum = accountNum;
        fseek(fPtr, (client.acctNum - 1) * sizeof(struct clientData), SEEK_SET);
        fwrite(&client, sizeof(struct clientData), 1, fPtr);
    }
}

unsigned int enterChoice(void)
{
    unsigned int menuChoice;

    printf("%s", "\nEnter your choice\n"
                "1 - export accounts to text file\n"
                "2 - update an account\n"
                "3 - add a new account\n"
                "4 - delete an account\n"
                "5 - transfer funds between accounts\n"
                "6 - list all accounts\n"
                "7 - search for an account by name\n"
                "8 - sort accounts\n"
                "9 - rename account holder\n"
                "10 - clear all accounts\n"
                "11 - exit\n? ");
    scanf("%u", &menuChoice);
    return menuChoice;
}

void initializeFile(FILE *fPtr)
{
    struct clientData blankClient = {0, "", "", 0.0};

    for (int i = 0; i < 100; i++)
        fwrite(&blankClient, sizeof(struct clientData), 1, fPtr);

    rewind(fPtr);
}

void transferFunds(FILE *fPtr)
{
    unsigned int from, to;
    double amt;
    struct clientData s = {0, "", "", 0.0}, t = {0, "", "", 0.0};

    printf("Enter Source Account: ");
    scanf("%u", &from);
    fseek(fPtr, (from - 1) * sizeof(struct clientData), SEEK_SET);
    fread(&s, sizeof(struct clientData), 1, fPtr);

    if (s.acctNum == 0)
    {
        printf("Error: Source Account #%u does not exist.\n", from);
        return;
    }
    printf("Source: %s %s | Balance: $%.2f\n", s.firstName, s.lastName, s.balance);

    printf("Enter Destination Account: ");
    scanf("%u", &to);
    if (from == to)
    {
        puts("Error: Cannot transfer to the same account.");
        return;
    }

    fseek(fPtr, (to - 1) * sizeof(struct clientData), SEEK_SET);
    fread(&t, sizeof(struct clientData), 1, fPtr);

    if (t.acctNum == 0)
    {
        printf("Error: Destination Account #%u does not exist.\n", to);
        return;
    }
    printf("Destination: %s %s\n", t.firstName, t.lastName);

    printf("Enter amount to transfer: ");
    scanf("%lf", &amt);

    if (amt > s.balance)
    {
        printf("Error: Insufficient funds. (Balance: $%.2f)\n", s.balance);
    }
    else if (amt <= 0)
    {
        puts("Error: Amount must be positive.");
    }
    else
    {
        s.balance -= amt;
        t.balance += amt;

        fseek(fPtr, (from - 1) * sizeof(struct clientData), SEEK_SET);
        fwrite(&s, sizeof(struct clientData), 1, fPtr);
        fseek(fPtr, (to - 1) * sizeof(struct clientData), SEEK_SET);
        fwrite(&t, sizeof(struct clientData), 1, fPtr);

        printf("Transferred $%.2f from %s to %s.\n", amt, s.lastName, t.lastName);
    }
}

void searchByFullName(FILE *fPtr)
{
    char sFirst[10], sLast[15];
    struct clientData client = {0, "", "", 0.0};
    int found = 0;

    printf("Enter First Name: ");
    scanf("%9s", sFirst);
    printf("Enter Last Name: ");
    scanf("%14s", sLast);

    printf("\n%-6s%-16s%-11s%10s\n", "Acct", "Last Name", "First Name", "Balance");
    printf("---------------------------------------------\n");

    rewind(fPtr);
    while (fread(&client, sizeof(struct clientData), 1, fPtr) == 1)
    {
        if (client.acctNum != 0 && strcmp(client.firstName, sFirst) == 0 && strcmp(client.lastName, sLast) == 0)
        {
            printf("%-6d%-16s%-11s%10.2f\n", client.acctNum, client.lastName, client.firstName, client.balance);
            found = 1;
        }
    }

    if (!found)
        printf("No record found for %s %s.\n", sFirst, sLast);
}

void listAllAccounts(FILE *fPtr)
{
    struct clientData client;
    double total = 0.0;
    int count = 0;

    rewind(fPtr);
    printf("\n%-6s%-16s%-11s%10s\n", "Acct", "Last Name", "First Name", "Balance");
    printf("----------------------------------------------\n");

    while (fread(&client, sizeof(struct clientData), 1, fPtr) == 1)
    {
        if (client.acctNum == 0)
            continue;

        printf("%-6d%-16s%-11s%10.2f\n",
               client.acctNum, client.lastName,
               client.firstName, client.balance);
        total += client.balance;
        count++;
    }

    if (count == 0)
    {
        puts("No accounts in the system.");
        return;
    }

    printf("----------------------------------------------\n");
    printf("%-33s%10.2f\n", "TOTAL BALANCE:", total);
    printf("Total accounts: %d\n", count);
}

static int cmpBalanceDesc(const void *a, const void *b)
{
    double x = ((const struct clientData *)a)->balance;
    double y = ((const struct clientData *)b)->balance;
    return (y > x) - (y < x);
}

static int cmpLastName(const void *a, const void *b)
{
    return strcmp(((const struct clientData *)a)->lastName,
                  ((const struct clientData *)b)->lastName);
}

void sortAccounts(FILE *fPtr)
{
    struct clientData pool[100];
    int n = 0;
    struct clientData tmp;

    rewind(fPtr);
    while (fread(&tmp, sizeof(struct clientData), 1, fPtr) == 1)
        if (tmp.acctNum != 0)
            pool[n++] = tmp;

    if (n == 0)
    {
        puts("No accounts to sort.");
        return;
    }

    printf("Sort by:\n"
           "  1 - Balance (highest first)\n"
           "  2 - Last Name (A to Z)\n"
           "Choice: ");
    unsigned int c;
    scanf("%u", &c);

    if (c == 1)
        qsort(pool, (size_t)n, sizeof(struct clientData), cmpBalanceDesc);
    else if (c == 2)
        qsort(pool, (size_t)n, sizeof(struct clientData), cmpLastName);
    else
    {
        puts("Invalid option.");
        return;
    }

    printf("\n%-4s  %-6s%-16s%-11s%10s\n", "Rank", "Acct", "Last Name", "First Name", "Balance");
    printf("----------------------------------------------------\n");

    for (int i = 0; i < n; i++)
        printf("%-4d  %-6d%-16s%-11s%10.2f\n",
               i + 1, pool[i].acctNum, pool[i].lastName,
               pool[i].firstName, pool[i].balance);
}

void renameAccount(FILE *fPtr)
{
    unsigned int accountNum;
    struct clientData client = {0, "", "", 0.0};

    printf("Enter account number to rename ( 1 - 100 ): ");
    scanf("%d", &accountNum);

    fseek(fPtr, (accountNum - 1) * sizeof(struct clientData), SEEK_SET);
    fread(&client, sizeof(struct clientData), 1, fPtr);

    if (client.acctNum == 0)
    {
        printf("Account #%d does not exist.\n", accountNum);
        return;
    }

    printf("Current name: %s %s\n", client.firstName, client.lastName);
    printf("Enter new firstname lastname: ");
    scanf("%9s%14s", client.firstName, client.lastName);

    fseek(fPtr, (accountNum - 1) * sizeof(struct clientData), SEEK_SET);
    fwrite(&client, sizeof(struct clientData), 1, fPtr);

    printf("Account #%d renamed to %s %s.\n",
           accountNum, client.firstName, client.lastName);
}

void clearDatabase(FILE *fPtr)
{
    char confirm;

    printf("WARNING: This will delete ALL accounts. Continue? (y/n): ");
    scanf(" %c", &confirm);

    if (confirm == 'y' || confirm == 'Y')
    {
        rewind(fPtr);
        initializeFile(fPtr);
        puts("Database cleared successfully.");
    }
    else
    {
        puts("Cancelled.");
    }
}
