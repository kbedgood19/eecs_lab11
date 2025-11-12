#include "Matrix.h"
#include <iostream>
#include <fstream>
#include <limits>
using namespace std;

int getValidInt(const string &prompt) {
    int value;
    while (true) {
        cout << prompt;
        cin >> value;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Try again.\n";
        } else {
            return value;
        }
    }
}

int main() {
    string filename;
    cout << "Enter the input filename: ";
    cin >> filename;

    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Error opening file.\n";
        return 1;
    }

    int N;
    file >> N;

    Matrix A(N), B(N);
    A.loadFromFile(file);
    B.loadFromFile(file);

    int choice;
    do {
        cout << "\n===== Matrix Menu =====\n";
        cout << "1. Display Matrices\n";
        cout << "2. Add (A + B)\n";
        cout << "3. Multiply (A * B)\n";
        cout << "4. Diagonal Sums (Matrix A)\n";
        cout << "5. Swap Rows in A\n";
        cout << "6. Swap Columns in A\n";
        cout << "7. Update Element in A\n";
        cout << "0. Exit\n";

        choice = getValidInt("Enter choice: ");

        switch (choice) {
            case 1:
                cout << "Matrix A:\n"; A.print();
                cout << "Matrix B:\n"; B.print();
                break;

            case 2: {
                Matrix result = A + B;
                cout << "Result (A + B):\n";
                result.print();
                break;
            }

            case 3: {
                Matrix result = A * B;
                cout << "Result (A * B):\n";
                result.print();
                break;
            }

            case 4:
                cout << "Main diagonal sum:      " << A.sumMainDiagonal() << endl;
                cout << "Secondary diagonal sum: " << A.sumSecondaryDiagonal() << endl;
                break;

            case 5: {
                Matrix result;
                while (true) {
                    int r1 = getValidInt("Row 1 index: ");
                    int r2 = getValidInt("Row 2 index: ");
                    result = A.swapRows(r1, r2);
                    if ((r1 >= 0 && r1 < A.getSize()) && (r2 >= 0 && r2 < A.getSize()))
                        break; // valid indices, exit loop
                    cout << "Invalid row indices, please try again.\n";
                }
                cout << "\nMatrix A with swapped rows:\n";
                result.print();
                break;
            }

            case 6: {
                Matrix result;
                while (true) {
                    int c1 = getValidInt("Column 1 index: ");
                    int c2 = getValidInt("Column 2 index: ");
                    result = A.swapCols(c1, c2);
                    if ((c1 >= 0 && c1 < A.getSize()) && (c2 >= 0 && c2 < A.getSize()))
                        break; // valid indices, exit loop
                    cout << "Invalid column indices, please try again.\n";
                }
                cout << "\nMatrix A with swapped columns:\n";
                result.print();
                break;
            }

            case 7: {
                int row = getValidInt("Enter row index: ");
                int col = getValidInt("Enter column index: ");
                int val = getValidInt("Enter new value: ");
                A.update(row, col, val);
                break;
            }

            case 0:
                cout << "Exiting program.\n";
                break;

            default:
                cout << "Invalid choice.\n";
        }

    } while (choice != 0);

    return 0;
}