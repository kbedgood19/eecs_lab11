#include "Matrix.h"
#include <iomanip>
#include <algorithm>
using namespace std;

Matrix::Matrix(int s) : size(s), data(s, vector<int>(s, 0)) {}

void Matrix::loadFromFile(ifstream &file) {
    for (int i = 0; i < size; i++)
        for (int j = 0; j < size; j++)
            file >> data[i][j];
}

void Matrix::print() const {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++)
            cout << setw(4) << data[i][j];
        cout << endl;
    }
    cout << endl;
}

Matrix Matrix::operator+(const Matrix &other) const {
    Matrix result(size);
    for (int i = 0; i < size; i++)
        for (int j = 0; j < size; j++)
            result.data[i][j] = data[i][j] + other.data[i][j];
    return result;
}

Matrix Matrix::operator*(const Matrix &other) const {
    Matrix result(size);
    for (int i = 0; i < size; i++)
        for (int j = 0; j < size; j++)
            for (int k = 0; k < size; k++)
                result.data[i][j] += data[i][k] * other.data[k][j];
    return result;
}

int Matrix::sumMainDiagonal() const {
    int sum = 0;
    for (int i = 0; i < size; i++)
        sum += data[i][i];
    return sum;
}

int Matrix::sumSecondaryDiagonal() const {
    int sum = 0;
    for (int i = 0; i < size; i++)
        sum += data[i][size - 1 - i];
    return sum;
}

void Matrix::update(int row, int col, int value) {
    if (row >= 0 && row < size && col >= 0 && col < size)
        data[row][col] = value;
    else
        cout << "Invalid indices." << endl;
    print();
}

Matrix Matrix::swapRows(int row1, int row2) const {
    if (row1 < 0 || row1 >= size || row2 < 0 || row2 >= size) {
        cout << "Invalid row indices. No swap performed.\n";
        return *this; 
    }
    Matrix result(*this);
    swap(result.data[row1], result.data[row2]);
    return result;
}


Matrix Matrix::swapCols(int col1, int col2) const {
    if (col1 < 0 || col1 >= size || col2 < 0 || col2 >= size) {
        cout << "Invalid column indices. No swap performed.\n";
        return *this; // return original matrix
    }
    Matrix result(*this);
    for (int i = 0; i < size; i++)
        swap(result.data[i][col1], result.data[i][col2]);
    return result;
}