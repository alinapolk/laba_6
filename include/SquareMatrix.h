#ifndef SQUAREMATRIX_H
#define SQUAREMATRIX_H

#include "Matrix.h" // чтобы компилятор знал про Matrix

class SquareMatrix : public Matrix { // наследует все от Matrix кроме конструкторов
public:
    //конструкторы
    SquareMatrix();
    SquareMatrix(int size);
    // деструктор
    ~SquareMatrix() = default;
    //вычисляет определитель
    int determinant() const;
    //проверяет симметричность
    bool isSymmetric() const;
    //возводит в степень
    SquareMatrix pow(int exponent) const;
};

#endif