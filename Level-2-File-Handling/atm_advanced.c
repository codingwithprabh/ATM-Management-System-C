#include <stdio.h>
#include <string.h>

#define MAX_ATTEMPTS 3
#define MAX_TRANSACTIONS 100

// Structure for transaction history
struct Transaction {
    char type[20];
    float amount;
    float balanceAfter;
};

// Function declarations
void checkBalance(void);
void withdraw(void);
void deposit(void);
int login(void);
void clearInputBuffer(void);
void changePin(void);
void viewHistory(void);

void saveTransaction(const char type[], float amount);
void saveAccount(void);
void loadAccount(void);
void loadHistory(void);
void addToHistory(const char type[], float amount,
                  float balanceAfter);

// Global variables
float balance = 1000.0f;
int pin = 1234;

struct Transaction transaction_history[MAX_TRANSACTIONS];
int transaction_count = 0;

FILE *fp;


// Main function
int main(void) {
    int choice;
    int attempt = MAX_ATTEMPTS;

    // Load saved account and transaction data
    loadAccount();
    loadHistory();

    printf("\n---- C ATM Bank Ltd. ----\n");

    // Check login attempts
    while (attempt > 0) {
        if (login()) {
            printf("\n----------------- WELCOME -----------------\n");
            break;
        }

        attempt--;
        printf("Wrong PIN! Attempts remaining: %d\n", attempt);
    }

    if (attempt == 0) {
        printf("PIN locked. Contact the bank.\n");
        return 0;
    }

    // Display the ATM menu
    while (1) {
        printf("\n   ------ Bank Menu ------\n");
        printf("         1. Check Balance\n");
        printf("         2. Deposit Money\n");
        printf("         3. Withdraw Money\n");
        printf("         4. Change PIN\n");
        printf("         5. Transaction History\n");
        printf("         6. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input! Enter a number from 1 to 6.\n");
            clearInputBuffer();
            continue;
        }

        switch (choice) {
            case 1:
                checkBalance();
                break;

            case 2:
                deposit();
                break;

            case 3:
                withdraw();
                break;

            case 4:
                changePin();
                break;

            case 5:
                viewHistory();
                break;

            case 6:
                saveAccount();
                printf("Exiting program. Thank you!\n");
                return 0;

            default:
                printf("Invalid choice. Please select 1 to 6.\n");
        }
    }

    return 0;
}


// Login function
int login(void) {
    int enteredpin;

    printf("\nEnter your PIN: ");

    if (scanf("%d", &enteredpin) != 1) {
        printf("Invalid PIN input! Enter numbers only.\n");
        clearInputBuffer();
        return 0;
    }

    return enteredpin == pin;
}


// Save account balance and PIN
void saveAccount(void) {
    fp = fopen("account.txt", "w");

    if (fp == NULL) {
        printf("Error saving account data!\n");
        return;
    }

    fprintf(fp, "%.2f\n%d\n", balance, pin);

    fclose(fp);
}


// Load account balance and PIN
void loadAccount(void) {
    float savedBalance;
    int savedPin;

    fp = fopen("account.txt", "r");

    if (fp == NULL) {
        // First run: create account file with default values
        saveAccount();
        return;
    }

    if (fscanf(fp, "%f%d", &savedBalance, &savedPin) == 2
        && savedBalance >= 0
        && savedPin >= 1000
        && savedPin <= 9999) {

        balance = savedBalance;
        pin = savedPin;
    } else {
        printf("Invalid account file. Using default values.\n");
    }

    fclose(fp);
}


// Change PIN
void changePin(void) {
    int npin;
    int currentPin;

    printf("\nEnter your current PIN: ");

    if (scanf("%d", &currentPin) != 1) {
        printf("Invalid input! Enter numbers only.\n");
        clearInputBuffer();
        return;
    }

    if (currentPin != pin) {
        printf("Incorrect current PIN. PIN not changed.\n");
        return;
    }

    printf("Enter your new 4-digit PIN: ");

    if (scanf("%d", &npin) != 1) {
        printf("Invalid input! Enter numbers only.\n");
        clearInputBuffer();
        return;
    }

    if (npin < 1000 || npin > 9999) {
        printf("PIN must contain exactly 4 digits.\n");
        return;
    }

    if (npin == pin) {
        printf("New PIN must be different from the current PIN.\n");
        return;
    }

    pin = npin;
    saveAccount();

    printf("PIN changed successfully!\n");
}


// Check balance
void checkBalance(void) {
    printf("\nYour current balance is: Rs. %.2f\n", balance);
}


// Add a transaction to the in-memory array
void addToHistory(const char type[], float amount,
                  float balanceAfter) {
    int index;

    // Keep the latest 100 transactions in memory
    if (transaction_count == MAX_TRANSACTIONS) {
        for (int i = 1; i < MAX_TRANSACTIONS; i++) {
            transaction_history[i - 1] =
                transaction_history[i];
        }

        index = MAX_TRANSACTIONS - 1;
    } else {
        index = transaction_count;
        transaction_count++;
    }

    strcpy(transaction_history[index].type, type);
    transaction_history[index].amount = amount;
    transaction_history[index].balanceAfter = balanceAfter;
}


// Save transaction to file and array
void saveTransaction(const char type[], float amount) {
    fp = fopen("transactions.txt", "a");

    if (fp == NULL) {
        printf("Error saving transaction to file!\n");
    } else {
        fprintf(fp, "%s %.2f %.2f\n",
                type, amount, balance);

        fclose(fp);
    }

    // Also store it in the array
    addToHistory(type, amount, balance);
}


// Load transaction history from file
void loadHistory(void) {
    char type[20];
    float amount;
    float balanceAfter;

    fp = fopen("transactions.txt", "r");

    if (fp == NULL) {
        // No history file exists yet
        return;
    }

    while (fscanf(fp, "%19s %f %f",
                  type, &amount, &balanceAfter) == 3) {

        addToHistory(type, amount, balanceAfter);
    }

    fclose(fp);
}


// Deposit money
void deposit(void) {
    float amount;

    printf("Enter amount to deposit: ");

    if (scanf("%f", &amount) != 1) {
        printf("Invalid input! Enter a numeric amount.\n");
        clearInputBuffer();
        return;
    }

    if (amount > 0) {
        balance += amount;

        saveAccount();
        saveTransaction("Deposit", amount);

        printf("Deposit successful!\n");
        printf("New balance: Rs. %.2f\n", balance);
    } else {
        printf("Invalid amount! Deposit must be greater than zero.\n");
    }
}


// Withdraw money
void withdraw(void) {
    float amount;

    printf("Enter amount to withdraw: ");

    if (scanf("%f", &amount) != 1) {
        printf("Invalid input! Enter a numeric amount.\n");
        clearInputBuffer();
        return;
    }

    if (amount <= 0) {
        printf("Invalid amount! Withdrawal must be greater than zero.\n");
    } else if (amount > balance) {
        printf("Insufficient balance!\n");
    } else {
        balance -= amount;

        saveAccount();
        saveTransaction("Withdrawal", amount);

        printf("Withdrawal successful!\n");
        printf("New balance: Rs. %.2f\n", balance);
    }
}


// View latest five transactions
void viewHistory(void) {
    if (transaction_count == 0) {
        printf("\nNo transactions yet.\n");
        return;
    }

    printf("\n------ Transaction History (Recent on top)------\n");

    int start = transaction_count - 5;

    if (start < 0) {
        start = 0;
    }

    for (int i = transaction_count - 1; i >= start; i--) {
        printf("\nTransaction: %s\n",
               transaction_history[i].type);

        printf("Amount: Rs. %.2f\n",
               transaction_history[i].amount);

        printf("Balance after transaction: Rs. %.2f\n",
               transaction_history[i].balanceAfter);
    }
}


// Clear invalid characters from the input buffer
void clearInputBuffer(void) {
    int ch;

    while ((ch = getchar()) != '\n' && ch != EOF) {
        ;
    }
}
