#ifndef MATRIX_H
#define MATRIX_H

#include <iostream>
#include <vector>
#include <fstream>
using namespace std;

class Matrix {
private:
    int size;
    vector<vector<int>> data;

public:
    Matrix(int s = 0);
    void loadFromFile(ifstream &file);
    void print() const;
    int getSize() const { return size; }

    Matrix operator+(const Matrix &other) const;
    Matrix operator*(const Matrix &other) const;

    int sumMainDiagonal() const;
    int sumSecondaryDiagonal() const;

    void update(int row = 0, int col = 0, int value = 100);
    
  
    Matrix swapRows(int row1 = 0, int row2 = 1) const;
    Matrix swapCols(int col1 = 0, int col2 = 1) const;
};

#endif