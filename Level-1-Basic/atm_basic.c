#include <stdio.h>

#define MAX_ATTEMPTS 3

void checkBalance(void);
void withdraw(void);
void deposit(void);
int login(void);
void clearInputBuffer(void);

float balance = 1000.0f;
const int pin = 1234;

int main(void) {
    int choice;
    int attempt = MAX_ATTEMPTS;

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
        printf("\n     ----- Bank Menu -----\n");
        printf("         1. Check Balance\n");
        printf("         2. Deposit Money\n");
        printf("         3. Withdraw Money\n");
        printf("         4. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input! Enter a number from 1 to 4.\n");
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
                printf("Exiting program. Thank you!\n");
                return 0;

            default:
                printf("Invalid choice. Please select 1 to 4.\n");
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

// Check balance
void checkBalance(void) {
    printf("Your current balance is: %.2f\n", balance);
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
        printf("Deposit successful!\n");
        printf("New balance: %.2f\n", balance);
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
        printf("Withdrawal successful!\n");
        printf("New balance: %.2f\n", balance);
    }
}

// Clear invalid characters from the input buffer
void clearInputBuffer(void) {
    int ch;

    while ((ch = getchar()) != '\n' && ch != EOF) {
        ;
    }
}
