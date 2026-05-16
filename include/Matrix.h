#ifndef MATRIX_H //защита от повторного включения
#define MATRIX_H

#include <iostream>

class Matrix {
protected: // для 2 задания protected
    int** data;     // указатель на динамический массив
    int rows;       
    int cols;       

public:
    // пустой конструктор
    Matrix();  
    // конструктор с параметерами                               
    Matrix(int rows, int cols);     
    //копирование для pow
    Matrix(const Matrix& other);           
    // Деструктор для удаления динамически выделенной памяти(только 1)
    ~Matrix();
    
    // перезагрузка операторов для ариф операций 
    Matrix operator+(const Matrix& other) const;
    Matrix operator-(const Matrix& other) const;
    Matrix operator*(int number) const;          // на число
    Matrix operator*(const Matrix& other) const; // матриц

    // Оператор присваивания
    Matrix& operator=(const Matrix& other);
    
    // Операторы сравнения
    bool operator==(const Matrix& other) const;
    
    // Метод для получения максимального элемента (не изменяет функцию)
    int getMax() const;
    
    // дружественные(дает доступ к приватным полям) операторы ввода/вывода
    friend std::ostream& operator<<(std::ostream& os, const Matrix& matrix); 
    friend std::istream& operator>>(std::istream& is, Matrix& matrix);

};

#endif