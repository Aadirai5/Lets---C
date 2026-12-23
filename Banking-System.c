
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure for bank account
struct Account
{
    int accountNumber;
    char name[50];
    float balance;
};

// Function declarations
void createAccount();
void viewAccounts();
void searchAccount();
void deposit();
void withdraw();
void updateAccount();
void transactionHistory();

// Create account
void createAccount()
{
    struct Account a;
    FILE *fp;

    printf("\nEnter Account Number: ");
    if (scanf("%d", &a.accountNumber) != 1 ||
        a.accountNumber <= 0)
    {
        printf("Invalid account number!\n");
        while (getchar() != '\n');
        return;
    }

    fp = fopen("bank.dat", "rb");
    struct Account temp;

    if (fp != NULL)
    {
        while (fread(&temp, sizeof(temp), 1, fp) == 1)
        {
            if (temp.accountNumber == a.accountNumber)
            {
                printf("Account already exists!\n");
                fclose(fp);
                return;
            }
        }
        fclose(fp);
    }

    getchar();

    printf("Enter Account Holder Name: ");
    if (fgets(a.name, sizeof(a.name), stdin) == NULL)
        return;

    a.name[strcspn(a.name, "\n")] = '\0';

    if (strlen(a.name) == 0)
    {
        printf("Name cannot be empty!\n");
        return;
    }

    printf("Enter Initial Balance: ");
    if (scanf("%f", &a.balance) != 1 ||
        a.balance < 0)
    {
        printf("Invalid balance!\n");
        while (getchar() != '\n');
        return;
    }

    fp = fopen("bank.dat", "ab");

    if (fp == NULL)
    {
        printf("File error!\n");
        return;
    }

    if (fwrite(&a, sizeof(a), 1, fp) != 1)
        printf("Error saving account!\n");
    else
        printf("Account created successfully!\n");

    fclose(fp);
}

// View all accounts
void viewAccounts()
{
    struct Account a;
    FILE *fp = fopen("bank.dat", "rb");

    if (fp == NULL)
    {
        printf("No accounts found!\n");
        return;
    }

    printf("\n------ ALL BANK ACCOUNTS ------\n");

    while (fread(&a, sizeof(a), 1, fp) == 1)
    {
        printf("\nAccount Number: %d", a.accountNumber);
        printf("\nName: %s", a.name);
        printf("\nBalance: %.2f\n", a.balance);
    }

    if (ferror(fp))
        printf("Error reading file!\n");

    fclose(fp);
}

// Search account
void searchAccount()
{
    struct Account a;
    int number, found = 0;

    FILE *fp = fopen("bank.dat", "rb");

    if (fp == NULL)
    {
        printf("No accounts found!\n");
        return;
    }

    printf("\nEnter Account Number: ");

    if (scanf("%d", &number) != 1 || number <= 0)
    {
        printf("Invalid account number!\n");
        while (getchar() != '\n');
        fclose(fp);
        return;
    }

    while (fread(&a, sizeof(a), 1, fp) == 1)
    {
        if (a.accountNumber == number)
        {
            printf("\nAccount Found!");
            printf("\nName: %s", a.name);
            printf("\nBalance: %.2f\n", a.balance);
            found = 1;
            break;
        }
    }

    if (ferror(fp))
        printf("Error reading file!\n");
    else if (!found)
        printf("Account not found!\n");

    fclose(fp);
}

// Save transaction history
void saveTransaction(int number, const char *type, float amount)
{
    FILE *fp = fopen("transactions.txt", "a");

    if (fp == NULL)
    {
        printf("Warning: Could not save transaction history!\n");
        return;
    }

    fprintf(fp, "Account: %d | Type: %s | Amount: %.2f\n",
            number, type, amount);

    fclose(fp);
}

// Deposit money
void deposit()
{
    struct Account a;
    int number, found = 0;
    float amount;

    FILE *fp = fopen("bank.dat", "rb+");

    if (fp == NULL)
    {
        printf("No bank records found!\n");
        return;
    }

    printf("\nEnter Account Number: ");
    if (scanf("%d", &number) != 1 || number <= 0)
    {
        printf("Invalid account number!\n");
        while (getchar() != '\n');
        fclose(fp);
        return;
    }

    printf("Enter Deposit Amount: ");
    if (scanf("%f", &amount) != 1 || amount <= 0)
    {
        printf("Invalid amount!\n");
        while (getchar() != '\n');
        fclose(fp);
        return;
    }

    while (fread(&a, sizeof(a), 1, fp) == 1)
    {
        if (a.accountNumber == number)
        {
            found = 1;

            if (a.balance > 1000000000.0f - amount)
            {
                printf("Balance limit exceeded!\n");
                break;
            }

            a.balance += amount;

            if (fseek(fp, -(long)sizeof(a), SEEK_CUR) != 0)
            {
                printf("File positioning error!\n");
                break;
            }

            if (fwrite(&a, sizeof(a), 1, fp) != 1)
            {
                printf("Error updating balance!\n");
                break;
            }

            printf("Deposit successful!\n");
            printf("New Balance: %.2f\n", a.balance);

            saveTransaction(number, "Deposit", amount);
            break;
        }
    }

    if (!found && !ferror(fp))
        printf("Account not found!\n");

    fclose(fp);
}

// Withdraw money
void withdraw()
{
    struct Account a;
    int number, found = 0;
    float amount;

    FILE *fp = fopen("bank.dat", "rb+");

    if (fp == NULL)
    {
        printf("No bank records found!\n");
        return;
    }

    printf("\nEnter Account Number: ");

    if (scanf("%d", &number) != 1 || number <= 0)
    {
        printf("Invalid account number!\n");
        while (getchar() != '\n');
        fclose(fp);
        return;
    }

    printf("Enter Withdrawal Amount: ");

    if (scanf("%f", &amount) != 1 || amount <= 0)
    {
        printf("Invalid amount!\n");
        while (getchar() != '\n');
        fclose(fp);
        return;
    }

    while (fread(&a, sizeof(a), 1, fp) == 1)
    {
        if (a.accountNumber == number)
        {
            found = 1;

            if (amount > a.balance)
            {
                printf("Insufficient balance!\n");
                break;
            }

            a.balance -= amount;

            if (fseek(fp, -(long)sizeof(a), SEEK_CUR) != 0)
            {
                printf("File positioning error!\n");
                break;
            }

            if (fwrite(&a, sizeof(a), 1, fp) != 1)
            {
                printf("Error updating balance!\n");
                break;
            }

            printf("Withdrawal successful!\n");
            printf("Remaining Balance: %.2f\n", a.balance);

            saveTransaction(number, "Withdrawal", amount);
            break;
        }
    }

    if (!found && !ferror(fp))
        printf("Account not found!\n");

    fclose(fp);
}

// Update account holder name
void updateAccount()
{
    struct Account a;
    int number, found = 0;

    FILE *fp = fopen("bank.dat", "rb+");

    if (fp == NULL)
    {
        printf("File not found!\n");
        return;
    }

    printf("\nEnter Account Number: ");

    if (scanf("%d", &number) != 1 || number <= 0)
    {
        printf("Invalid account number!\n");
        while (getchar() != '\n');
        fclose(fp);
        return;
    }

    while (fread(&a, sizeof(a), 1, fp) == 1)
    {
        if (a.accountNumber == number)
        {
            found = 1;

            getchar();

            printf("Enter New Name: ");

            if (fgets(a.name, sizeof(a.name), stdin) == NULL)
            {
                printf("Input error!\n");
                fclose(fp);
                return;
            }

            a.name[strcspn(a.name, "\n")] = '\0';

            if (strlen(a.name) == 0)
            {
                printf("Name cannot be empty!\n");
                fclose(fp);
                return;
            }

            if (fseek(fp, -(long)sizeof(a), SEEK_CUR) != 0)
            {
                printf("File positioning error!\n");
                break;
            }

            if (fwrite(&a, sizeof(a), 1, fp) != 1)
                printf("Update failed!\n");
            else
                printf("Account updated successfully!\n");

            break;
        }
    }

    if (!found && !ferror(fp))
        printf("Account not found!\n");

    fclose(fp);
}

// Display transaction history
void transactionHistory()
{
    FILE *fp = fopen("transactions.txt", "r");
    char line[200];

    if (fp == NULL)
    {
        printf("No transaction history found!\n");
        return;
    }

    printf("\n------ TRANSACTION HISTORY ------\n");

    while (fgets(line, sizeof(line), fp) != NULL)
    {
        printf("%s", line);
    }

    if (ferror(fp))
        printf("Error reading transaction history!\n");

    fclose(fp);
}

// Main function
int main()
{
    int choice;

    while (1)
    {
        printf("\n\n===== BANKING MANAGEMENT SYSTEM =====");
        printf("\n1. Create Account");
        printf("\n2. View All Accounts");
        printf("\n3. Search Account");
        printf("\n4. Deposit Money");
        printf("\n5. Withdraw Money");
        printf("\n6. Update Account");
        printf("\n7. Transaction History");
        printf("\n8. Exit");

        printf("\n\nEnter Your Choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input!\n");
            while (getchar() != '\n');
            continue;
        }

        switch (choice)
        {
            case 1:
                createAccount();
                break;

            case 2:
                viewAccounts();
                break;

            case 3:
                searchAccount();
                break;

            case 4:
                deposit();
                break;

            case 5:
                withdraw();
                break;

            case 6:
                updateAccount();
                break;

            case 7:
                transactionHistory();
                break;

            case 8:
                printf("Thank you for using our bank!\n");
                return 0;

            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}
