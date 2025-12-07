#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 100
#define MAX_TRANSACTIONS 100


struct bankAccount {
    char bankName[MAX_LEN];
    int bankCode;
    char accountHolderName[MAX_LEN];
    char accountNumber[MAX_LEN];
    char accountPassword[MAX_LEN];
    char AadhaarNumber[MAX_LEN];
    char email[MAX_LEN];
    char phoneNumber[MAX_LEN];
    double balance;
    char transactionHistory[MAX_TRANSACTIONS][MAX_LEN];
    int transactionCount;
};

// Function 
void saveToFile(struct bankAccount* acc);
void loadFromFile(struct bankAccount* acc);
void mainMenu(struct bankAccount* acc);
void createAccount(struct bankAccount* acc);
void loginBankAccount(struct bankAccount* acc);
void depositMoney(struct bankAccount* acc);
void withdrawMoney(struct bankAccount* acc);
void checkBalance(struct bankAccount* acc);
void accountDetails(struct bankAccount* acc);

// Save account to file
void saveToFile(struct bankAccount* acc) {
    FILE* file = fopen(acc->accountNumber, "w");
    if (file) {
        fprintf(file, "%s\n%s\n%s\n%s\n%s\n%s\n%lf\n", 
            acc->accountHolderName, acc->accountNumber,
            acc->accountPassword, acc->AadhaarNumber,
            acc->email, acc->phoneNumber, acc->balance);

        
        for (int i = 0; i < acc->transactionCount; i++) {
            fprintf(file, "%s\n", acc->transactionHistory[i]);
        }
        fclose(file);
    } else {
        printf("Error opening file!\n");
    }
}

// Load account from file
void loadFromFile(struct bankAccount* acc) {
    FILE* file = fopen(acc->accountNumber, "r");
    if (file) {
        fgets(acc->accountHolderName, MAX_LEN, file); strtok(acc->accountHolderName, "\n");
        fgets(acc->accountNumber, MAX_LEN, file); strtok(acc->accountNumber, "\n");
        fgets(acc->accountPassword, MAX_LEN, file); strtok(acc->accountPassword, "\n");
        fgets(acc->AadhaarNumber, MAX_LEN, file); strtok(acc->AadhaarNumber, "\n");
        fgets(acc->email, MAX_LEN, file); strtok(acc->email, "\n");
        fgets(acc->phoneNumber, MAX_LEN, file); strtok(acc->phoneNumber, "\n");
        fscanf(file, "%lf\n", &acc->balance);

        acc->transactionCount = 0;  
        while (fgets(acc->transactionHistory[acc->transactionCount], MAX_LEN, file)) {
            strtok(acc->transactionHistory[acc->transactionCount], "\n");
            acc->transactionCount++;
        }
        fclose(file);
    } else {
        printf("Error opening file!\n");
    }
}

// Main Menu
void mainMenu(struct bankAccount* acc) {
    int choice;
    do {
        printf("\n-----------------------------\n");
        printf(" 1. Deposit Money\n");
        printf(" 2. Withdraw Money\n");
        printf(" 3. Check Balance\n");
        printf(" 4. Account Details\n");
        printf(" 5. Logout\n");
        printf("-----------------------------\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar();

        switch (choice) {
            case 1: depositMoney(acc); break;
            case 2: withdrawMoney(acc); break;
            case 3: checkBalance(acc); break;
            case 4: accountDetails(acc); break;
            case 5: printf("Logging out...\n"); break;
            default: printf("Invalid choice!\n");
        }
    } while (choice != 5);
}

// Create Account
void createAccount(struct bankAccount* acc) {
    strcpy(acc->bankName, "SBI");
    acc->transactionCount = 0;   
    acc->balance = 500.0;        

    printf("\n--- Create Account ---\n");
    printf("Enter Your Full Name   : ");
    fgets(acc->accountHolderName, MAX_LEN, stdin); strtok(acc->accountHolderName, "\n");
    printf("Enter Email Id         : ");
    fgets(acc->email, MAX_LEN, stdin); strtok(acc->email, "\n");
    printf("Enter Phone Number     : ");
    fgets(acc->phoneNumber, MAX_LEN, stdin); strtok(acc->phoneNumber, "\n");
    printf("Enter Aadhaar Number   : ");
    fgets(acc->AadhaarNumber, MAX_LEN, stdin); strtok(acc->AadhaarNumber, "\n");
    printf("Enter Account Password : ");
    fgets(acc->accountPassword, MAX_LEN, stdin); strtok(acc->accountPassword, "\n");

    FILE* file = fopen("SBI.txt", "r");
    if (!file) {
        file = fopen("SBI.txt", "w");
        fprintf(file, "%d", 1001);
        fclose(file);
        file = fopen("SBI.txt", "r");
    }
    fscanf(file, "%d", &acc->bankCode);
    fclose(file);

    file = fopen("SBI.txt", "w");
    fprintf(file, "%d", acc->bankCode + 1);
    fclose(file);

    sprintf(acc->accountNumber, "%s%d", acc->bankName, acc->bankCode + 1);

    printf("\nAccount Created Successfully!\n");
    printf("Account Number   : %s\n", acc->accountNumber);
    printf("Account Password : %s\n", acc->accountPassword);
    printf("Minimum Balance  : 500.0\n");

    saveToFile(acc);
}

// Login
void loginBankAccount(struct bankAccount* acc) {
    char enteredAccountNumber[MAX_LEN];
    char enteredPassword[MAX_LEN];

    printf("\n--- Login Account ---\n");
    printf("Enter Account Number   : ");
    fgets(enteredAccountNumber, MAX_LEN, stdin); strtok(enteredAccountNumber, "\n");

    strcpy(acc->accountNumber, enteredAccountNumber);

    FILE* file = fopen(enteredAccountNumber, "r");
    if (file) {
        fclose(file);
        loadFromFile(acc);
        printf("Enter Account Password : ");
        fgets(enteredPassword, MAX_LEN, stdin); strtok(enteredPassword, "\n");

        if (strcmp(acc->accountPassword, enteredPassword) == 0) {
            printf("Login Successful!\n");
            mainMenu(acc);
        } else {
            printf("Invalid Password!\n");
        }
    } else {
        printf("Account not found!\n");
    }
}

// Deposit
void depositMoney(struct bankAccount* acc) {
    double amount;
    printf("Enter Amount to Deposit : ");
    scanf("%lf", &amount);
    getchar();

    if (amount > 0) {
        acc->balance += amount;
        sprintf(acc->transactionHistory[acc->transactionCount++], "Deposit :- %.2f", amount);
        printf("Deposit Successful!\n");
        saveToFile(acc);
    } else {
        printf("Invalid Amount!\n");
    }
}

// Withdraw
void withdrawMoney(struct bankAccount* acc) {
    double amount;
    printf("Enter Amount to Withdraw : ");
    scanf("%lf", &amount);
    getchar();

    if (amount > 0 && amount <= acc->balance) {
        acc->balance -= amount;
        sprintf(acc->transactionHistory[acc->transactionCount++], "Withdraw :- %.2f", amount);
        printf("Withdraw Successful!\nNew Balance: %.2f\n", acc->balance);
        saveToFile(acc);
    } else {
        printf("Invalid Amount!\n");
    }
}

// Check Balance
void checkBalance(struct bankAccount* acc) {
    printf("Current Balance : %.2f\n", acc->balance);
}

// Account Details
void accountDetails(struct bankAccount* acc) {
    printf("\n|----------- %s -----------|\n", acc->bankName);
    printf("Account Holder Name : %s\n", acc->accountHolderName);
    printf("Account Number      : %s\n", acc->accountNumber);
    printf("Aadhaar Number      : %s\n", acc->AadhaarNumber);
    printf("Email Id            : %s\n", acc->email);
    printf("Phone Number        : %s\n", acc->phoneNumber);
    printf("Current Balance     : %.2f\n", acc->balance);
}

// Main Function
int main() {
    struct bankAccount account;
    int choice;

    do {
        printf("\n Welcome to SBI\n");
        printf("---------------------------\n");
        printf("1. Create Account\n");
        printf("2. Login\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar();

        switch (choice) {
            case 1: createAccount(&account); break;
            case 2: loginBankAccount(&account); break;
            case 3: printf("Exiting...\n"); break;
            default: printf("Invalid choice!\n");
        }
    } while (choice != 3);

    return 0;
}
