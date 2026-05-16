#include <iostream>
#include "Matrix.h"
#include "SquareMatrix.h"

int main() {
    
    std::cout << "задание 1" << std::endl;
    // конструктор по умолчанию
    std::cout << "конструктор по умолчанию (m1):" << std::endl;
    Matrix m1;
    std::cout << m1 << std::endl;
    // конструктор с параметрами
    std::cout << "конструктор с параметрами (m2 3x3):" << std::endl;
    Matrix m2(3, 3);
    std::cout << m2 << std::endl;
    std::cout << "создадим две матрицы m и n 2x2 для операций" << std::endl;
    Matrix m(2, 2);
    Matrix n(2, 2);
    std::cout << "матрица m:" << std::endl;
    std::cout << m << std::endl;
    std::cout << "матрица n:" << std::endl;
    std::cout << n << std::endl;

    // +
    std::cout << "m + n:" << std::endl;
    Matrix plus = m + n;
    std::cout << plus << std::endl;
    
    // -
    std::cout << "m - n:" << std::endl;
    Matrix minus = m - n;
    std::cout << minus << std::endl;
    
    // * на число
    std::cout << "m * 3:" << std::endl;
    Matrix mulNum = m * 3;
    std::cout << mulNum << std::endl;
    
    // * умножение матриц
    std::cout << "умножение матриц (2x3) * (3x2):" << std::endl;
    Matrix A(2, 3);
    Matrix B(3, 2);
    std::cout << "A (2x3):" << std::endl;
    std::cout << A;
    std::cout << "B (3x2):" << std::endl;
    std::cout << B;
    Matrix C = A * B;
    std::cout << "A * B (2x2):" << std::endl;
    std::cout << C << std::endl;
    
    // =
    std::cout << "присваивание: m3 = m2" << std::endl;
    Matrix m3;
    m3 = m2;
    std::cout << m3 << std::endl;
    
    // ==
    std::cout << "сравнение:" << std::endl;
    std::cout << "m == n? " << (m == n) << std::endl;
    std::cout << "m == m? " << (m == m) << std::endl << std::endl;

    // >>
    std::cout << "ввод матрицы (2x2):" << std::endl;
    Matrix input(2, 2);
    std::cout << "введите 4 числа: ";
    std::cin >> input;
    std::cout << "вы ввели:" << std::endl;
    std::cout << input << std::endl;

    // getmax
    std::cout << "максимальный элемент в m2: " << m2.getMax() << std::endl;

    std::cout << "задание 2" << std::endl;

    // конструкторы
    std::cout << "конструктор по умолчанию (2x2 нули):" << std::endl;
    SquareMatrix sq1;
    std::cout << sq1;

    std::cout << "конструктор с размером (3x3 случайные):" << std::endl;
    SquareMatrix sq2(3);
    std::cout << sq2;

    // симметричность
    std::cout << "симметрична? " << (sq2.isSymmetric() ? "да" : "нет") << std::endl;

    // детерминант
    std::cout << "детерминант 3x3: " << sq2.determinant() << std::endl;

    // степень
    std::cout << "\nвозведение в степень 2(sq2):" << std::endl;
    std::cout << sq2.pow(2);

    return 0;
}