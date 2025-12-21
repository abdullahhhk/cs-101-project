#include <iostream>
#include <fstream>
#include <iomanip>
using namespace std;

const int MAX_USERS = 100;
int pins[MAX_USERS];
float balances[MAX_USERS];
int userCount = 0;

// Load PINs and balances from balances.txt
void loadBalances() {
    ifstream file("balances.txt");              //opening file in write mode
    userCount = 0;
    int pin;
    float balance;
    while (file >> pin >> balance && userCount < MAX_USERS) {             //writing pin and balance
        pins[userCount] = pin;
        balances[userCount] = balance;
        userCount++;                    //user+1
    }
    file.close();
}

// Save PINs and balances to balances.txt
void saveBalances() {
    ofstream file("balances.txt");
    for (int i = 0; i < userCount; i++) {                        //opening in read mode to save 
        file << pins[i] << " " << balances[i] << endl;
    }
    file.close();
}

// Create a new account
void createAccount() {
    int newPin;
    cout << "Create a 4-digit PIN: ";
    cin >> newPin;

    // Validate PIN
    while (newPin < 1000 || newPin > 9999) {
        cout << "PIN must be 4 digits. Try again: ";
        cin >> newPin;
    }

    float initialBalance;
    cout << "Enter initial deposit amount: ";
    cin >> initialBalance;
    if (initialBalance < 0) initialBalance = 0;

    pins[userCount] = newPin;
    balances[userCount] = initialBalance;
    userCount++;

    saveBalances(); // Save new account to file

    cout << "Account created successfully! Your balance is " << initialBalance << endl;
}

// Get index of a PIN in the array
int getPinIndex(int enteredPin) {
    for (int i = 0; i < userCount; i++) {
        if (pins[i] == enteredPin)             //checks if pin already exits.
            return i;
    }
    return -1; // Not found
}

// Withdraw money using pointer
void withdraw(float *balance) {
    float amount;
    cout << "Enter amount to withdraw: ";
    cin >> amount;

    if (amount < 0) {
        cout << "Cannot withdraw negative amount!" << endl;
    } else if (amount > *balance) {
        cout << "Insufficient balance!" << endl;
    } else {
        *balance -= amount;
        cout << "Withdraw successful. Remaining balance: " << *balance << endl;
    }
}

// Deposit money using pointer
void deposit(float *balance) {
    int amount;
    cout << "Enter amount to deposit: ";
    cin >> amount;

    if (amount < 0) {
        cout << "Cannot deposit negative amount!" << endl;
    } else {
        *balance += amount;
        cout << "Deposit successful. Total balance: " << *balance << endl;
    }
}

// Check balance using pointer
void checkBalance(float *balance) {
    cout << "Your current balance is: " << *balance << endl;
}

int main() {
    loadBalances();  // Load PINs and balances
    int choice;

    int width = 80;  // width of the console
    string message = "Welcome to the ATM Simulation!";

    cout << setw((width + message.length()) / 2) << message << endl;


    do {
        cout << "1. Enter PIN"<<endl;
        cout<<"2. Create Account"<<endl;
        cout<<"3. Exit"<<endl;
        cout<<"Choice: ";
        cin >> choice;

        if (choice == 1) {
            if (userCount == 0) {
                cout << "No accounts exist. Please create an account first." << endl;
            } else {
                int enteredPin;
                cout << "Enter your PIN: ";
                cin >> enteredPin;

                if (enteredPin < 1000 || enteredPin > 9999) {
                    cout << "PIN must be 4 digits." << endl;
                    continue;
                }

                int index = getPinIndex(enteredPin);
                if (index != -1) {
                    cout << "PIN accepted. Welcome!" << endl;

                    int option;
                    do {
                        cout << "1. Withdraw Money"<<endl;
                        cout<<"2. Deposit Money"<<endl;
                        cout<<"3. Check Balance"<<endl;
                        cout<<"4. Exit"<<endl;
                        cout<<"Select your option: "<<endl;
                        cin >> option;

                        switch (option) {
                            case 1:
                                withdraw(&balances[index]);
                                saveBalances();
                                break;
                            case 2:
                                deposit(&balances[index]);
                                saveBalances();
                                break;
                            case 3:
                                checkBalance(&balances[index]);
                                break;
                            case 4:
                                cout << "Exiting to main menu." << endl;
                                break;
                            default:
                                cout << "Invalid choice." << endl;
                        }
                    } while (option != 4);

                } else {
                    cout << "Invalid PIN." << endl;
                }
            }
        } 
        else if (choice == 2) {
            createAccount();
        } 
        else if (choice != 3) {
            cout << "Invalid choice." << endl;
        }

    } while (choice != 3);

    cout << "Thank you for using the ATM Simulation. Goodbye!" << endl;
    return 0;
}
