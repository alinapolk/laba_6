#include "Matrix.h"
#include <cstdlib>   // для srand()
#include <ctime>     // для time()
#include <stdexcept> // для исключений

// конструктор нулевая матрица 2x2
Matrix::Matrix() : rows(2), cols(2) {
    // Выделяем память и устанавливаем 0
    data = new int*[rows];
    for (int i = 0; i < rows; i++) {
        data[i] = new int[cols];
        for (int j = 0; j < cols; j++) {
            data[i][j] = 0; 
        }
    }
}

// Конструктор с заданными параметрами-размерами матрицы
Matrix::Matrix(int r, int c) : rows(r), cols(c) { 
    static bool seeded = false; 
    if (!seeded) { // создаем 1 раз и проверяем что еще не использовали
        srand(static_cast<unsigned>(time(nullptr))); // чтобы при каждом вызове разные числа
        seeded = true;
    }
    // выделяем память и заполняем случайными числами 
    data = new int*[rows];
    for (int i = 0; i < rows; i++) {
        data[i] = new int[cols];
        for (int j = 0; j < cols; j++) {
            data[i][j] = rand() % 100;
        }
    }
}
//конструктор копирования
Matrix::Matrix(const Matrix& other) : rows(other.rows), cols(other.cols) {
    data = new int*[rows];                    //  новая память для указателей
    for (int i = 0; i < rows; i++) {
        data[i] = new int[cols];              //  новая память для каждой строки
        for (int j = 0; j < cols; j++) {
            data[i][j] = other.data[i][j];    // копируем данные
        }
    }
}
// Освобождаем динамически выделенную память
Matrix::~Matrix() {
    for (int i = 0; i < rows; i++) {
        delete[] data[i];
    }
    delete[] data;
}

// Сложение матриц (перезагрузка оператора +)
Matrix Matrix::operator+(const Matrix& other) const {
    // Проверка на размеры
    if (rows != other.rows || cols != other.cols) {
        throw std::invalid_argument("Ошибка: матрицы разных размеров нельзя сложить");
    }
    //сложение
    Matrix result(rows, cols); // переменная для результата новый объект
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            result.data[i][j] = data[i][j] + other.data[i][j];
        }
    }
    return result;
} 

// Вычитание матриц (const тк не изменяет текущий объект)
Matrix Matrix::operator-(const Matrix& other) const {
    //проверка на размеры
    if (rows != other.rows || cols != other.cols) {
        throw std::invalid_argument("Ошибка: матрицы разных размеров нельзя вычесть");
    }
    //вычитание
    Matrix result(rows, cols);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            result.data[i][j] = data[i][j] - other.data[i][j];
        }
    }
    return result;
}

// Умножение матрицы на число
Matrix Matrix::operator*(int number) const {
    Matrix result(rows, cols);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            result.data[i][j] = data[i][j] * number;
        }
    }
    return result;
}

// Умножение матриц
Matrix Matrix::operator*(const Matrix& other) const {
    // Проверка: количество столбцов первой = количеству строк второй
    if (cols != other.rows) {
        throw std::invalid_argument("Ошибка: нельзя умножить матрицы");
    }
    
    Matrix result(rows, other.cols);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < other.cols; j++) {
            result.data[i][j] = 0;
            for (int k = 0; k < cols; k++) {
                result.data[i][j] += data[i][k] * other.data[k][j];
            }
        }
    }
    return result;
}
//присваивание(чтобы копировал данные а не указатель на них)
Matrix& Matrix::operator=(const Matrix& other) { // возвращает ссылку на текущий объект
    // Проверка на самоприсваивание (иначе копирование самого себя а память уже удалена)
    if (this == &other) {
        return *this;
    }
    // Освобождаем старую память
    for (int i = 0; i < rows; i++) {
        delete[] data[i];
    }
    delete[] data;
    // новые размеры
    rows = other.rows;
    cols = other.cols;
    // выделяем новую память и копируем данные
    data = new int*[rows];
    for (int i = 0; i < rows; i++) {
        data[i] = new int[cols];
        for (int j = 0; j < cols; j++) {
            data[i][j] = other.data[i][j];
        }
    }
    return *this; // ссылка на текущий объект
}

// Проверка на равенство матриц
bool Matrix::operator==(const Matrix& other) const {
    // проверяем размеры
    if (rows != other.rows || cols != other.cols) {
        return false;
    }
    // проверяем элементы
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (data[i][j] != other.data[i][j]) {
                return false;
            }
        }
    }
    return true;
}
// Нахождение максимального элемента матрицы
int Matrix::getMax() const {
    int maxVal = data[0][0];
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (data[i][j] > maxVal) {
                maxVal = data[i][j];
            }
        }
    }
    return maxVal;
}

// Оператор вывода (глобальные функции, тк левый операнд не наш объект)
std::ostream& operator<<(std::ostream& stream, const Matrix& matrix) {
    for (int i = 0; i < matrix.rows; i++) {
        for (int j = 0; j < matrix.cols; j++) {
            stream << matrix.data[i][j] << " ";
        }
        stream << std::endl;  // переходим на новую строку
    }
    return stream;
}

// Оператор ввода
std::istream& operator>>(std::istream& stream, Matrix& matrix) {
    for (int i = 0; i < matrix.rows; i++) {
        for (int j = 0; j < matrix.cols; j++) {
            stream >> matrix.data[i][j];
        }
    }
    return stream;
}