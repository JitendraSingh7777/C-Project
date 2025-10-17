#include <iostream>
using namespace std;

int main() {
    double num1, num2;
    char operation;
    char choice = 'y';

    cout << "=== Simple Calculator ===\n\n";

    while (choice == 'y' || choice == 'Y') {
        // Input two numbers
        cout << "Enter first number: ";
        cin >> num1;

        cout << "Enter second number: ";
        cin >> num2;

        // Choose operation
        cout << "\nChoose operation (+, -, *, /): ";
        cin >> operation;

        double result;

        switch (operation) {
            case '+':
                result = num1 + num2;
                cout << "\nResult: " << num1 << " + " << num2 << " = " << result << endl;
                break;

            case '-':
                result = num1 - num2;
                cout << "\nResult: " << num1 << " - " << num2 << " = " << result << endl;
                break;

            case '*':
                result = num1 * num2;
                cout << "\nResult: " << num1 << " * " << num2 << " = " << result << endl;
                break;

            case '/':
                if (num2 == 0) {
                    cout << "\nError: Division by zero is not allowed!" << endl;
                } else {
                    result = num1 / num2;
                    cout << "\nResult: " << num1 << " / " << num2 << " = " << result << endl;
                }
                break;

            default:
                cout << "\nInvalid operation! Please choose +, -, *, or /." << endl;
                break;
        }

        
        cout << "\nDo you want to perform another calculation? (y/n): ";
        cin >> choice;
        cout << endl;
    }

    cout << "Thank you for using the calculator!" << endl;
    return 0;
}
