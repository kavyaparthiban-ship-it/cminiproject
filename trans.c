// Bank-account program reads a random-access file sequentially,
// updates data already written to the file, creates new data to
// be placed in the file, and deletes data previously in the file.

#include <stdio.h>
#include <stdlib.h>
#include <string.h> // Added for strcmp in searchByName

// clientData structure definition
struct clientData
{
    unsigned int acctNum; // account number
    char lastName[15];    // account last name
    char firstName[10];   // account first name
    double balance;       // account balance
};                        // end structure clientData

// prototypes
unsigned int enterChoice(void);
void textFile(FILE *readPtr);
void updateRecord(FILE *fPtr);
void newRecord(FILE *fPtr);
void deleteRecord(FILE *fPtr);

// --- NEW FEATURE PROTOTYPES ---
void transferFunds(FILE *fPtr);
void accountAudit(FILE *fPtr);
void searchByFullName(FILE *fPtr);

int main(int argc, char *argv[])
{
    FILE *cfPtr;         // credit.dat file pointer
    unsigned int choice; // user's choice

    // fopen opens the file; exits if file cannot be opened
    if ((cfPtr = fopen("credit.dat", "rb+")) == NULL)
    {
        printf("%s: File could not be opened.\n", argv[0]);
        exit(-1);
    }

    // enable user to specify action (Changed exit condition from 5 to 8)
    while ((choice = enterChoice()) != 8)
    {
        switch (choice)
        {
        // create text file from record file
        case 1:
            textFile(cfPtr);
            break;
        // update record
        case 2:
            updateRecord(cfPtr);
            break;
        // create record
        case 3:
            newRecord(cfPtr);
            break;
        // delete existing record
        case 4:
            deleteRecord(cfPtr);
            break;
        // --- NEW FEATURES ---
        case 5:
            transferFunds(cfPtr);
            break;
        case 6:
            accountAudit(cfPtr);
            break;
        case 7:
            searchByFullName(cfPtr);
            break;
        // display if user does not select valid choice
        default:
            puts("Incorrect choice");
            break;
        } // end switch
    }     // end while

    fclose(cfPtr); // fclose closes the file
    return 0;
} // end main

// create formatted text file for printing
void textFile(FILE *readPtr)
{
    FILE *writePtr; // accounts.txt file pointer
    int result;     // used to test whether fread read any bytes
    // create clientData with default information
    struct clientData client = {0, "", "", 0.0};

    // fopen opens the file; exits if file cannot be opened
    if ((writePtr = fopen("accounts.txt", "w")) == NULL)
    {
        puts("File could not be opened.");
    } // end if
    else
    {
        rewind(readPtr); // sets pointer to beginning of file
        fprintf(writePtr, "%-6s%-16s%-11s%10s\n", "Acct", "Last Name", "First Name", "Balance");

        // copy all records from random-access file into text file
        while (!feof(readPtr))
        {
            result = fread(&client, sizeof(struct clientData), 1, readPtr);

            // write single record to text file
            if (result != 0 && client.acctNum != 0)
            {
                fprintf(writePtr, "%-6d%-16s%-11s%10.2f\n", client.acctNum, client.lastName, client.firstName,
                        client.balance);
            } // end if
        }     // end while

        fclose(writePtr); // fclose closes the file
    }                     // end else
} // end function textFile

// update balance in record
void updateRecord(FILE *fPtr)
{
    unsigned int account; // account number
    double transaction;   // transaction amount
    // create clientData with no information
    struct clientData client = {0, "", "", 0.0};

    // obtain number of account to update
    printf("%s", "Enter account to update ( 1 - 100 ): ");
    scanf("%d", &account);

    // move file pointer to correct record in file
    fseek(fPtr, (account - 1) * sizeof(struct clientData), SEEK_SET);
    // read record from file
    fread(&client, sizeof(struct clientData), 1, fPtr);
    // display error if account does not exist
    if (client.acctNum == 0)
    {
        printf("Account #%d has no information.\n", account);
    }
    else
    { // update record
        printf("%-6d%-16s%-11s%10.2f\n\n", client.acctNum, client.lastName, client.firstName, client.balance);

        // request transaction amount from user
        printf("%s", "Enter charge ( + ) or payment ( - ): ");
        scanf("%lf", &transaction);
        client.balance += transaction; // update record balance

        printf("%-6d%-16s%-11s%10.2f\n", client.acctNum, client.lastName, client.firstName, client.balance);

        // move file pointer to correct record in file
        // move back by 1 record length
        fseek(fPtr, -(long)sizeof(struct clientData), SEEK_CUR);
        // write updated record over old record in file
        fwrite(&client, sizeof(struct clientData), 1, fPtr);
    } // end else
} // end function updateRecord

// delete an existing record
void deleteRecord(FILE *fPtr)
{
    struct clientData client;                       // stores record read from file
    struct clientData blankClient = {0, "", "", 0}; // blank client
    unsigned int accountNum;                        // account number

    // obtain number of account to delete
    printf("%s", "Enter account number to delete ( 1 - 100 ): ");
    scanf("%d", &accountNum);

    // move file pointer to correct record in file
    fseek(fPtr, (accountNum - 1) * sizeof(struct clientData), SEEK_SET);
    // read record from file
    fread(&client, sizeof(struct clientData), 1, fPtr);
    // display error if record does not exist
    if (client.acctNum == 0)
    {
        printf("Account %d does not exist.\n", accountNum);
    } // end if
    else
    { // delete record
        // move file pointer to correct record in file
        fseek(fPtr, (accountNum - 1) * sizeof(struct clientData), SEEK_SET);
        // replace existing record with blank record
        fwrite(&blankClient, sizeof(struct clientData), 1, fPtr);
    } // end else
} // end function deleteRecord

// create and insert record
void newRecord(FILE *fPtr)
{
    // create clientData with default information
    struct clientData client = {0, "", "", 0.0};
    unsigned int accountNum; // account number

    // obtain number of account to create
    printf("%s", "Enter new account number ( 1 - 100 ): ");
    scanf("%d", &accountNum);

    // move file pointer to correct record in file
    fseek(fPtr, (accountNum - 1) * sizeof(struct clientData), SEEK_SET);
    // read record from file
    fread(&client, sizeof(struct clientData), 1, fPtr);
    // display error if account already exists
    if (client.acctNum != 0)
    {
        printf("Account #%d already contains information.\n", client.acctNum);
    } // end if
    else
    { // create record
        // user enters last name, first name and balance
        printf("%s", "Enter lastname, firstname, balance\n? ");
        scanf("%14s%9s%lf", client.lastName, client.firstName, &client.balance);

        client.acctNum = accountNum;
        // move file pointer to correct record in file
        fseek(fPtr, (client.acctNum - 1) * sizeof(struct clientData), SEEK_SET);
        // insert record in file
        fwrite(&client, sizeof(struct clientData), 1, fPtr);
    } // end else
} // end function newRecord

// enable user to input menu choice
unsigned int enterChoice(void)
{
    unsigned int menuChoice; // variable to store user's choice
    // display available options (Updated to include new features)
    printf("%s", "\nEnter your choice\n"
                 "1 - store a formatted text file of accounts called\n"
                 "    \"accounts.txt\" for printing\n"
                 "2 - update an account\n"
                 "3 - add a new account\n"
                 "4 - delete an account\n"
                 "5 - transfer funds between accounts (NEW)\n"
                 "6 - view global account audit (NEW)\n"
                 "7 - search for an account by name (NEW)\n"
                 "8 - end program\n? ");

    scanf("%u", &menuChoice); // receive choice from user
    return menuChoice;
} // end function enterChoice

// =========================================================
// NEW FEATURES (IMPLEMENTED AT BOTTOM)
// =========================================================

void transferFunds(FILE *fPtr) {
    unsigned int from, to; double amt;
    struct clientData s = {0, "", "", 0.0}, t = {0, "", "", 0.0};

    // Step 1: Check Source
    printf("Enter Source Account: "); scanf("%u", &from);
    fseek(fPtr, (from - 1) * sizeof(struct clientData), SEEK_SET);
    fread(&s, sizeof(struct clientData), 1, fPtr);

    if (s.acctNum == 0) {
        printf("Error: Source Account #%u does not exist.\n", from);
        return;
    }
    printf(">> Source Found: %s %s | Current Balance: $%.2f\n", s.firstName, s.lastName, s.balance);

    // Step 2: Check Destination
    printf("\nEnter Destination Account: "); scanf("%u", &to);
    if (from == to) { puts("Error: Source and Destination cannot be the same."); return; }
    
    fseek(fPtr, (to - 1) * sizeof(struct clientData), SEEK_SET);
    fread(&t, sizeof(struct clientData), 1, fPtr);

    if (t.acctNum == 0) {
        printf("Error: Destination Account #%u does not exist.\n", to);
        return;
    }
    printf(">> Destination Found: %s %s\n", t.firstName, t.lastName);

    // Step 3: Amount
    printf("\nEnter amount to transfer: "); scanf("%lf", &amt);
    if (amt > s.balance) { 
        printf("Error: Insufficient funds. (You only have $%.2f)\n", s.balance); 
    } else if (amt <= 0) {
        puts("Error: Transfer amount must be positive.");
    } else {
        s.balance -= amt; t.balance += amt;
        fseek(fPtr, (from - 1) * sizeof(struct clientData), SEEK_SET);
        fwrite(&s, sizeof(struct clientData), 1, fPtr);
        fseek(fPtr, (to - 1) * sizeof(struct clientData), SEEK_SET);
        fwrite(&t, sizeof(struct clientData), 1, fPtr);
        printf("\n*** Success! $%.2f moved from %s to %s. ***\n", amt, s.lastName, t.lastName);
    }
}

void accountAudit(FILE *fPtr) {
    struct clientData client = {0, "", "", 0.0};
    struct clientData richest = {0, "", "", -1.0};
    double totalBankMoney = 0.0;
    int count = 0;

    rewind(fPtr);
    while (fread(&client, sizeof(struct clientData), 1, fPtr) == 1) {
        if (client.acctNum != 0) {
            count++; totalBankMoney += client.balance;
            if (client.balance > richest.balance) richest = client;
        }
    }
    printf("\n--- BANK AUDIT ---\nTotal Deposits: $%.2f\nTop Client: %s (Acct #%d)\n", 
           totalBankMoney, richest.lastName, richest.acctNum);
}

// Fixed function name to match prototype and case 7
void searchByFullName(FILE *fPtr) {
    char sFirst[10], sLast[15];
    struct clientData client = {0, "", "", 0.0};
    int found = 0;

    printf("Enter First Name: "); scanf("%9s", sFirst);
    printf("Enter Last Name: ");  scanf("%14s", sLast);

    printf("\n%-6s%-16s%-11s%10s\n", "Acct", "Last Name", "First Name", "Balance");
    printf("---------------------------------------------\n");
    
    rewind(fPtr);
    while (fread(&client, sizeof(struct clientData), 1, fPtr) == 1) {
        if (client.acctNum != 0 && strcmp(client.firstName, sFirst) == 0 && strcmp(client.lastName, sLast) == 0) {
            printf("%-6d%-16s%-11s%10.2f\n", client.acctNum, client.lastName, client.firstName, client.balance);
            found = 1;
        }
    }
    if (!found) printf("No record found for %s %s.\n", sFirst, sLast);
}