#include <stdio.h>
#include <stdlib.h>

// Function prototypes
int login(int enteredPin, int correctPin);
void checkBalance(double balance);
double deposit(double balance);
double withdraw(double balance);

int main() {
    int correctPin = 1234;   // Example PIN
    double balance = 1000.00; // Starting balance
    int pin, choice;
    int attempts = 0, maxAttempts = 3;

    printf("Welcome to the ATM!\n");

    // Allow up to 3 attempts
    while (attempts < maxAttempts) {
        printf("Enter your PIN: ");
        scanf("%d", &pin);

        if (login(pin, correctPin)) {
            printf("Login successful!\n");

            // ATM Menu loop
            while (1) {
                printf("\n--- ATM Menu ---\n");
                printf("1. Check Balance\n");
                printf("2. Deposit Money\n");
                printf("3. Withdraw Money\n");
                printf("4. Exit\n");
                printf("Choose an option (1-4): ");
                scanf("%d", &choice);

                switch (choice) {
                    case 1:
                        checkBalance(balance);
                        break;
                    case 2:
                        balance = deposit(balance);
                        break;
                    case 3:
                        balance = withdraw(balance);
                        break;
                    case 4:
                        printf("Thank you for using the ATM. Goodbye!\n");
                        exit(0);
                    default:
                        printf("Invalid choice. Please try again.\n");
                }
            }
        } else {
            attempts++;
            printf("Incorrect PIN. Attempts left: %d\n", maxAttempts - attempts);
        }
    }

    printf("Too many incorrect attempts. Access denied.\n");
    return 0;
}

// Function definitions
int login(int enteredPin, int correctPin) {
    return enteredPin == correctPin;
}

void checkBalance(double balance) {
    printf("Your current balance is: $%.2f\n", balance);
}

double deposit(double balance) {
    double amount;
    printf("Enter amount to deposit: ");
    scanf("%lf", &amount);

    if (amount > 0) {
        balance += amount;
        printf("$%.2f deposited successfully.\n", amount);
    } else {
        printf("Invalid deposit amount.\n");
    }
    return balance;
}

double withdraw(double balance) {
    double amount;
    printf("Enter amount to withdraw: ");
    scanf("%lf", &amount);

    if (amount > 0) {
        if (amount <= balance) {
            balance -= amount;
            printf("$%.2f withdrawn successfully.\n", amount);
        } else {
            printf("Insufficient balance.\n");
        }
    } else {
        printf("Invalid withdrawal amount.\n");
    }
    return balance;
}
