#include "SquareMatrix.h"

SquareMatrix::SquareMatrix() : Matrix() {} // конструктор по умолчанию, вызываем родительский конструктор

SquareMatrix::SquareMatrix(int size) : Matrix(size, size) {} // конструктор с случайными числами

// считаемопределитель для матрицы 2х2и 3х3
int SquareMatrix::determinant() const {
    if (rows == 1) {
        return data[0][0];
    }
    if (rows == 2) {
        return data[0][0] * data[1][1] - data[0][1] * data[1][0];
    }
    if (rows == 3) { //формула звездочкой
        return data[0][0] * data[1][1] * data[2][2]
             + data[0][1] * data[1][2] * data[2][0]
             + data[0][2] * data[1][0] * data[2][1]
             - data[0][2] * data[1][1] * data[2][0]
             - data[0][1] * data[1][0] * data[2][2]
             - data[0][0] * data[1][2] * data[2][1];
    }
    return 0;
}
//проверка на симметричность
bool SquareMatrix::isSymmetric() const {
    for (int i = 0; i < rows; i++) {
        for (int j = i + 1; j < cols; j++) { // пропускаем главную диагональ и сравниваем элементы выше и ниже ее
            if (data[i][j] != data[j][i]) return false; // если не равны то false
        }
    }
    return true;
}
//возведение в степень
SquareMatrix SquareMatrix::pow(int exponent) const {
    if (exponent == 0) { // единичная матрица
        SquareMatrix result(rows);
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                result.data[i][j] = (i == j) ? 1 : 0; // 1 на главную диагональ и 0 остальные
            }
        }
        return result;
    }
    
    SquareMatrix result = *this; // если степень 1 то возвращаем исходную(копируем исходную в новый объект)
    for (int step = 2; step <= exponent; step++) { // со 2 степени
        SquareMatrix temp(rows); // временная матрица(конструктором)
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < rows; j++) {
                temp.data[i][j] = 0; // обнуляем элемент
                for (int k = 0; k < rows; k++) { // чтобы перебрать элементы i из result и j исходной матрицы
                    temp.data[i][j] += result.data[i][k] * data[k][j]; // заполняем временную
                }
            }
        }
        result = temp;
    }
    return result;
}