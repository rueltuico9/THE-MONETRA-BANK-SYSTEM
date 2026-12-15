#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <errno.h>
#include <math.h>
#include <windows.h>
#include "header.h"

#define MAX 50

char currentUsername[MAX];

float balance = 0;

typedef enum {

    REGISTER = 1,
    LOGIN,
    EXIT

}accountsystem;

typedef enum {

    CHECK_BALANCE = 1,
    DEPOSIT_MONEY,
    WITHDRAWAL,
    LOAN,
    TRANSACTION_HISTORY,
    END

}bank;

typedef struct
{
    int customerID;
    int applicationNumber;

    char loanType[30];
    char purpose[60];
    char status[20];

    double principal;
    double annualRate;
    int months;

    double interest;
    double totalRepayment;

} Loan;

int registerAccount();
int logInAccount();
int accountExists1(char username[]);
int accountExists2(char username[], char pin[]);
int checkPin(char username[]);

void check_Balance();
void deposit_Money();
float withdraw_Money(float withdraw);
int loadBalance(char username[]);
int saveBalance(char username[], float amount);
void saveTransaction(char type[], float amount, float currentBalance);
void transactionHistory();

int loan();
void applyLoan();
void viewLoanApplication();
void checkLoanStatus();
void viewLoanBalance();
void makeLoanPayment();
void loanPaymentHistory();
int findLoan(int customerID, Loan *loan);
int getNextApplicationNumber();
double getTotalPaid(int customerID, int applicationNumber);


int main ()
{
    int choice;


    do {

        printf("================================\n");
        printf("         ACCOUNT SYSTEM         \n");
        printf("================================\n");

        printf("1. Register\n");
        printf("2. Log in\n");
        printf("3. Exit\n");

        printf("================================\n");

       choice = getInt("\nEnter your choice: ");

        switch(choice)
        {
            case REGISTER:

                registerAccount();
                break;

            case LOGIN:

                logInAccount();
                break;

            case EXIT:

                printSlow("\nProgram closed!\n");
                break;

            default:

                printf("\nInvalid choice! Try again.\n");
        }

    } while(choice != 3);

    return 0;
}

int accountExists1(char username[])
{
    FILE *file;

    char savedUsername[MAX];
    char savedPassword[MAX];
    char savedPin[10];

    file = fopen("C:\\Users\\frehn\\Desktop\\account.txt", "r");

    if(file == NULL)
    {
        return 0;
    }

    while(fscanf(file, "%49s %49s %9s",
                 savedUsername,
                 savedPassword,
                 savedPin) == 3)
    {
        if(strcmp(username, savedUsername) == 0)
        {
            fclose(file);
            return 1;
        }
    }

    fclose(file);

    return 0;
}
int accountExists2(char username[], char pin[])
{
    FILE *file;

    char savedUsername[MAX];
    char savedPassword[MAX];
    char savedPin[10];

    file = fopen("C:\\Users\\frehn\\Desktop\\account.txt", "r");

    if(file == NULL)
    {
        return 0;
    }

    while(fscanf(file, "%49s %49s %9s",
                 savedUsername,
                 savedPassword,
                 savedPin) == 3)
    {
        if(strcmp(username, savedUsername) == 0 &&
           strcmp(pin, savedPin) == 0)
        {
            fclose(file);
            return 1;
        }
    }

    fclose(file);

    return 0;
}

int registerAccount()
{
    FILE *file;

    char username[MAX];
    char password[MAX];
    char pin[10];
    int customerID;

    int valid;
    int ch;

    printf("\n================================\n");
    printf("         REGISTER FORM          \n");
    printf("================================\n");

    getText("\nEnter username: ", username, sizeof(username));

    if(accountExists1(username))
    {
        printf("\nUsername already exists!\n");
        return 0;
    }

    getText("Enter password: ", password, sizeof(password));

    do
    {
        valid = 1;

        printf("Create a 4-digit PIN: ");

        if(fgets(pin, sizeof(pin), stdin) == NULL)
        {
            return 0;
        }

        if(strchr(pin, '\n') == NULL)
        {
            while((ch = getchar()) != '\n' && ch != EOF);

            Timer();

            printf("PIN must contain exactly 4 digits!\n");
            valid = 0;
            continue;
        }

        pin[strcspn(pin, "\n")] = '\0';

        if(strlen(pin) != 4)
        {
            Timer();
            printSlow("\nPIN must contain exactly 4 digits!\n\n");
            valid = 0;
            continue;
        }

        for(int i = 0; i < 4; i++)
        {
            if(!isdigit((unsigned char)pin[i]))
            {
                Timer();
                printSlow("\nPIN must contain numbers only!\n\n");
                valid = 0;
                break;
            }
        }

    } while(valid == 0);


    file = fopen("C:\\Users\\frehn\\Desktop\\account.txt", "a");

    if(file == NULL)
    {
        printSlow("Unable to open account file!\n\n");
        return 0;
    }

    srand(time(NULL));

    customerID = 100000 + rand() % 90000;

    fprintf(file, "%s %s %s\n", username, password, pin);

    fclose(file);

        if(!saveBalance(username, 0))
    {
        printSlow("Warning: Unable to create balance record!\n");
    }

    Timer();
    printSlow("\n\nAccount Registered Successfully!\n");

    printf("Customer ID: %d\n", customerID);
    printSlow("\nSave this ID, the system will not give you another ID.\n\n");

    return 1;
}
int logInAccount()
{
    FILE *file;

    char username[MAX];
    char password[MAX];

    char savedUsername[MAX];
    char savedPassword[MAX];
    char savedPin[10];

    int found = 0;
    int choice;

    printf("\n================================\n");
    printf("          LOGIN ACCOUNT           \n");
    printf("================================\n");

    getText("\nEnter username: ", username, sizeof(username));
    getText("Enter password: ", password, sizeof(password));

    file = fopen("C:\\Users\\frehn\\Desktop\\account.txt", "r");

    if(file == NULL)
    {
        printf("\nNo account file found!\n");
        return 0;
    }

    while(fscanf(file, "%49s %49s %9s",
                 savedUsername,
                 savedPassword,
                 savedPin) == 3)
    {
        if(strcmp(username, savedUsername) == 0 &&
           strcmp(password, savedPassword) == 0)
        {
            found = 1;
            break;
        }
    }

    fclose(file);

    if(!found)
    {
        printf("\nInvalid username or password!\n");
        return 0;
    }

    strcpy(currentUsername, username);

    Timer();
    printSlow("\n\nLogin successful!\n");
    printf("Welcome %s!\n", currentUsername);

    if(!checkPin(currentUsername))
    {
        return 0;
    }


    if(!loadBalance(currentUsername))
    {
        printf("Unable to load account balance!\n");
        return 0;
    }

    printSlow("\n\nPIN verification successful!\n");


    char proceed;

    do
    {
        printf("\n================================\n");
        printf("       MONETRA BANK SYSTEM           \n");
        printf("================================\n");

        printf("1. Check Balance\n");
        printf("2. Deposit Money\n");
        printf("3. Withdraw Money\n");
        printf("4. Loan\n");
        printf("5. Transaction History\n");
        printf("6. End of the Transaction\n");

        printf("================================\n");

        choice = getInt("\nEnter your choice: ");

        switch(choice)
        {
            case CHECK_BALANCE:

                check_Balance();
                break;

            case DEPOSIT_MONEY:

                deposit_Money();
                break;

            case WITHDRAWAL:

                withdraw_Money(0);
                break;

            case LOAN:

                loan();
                break;

            case TRANSACTION_HISTORY:

                transactionHistory();
                break;

            case END:

                printSlow("\nThank you for using our MONETRA BANK SYSTEM!\n");
                printSlow("Have a great day!\n");
                exit(0);
                break;

            default:
                printSlow("Invalid choice. Try again.\n");
                break;
        }

    } while(choice != 6);

    return 1;
}

int checkPin(char username[])
{
    const int MAX_ATTEMPTS = 3;

    int attempts = 0;
    int valid;
    int ch;

    char pin[4];

    while(attempts < MAX_ATTEMPTS)
    {
        valid = 1;

        printf("\nEnter your 4-digit PIN: ");

        if(fgets(pin, sizeof(pin), stdin) == NULL)
        {
            return 0;
        }

        if(strchr(pin, '\n') == NULL)
        {
            while((ch = getchar()) != '\n' && ch != EOF);

            valid = 0;
        }
        else
        {
            pin[strcspn(pin, "\n")] = '\0';
        }

        if(strlen(pin) != 4)
        {
            valid = 0;
        }

        if(valid)
        {
            for(int i = 0; i < 4; i++)
            {
                if(!isdigit((unsigned char)pin[i]))
                {
                    valid = 0;
                    break;
                }
            }
        }

        if(valid && accountExists2(username, pin))
        {
            Timer();
            return 1;
        }

        attempts++;

        Timer();
        printf("\nIncorrect PIN. Try again!\n");
        printf("Remaining attempts: %d\n",
               MAX_ATTEMPTS - attempts);
    }

    printf("\nMaximum PIN attempts reached!\n");

    return 0;
}

int loadBalance(char username[])
{
    FILE *file;

    char savedUsername[MAX];
    float savedBalance;

    file = fopen("C:\\Users\\frehn\\Desktop\\userbalance.txt", "r");

    if(file == NULL)
    {
        balance = 0;
        return saveBalance(username, balance);
    }

    while(fscanf(file, "%49s %f",
                 savedUsername,
                 &savedBalance) == 2)
    {
        if(strcmp(username, savedUsername) == 0)
        {
            balance = savedBalance;

            fclose(file);

            return 1;
        }
    }

    fclose(file);

    balance = 0;

    return saveBalance(username, balance);
}

int saveBalance(char username[], float amount)
{
    FILE *file;
    FILE *temp;

    char savedUsername[MAX];
    float savedBalance;

    int found = 0;

    file = fopen("C:\\Users\\frehn\\Desktop\\userbalance.txt", "r");

    temp = fopen("C:\\Users\\frehn\\Desktop\\balancetemp.txt", "w");

    if(temp == NULL)
    {
        if(file != NULL)
            fclose(file);

        return 0;
    }

    if(file != NULL)
    {
        while(fscanf(file, "%49s %f",
                     savedUsername,
                     &savedBalance) == 2)
        {
            if(strcmp(username, savedUsername) == 0)
            {
                fprintf(temp, "%s %.2f\n",
                        username, amount);

                found = 1;
            }
            else
            {
                fprintf(temp, "%s %.2f\n",
                        savedUsername, savedBalance);
            }
        }

        fclose(file);
    }

    if(!found)
    {
        fprintf(temp, "%s %.2f\n",
                username, amount);
    }

    fclose(temp);


    if(remove("C:\\Users\\frehn\\Desktop\\userbalance.txt") != 0
       && errno != ENOENT)
    {
        remove("C:\\Users\\frehn\\Desktop\\balancetemp.txt");
        return 0;
    }

    if(rename("C:\\Users\\frehn\\Desktop\\balancetemp.txt",
              "C:\\Users\\frehn\\Desktop\\userbalance.txt") != 0)
    {
        return 0;
    }

    return 1;
}
void check_Balance()
{
    Timer();

    printf("\nCurrent Balance: PHP %.2f\n\n", balance);

    saveTransaction("BALANCE", 0, balance);
}
void deposit_Money()
{
    float amount;

    amount = getDouble("\nEnter deposit amount: PHP ");

    if(amount <= 0 || amount > 100000000)
    {
        Timer();
        printSlow("\nInvalid deposit amount!\n");
        return;
    }

    balance += amount;

    if(!saveBalance(currentUsername, balance))
    {
        Timer();
        balance -= amount;
        printSlow("\n\nUnable to save balance. Deposit cancelled!\n");
        return;
    }

    Timer();

    printSlow("\n\nDeposit Successful!\n");
    printf("Deposited Amount: PHP %.2f\n", amount);
    printf("New Balance: PHP %.2f\n\n", balance);

    saveTransaction("DEPOSIT", amount, balance);

}

float withdraw_Money(float withdraw)
{
    float amount;

    if(balance <= 0)
    {
        Timer();
        printSlow("\n\nInsufficient Balance!\n");
        printf("Current Balance: PHP %.2f\n", balance);

        return balance;
    }

    amount = getDouble("\nEnter withdrawal amount: PHP ");

    if(amount <= 0 || amount > 100000000)
    {
        Timer();
        printSlow("\n\nInvalid withdrawal amount!\n");
        return balance;
    }

    if(amount > balance)
    {
        Timer();
        printSlow("\n\nWithdrawal Unsuccessful!\n");
        printf("Insufficient Balance!\n");
        printf("Current Balance: PHP %.2f\n", balance);

        return balance;
    }

    balance -= amount;

    if(!saveBalance(currentUsername, balance))
    {
        balance += amount;

        Timer();
        printSlow("\n\nUnable to save balance. Withdrawal cancelled!\n");

        return balance;
    }

    Timer();

    printSlow("\nWithdrawal Successful!\n");
    printf("Withdrawn Amount: PHP %.2f\n", amount);
    printf("Remaining Balance: PHP %.2f\n", balance);

    saveTransaction("WITHDRAWAL", amount, balance);

    return balance;
}

void saveTransaction(char type[], float amount, float currentBalance)
{
    FILE *file;

    time_t now;
    struct tm *local;

    char date[20];
    char timeText[20];

    now = time(NULL);
    local = localtime(&now);

    if(local == NULL)
    {
        printf("Unable to get transaction date!\n");
        return;
    }

    strftime(date, sizeof(date), "%Y-%m-%d", local);
    strftime(timeText, sizeof(timeText), "%H:%M:%S", local);

    file = fopen("C:\\Users\\frehn\\Desktop\\transaction.txt", "a");

    if(file == NULL)
    {
        printf("Unable to save transaction history!\n");
        return;
    }

    fprintf(file, "%s %s %.2f %.2f %s %s\n",
            currentUsername,
            type,
            amount,
            currentBalance,
            date,
            timeText);

    fclose(file);
}

void transactionHistory()
{
    FILE *file;

    char savedUsername[MAX];
    char type[30];
    char date[20];
    char timeText[20];

    float amount;
    float savedBalance;

    int count = 0;

    file = fopen("C:\\Users\\frehn\\Desktop\\transaction.txt", "r");

    if(file == NULL)
    {
        printf("\nNo transaction history found!\n");
        return;
    }

    printf("\n========================================\n");
    printf("        TRANSACTION HISTORY               \n");
    printf("========================================\n");

    printf("Account: %s\n", currentUsername);

    printf("----------------------------------------\n");

    while(fscanf(file, "%99s %29s %f %f %19s %19s",
                 savedUsername,
                 type,
                 &amount,
                 &savedBalance,
                 date,
                 timeText) == 6)
    {
        if(strcmp(currentUsername, savedUsername) == 0)
        {
            count++;

            printf("\nTransaction #%d\n", count);

            if(strcmp(type, "BALANCE") == 0)
            {
                printf("Type: Balance Inquiry\n");
            }
            else if(strcmp(type, "DEPOSIT") == 0)
            {
                printf("Type: Deposit\n");
                printf("Amount: +PHP %.2f\n", amount);
            }
            else if(strcmp(type, "WITHDRAWAL") == 0)
            {
                printf("Type: Withdrawal\n");
                printf("Amount: -PHP %.2f\n", amount);
            }

            printf("Balance: PHP %.2f\n", savedBalance);
            printf("Date: %s\n", date);
            printf("Time: %s\n", timeText);

            printf("----------------------------------------\n");
        }
    }

    if(count == 0)
    {
        printf("\nNo transactions recorded for this account.\n\n");
    }

    printf("\nTotal Transactions: %d\n", count);

    fclose(file);

    printf("========================================\n");
}

int loan()
{
    int choice;

    do
    {
        printf("\n================================\n");
        printf("   MONETRA BANK LOAN SERVICES         \n");
        printf("================================\n");

        printf("1. Apply for a Loan\n");
        printf("2. View Loan Application\n");
        printf("3. Check Loan Status\n");
        printf("4. View Loan Balance\n");
        printf("5. Make Loan Payment\n");
        printf("6. Loan Payment History\n");
        printf("7. Exit\n");

        printf("================================\n");

        choice = getInt("Enter your choice: ");

        switch(choice)
        {
            case 1:
                applyLoan();
                break;

            case 2:
                viewLoanApplication();
                break;

            case 3:
                checkLoanStatus();
                break;

            case 4:
                viewLoanBalance();
                break;

            case 5:
                makeLoanPayment();
                break;

            case 6:
                loanPaymentHistory();
                break;

            case 7:
                printf("\nClosing Loan Services...\n");
                break;

            default:
                printf("\nInvalid choice! Try again.\n");
        }

    } while(choice != 7);

    return 0;
}

int findLoan(int customerID, Loan *loan)
{
    FILE *fp = fopen("C:\\Users\\frehn\\Desktop\\loan.txt", "r");

    if(fp == NULL)
    {
        return 0;
    }

    Loan temp;

    while(fscanf(fp,
        "%d %d %29s %59s %lf %lf %d %lf %lf %19s",
        &temp.customerID,
        &temp.applicationNumber,
        temp.loanType,
        temp.purpose,
        &temp.principal,
        &temp.annualRate,
        &temp.months,
        &temp.interest,
        &temp.totalRepayment,
        temp.status) == 10)
    {
        if(temp.customerID == customerID) {

            *loan = temp;

            fclose(fp);

            return 1;
        }
    }

    fclose(fp);

    return 0;
}

int getNextApplicationNumber()
{
    FILE *fp = fopen("C:\\Users\\frehn\\Desktop\\loan.txt", "r");

    if(fp == NULL)
    {
        return 1;
    }

    Loan temp;

    int highest = 0;

    while(fscanf(fp,
        "%d %d %29s %59s %lf %lf %d %lf %lf %19s",
        &temp.customerID,
        &temp.applicationNumber,
        temp.loanType,
        temp.purpose,
        &temp.principal,
        &temp.annualRate,
        &temp.months,
        &temp.interest,
        &temp.totalRepayment,
        temp.status) == 10)
    {
        if(temp.applicationNumber > highest)
        {
            highest = temp.applicationNumber;
        }
    }

    fclose(fp);

    return highest + 1;
}

double getTotalPaid(int customerID, int applicationNumber)
{
    FILE *fp = fopen("C:\\Users\\frehn\\Desktop\\payment.txt", "r");

    if(fp == NULL)
    {
        return 0;
    }

    int savedCustomerID;
    int savedApplicationNumber;

    double amount;
    double total = 0;

    while(fscanf(fp, "%d %d %lf",
                 &savedCustomerID,
                 &savedApplicationNumber,
                 &amount) == 3)
    {
        if(savedCustomerID == customerID &&
           savedApplicationNumber == applicationNumber)
        {
            total += amount;
        }
    }

    fclose(fp);

    return total;
}

void applyLoan()
{
    Loan *loanData = malloc(sizeof(Loan));
    int type;

    if(loanData == NULL)
    {
        printf("\nMemory allocation failed!\n");
        return;
    }

    printf("\n=================================\n");
    printf("        APPLY FOR A LOAN         \n");
    printf("=================================\n");

    loanData->customerID = getInt("Enter Customer ID: ");

    if(loanData->customerID <= 0)
    {
        Timer();
        printf("\nInvalid Customer ID!\n");
        free(loanData);
        return;
    }

    if(findLoan(loanData->customerID, loanData))
    {
        Timer();
        printf("\nThis Customer ID already has a loan application!\n");

        printf("Application ID: LN-2026-%03d\n",
               loanData->applicationNumber);

        free(loanData);
        return;
    }

    Timer();

    printf("\nLoan Types:\n");
    printf("1. Personal Loan\n");
    printf("2. Business Loan\n");
    printf("3. Educational Loan\n");
    printf("4. Housing Loan\n");
    printf("5. Emergency Loan\n");

   type = getInt("\nEnter Loan Type: ");

    switch(type)
    {
        case 1:
            strcpy(loanData->loanType, "Personal_Loan");
            break;

        case 2:
            strcpy(loanData->loanType, "Business_Loan");
            break;

        case 3:
            strcpy(loanData->loanType, "Educational_Loan");
            break;

        case 4:
            strcpy(loanData->loanType, "Housing_Loan");
            break;

        case 5:
            strcpy(loanData->loanType, "Emergency_Loan");
            break;

        default:
            printf("\nInvalid loan type!\n");
            free(loanData);
            return;
    }

    getText("\nEnter Loan Purpose: ", loanData->purpose,sizeof(loanData->purpose));

    loanData->principal = getDouble("Enter Loan Amount: PHP ");

    if(loanData->principal <= 0)
    {
        printf("\nInvalid loan amount!\n");
        free(loanData);
        return;
    }

    loanData->months = getInt("Enter Loan Duration (months): ");

    if(loanData->months <= 0)
    {
        printf("\nInvalid loan duration!\n");
        free(loanData);
        return;
    }

    loanData->annualRate = 6;


    loanData->applicationNumber = getNextApplicationNumber();

    loanData->interest = loanData->principal * (loanData->annualRate / 100.0) * (loanData->months / 12.0);

    loanData->totalRepayment = loanData->principal + loanData->interest;


    strcpy(loanData->status, "APPROVED");

    FILE *fp = fopen("C:\\Users\\frehn\\Desktop\\loan.txt", "a");

    if(fp == NULL)
    {
        printf("\nUnable to save loan application!\n");
        free(loanData);
        return;
    }

    fprintf(fp,
        "%d %d %s %s %.2lf %.2lf %d %.2lf %.2lf %s\n",
        loanData->customerID,
        loanData->applicationNumber,
        loanData->loanType,
        loanData->purpose,
        loanData->principal,
        loanData->annualRate,
        loanData->months,
        loanData->interest,
        loanData->totalRepayment,
        loanData->status);

    fclose(fp);


    printf("\n=================================\n");
    printf("     LOAN APPLICATION SUMMARY    \n");
    printf("=================================\n");

    printf("Customer ID: %d\n", loanData->customerID);

    printf("Application ID: LN-2026-%03d\n",
           loanData->applicationNumber);

    printf("Loan Type: %s\n", loanData->loanType);

    printf("Loan Amount: PHP %.2lf\n",
           loanData->principal);

    printf("Loan Purpose: %s\n", loanData->purpose);

    printf("Loan Duration: %d Months\n",
           loanData->months);

    printf("Annual Interest: %.2lf%%\n",
           loanData->annualRate);

    printf("Total Interest: PHP %.2lf\n",
           loanData->interest);

    printf("Total Repayment: PHP %.2lf\n",
           loanData->totalRepayment);

    printf("Application Status: %s\n",
           loanData->status);

    printf("\nApplication submitted successfully!\n");
    printf("=================================\n");

    free(loanData);
    loanData = NULL;
}

void viewLoanApplication()
{
    Loan loanData;

    printf("\n=================================\n");
    printf("      VIEW LOAN APPLICATION        \n");
    printf("=================================\n");

    int customerID = getInt("Enter Customer ID: ");

    Timer();

    if(!findLoan(customerID, &loanData))
    {
        Timer();
        printSlow("\n\nCustomer ID not found!\n");
        return;
    }

    printf("\nApplication ID: LN-2026-%03d\n",
           loanData.applicationNumber);

    printf("Customer ID: %d\n", loanData.customerID);

    printf("Loan Type: %s\n", loanData.loanType);

    printf("Loan Amount: PHP %.2lf\n",
           loanData.principal);

    printf("Loan Purpose: %s\n", loanData.purpose);

    printf("Loan Duration: %d Months\n",
           loanData.months);

    printf("Annual Interest: %.2lf%%\n",
           loanData.annualRate);

    printf("Total Interest: PHP %.2lf\n",
           loanData.interest);

    printf("Total Repayment: PHP %.2lf\n",
           loanData.totalRepayment);

    printf("Application Status: %s\n",
           loanData.status);

    printf("=================================\n");
}

void checkLoanStatus()
{
    Loan loanData;

    printf("\n=================================\n");
    printf("        CHECK LOAN STATUS          \n");
    printf("=================================\n");

    int customerID = getInt("Enter Customer ID: ");

    Timer();

    if(!findLoan(customerID, &loanData))
    {
        Timer();
        printf("\n\nCustomer ID not found!\n");
        return;
    }

    printf("\nApplication ID: LN-2026-%03d\n",
           loanData.applicationNumber);

    printf("Customer ID: %d\n", loanData.customerID);

    printf("Loan Status: %s\n", loanData.status);

    if(strcmp(loanData.status, "APPROVED") == 0)
    {
        printSlow("\nYour loan application is approved.\n");
    }

    printf("=================================\n");
}

void viewLoanBalance()
{
    Loan loanData;

    printf("\n=================================\n");
    printf("       VIEW LOAN BALANCE           \n");
    printf("=================================\n");

    int customerID = getInt("Enter Customer ID: ");

    Timer();

    if(!findLoan(customerID, &loanData))
    {
        Timer();
        printf("\n\nCustomer ID not found!\n");
        return;
    }

    double totalPaid = getTotalPaid(loanData.customerID, loanData.applicationNumber);

    double loanBalance = loanData.totalRepayment - totalPaid;

    if(loanBalance < 0.005)
    {
        loanBalance = 0;
    }

    printf("\nApplication ID: LN-2026-%03d\n",
           loanData.applicationNumber);

    printf("Loan Amount: PHP %.2lf\n",
           loanData.principal);

    printf("Total Interest: PHP %.2lf\n",
           loanData.interest);

    printf("Total Repayment: PHP %.2lf\n",
           loanData.totalRepayment);

    printf("Total Amount Paid: PHP %.2lf\n", totalPaid);

    printf("Remaining Balance: PHP %.2lf\n", loanBalance);

    if(loanBalance <= 0)
    {
        printf("Loan Status: FULLY PAID\n");
    }
    else
    {
        printf("Loan Status: ACTIVE\n");
    }

    printf("=================================\n");
}

void makeLoanPayment()
{
    Loan loanData;

    printf("\n=================================\n");
    printf("       MAKE LOAN PAYMENT          \n");
    printf("=================================\n");

    int customerID = getInt("Enter Customer ID: ");

    Timer();

    if(!findLoan(customerID, &loanData))
    {
        Timer();
        printf("\nCustomer ID not found!\n");
        return;
    }

    printSlow("\nCustomer found!\n\n");

    if(strcmp(loanData.status, "APPROVED") != 0)
    {
        Timer();
        printSlow("\n\nYour loan is not approved!\n");
        return;
    }

    double totalPaid = getTotalPaid(loanData.customerID, loanData.applicationNumber);

    double loanBalance = loanData.totalRepayment - totalPaid;

    if(loanBalance < 0.005)
    {
        loanBalance = 0;
    }

    if(loanBalance <= 0)
    {
        Timer();
        printf("\n\nYour loan is already fully paid!\n");
        return;
    }

    printf("\nApplication ID: LN-2026-%03d\n",
           loanData.applicationNumber);

    printf("Remaining Balance: PHP %.2lf\n", loanBalance);


    double payment = getDouble("\nEnter Payment Amount: PHP ");


    if(payment <= 0 || payment > loanBalance + 0.005)
    {
        printSlow("\n\nInvalid payment amount!\n");
        return;
    }

    if(payment > loanBalance)
    {
        payment = loanBalance;
    }

    FILE *fp = fopen("C:\\Users\\Administrator\\Desktop\\payment.txt", "a");

    if(fp == NULL)
    {
        printf("\n\nUnable to save payment!\n");
        return;
    }

    fprintf(fp, "%d %d %.2lf\n",
            loanData.customerID,
            loanData.applicationNumber,
            payment);

    fclose(fp);

    double newBalance = loanBalance - payment;

    if(newBalance < 0.005)
    {
        newBalance = 0;
    }

    printf("\n=================================\n");
    printf("       PAYMENT RECEIPT             \n");
    printf("=================================\n");

    printf("Customer ID: %d\n", loanData.customerID);

    printf("Application ID: LN-2026-%03d\n",
           loanData.applicationNumber);

    printf("Amount Paid: PHP %.2lf\n", payment);

    printf("Previous Balance: PHP %.2lf\n", loanBalance);

    printf("New Balance: PHP %.2lf\n", newBalance);

    printf("Payment Status: SUCCESSFUL\n");

    if(newBalance == 0)
    {
        Timer();
        printSlow("\nCongratulations! Your loan is fully paid!\n");
    }

    printf("=================================\n");
}

void loanPaymentHistory()
{
    Loan loanData;

    printf("\n=================================\n");
    printf("       LOAN PAYMENT HISTORY        \n");
    printf("=================================\n");

    int customerID = getInt("Enter Customer ID: ");

    Timer();

    if(!findLoan(customerID, &loanData))
    {
        Timer();
        printf("\nCustomer ID not found!\n");
        return;
    }

    printSlow("\nCustomer found!\n\n");

    FILE *fp = fopen("C:\\Users\\frehn\\Desktop\\payment.txt" , "r");

    if(fp == NULL)
    {
        printf("No payment history found!\n");
        return;
    }

    int savedCustomerID;
    int savedApplicationNumber;

    double amount;
    double total = 0;

    int count = 0;

    printf("\nApplication ID: LN-2026-%03d\n",
           loanData.applicationNumber);

    printf("\n---------------------------------\n");
    printf("      PAYMENT NUMBER AMOUNT        \n");
    printf("---------------------------------\n");

    while(fscanf(fp, "%d %d %lf",
                 &savedCustomerID,
                 &savedApplicationNumber,
                 &amount) == 3)
    {
        if(savedCustomerID == customerID &&
           savedApplicationNumber == loanData.applicationNumber)
        {
            count++;

            printf("PAY-%04d PHP %.2lf\n",
                   count, amount);

            total += amount;
        }
    }

    fclose(fp);

    double loanBalance = loanData.totalRepayment - total;

    if(loanBalance < 0.005)
    {
        loanBalance = 0;
    }

    if(count == 0)
    {
        printf("No payment records found.\n");
    }

    printf("---------------------------------\n");

    printf("Total Transactions: %d\n", count);

    printf("Total Amount Paid: PHP %.2lf\n", total);

    printf("Remaining Balance: PHP %.2lf\n", loanBalance);

    printf("=================================\n");
}

