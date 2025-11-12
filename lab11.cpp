#include <iostream>
#include <iomanip>
#include <fstream>
using namespace std;

class Matrix {
private:
    int size;
    int** data;

    void allocateMemory() {
        data = new int*[size];
        for (int i = 0; i < size; ++i)
            data[i] = new int[size];
    }

    void deallocateMemory() {
        for (int i = 0; i < size; ++i)
            delete[] data[i];
        delete[] data;
    }

public:
    Matrix() : size(0), data(nullptr) {}
    Matrix(int n) : size(n) { allocateMemory(); }
    Matrix(const Matrix& other) : size(other.size) {
        allocateMemory();
        for (int i = 0; i < size; ++i)
            for (int j = 0; j < size; ++j)
                data[i][j] = other.data[i][j];
    }
    ~Matrix() { deallocateMemory(); }

    void readFromFile(ifstream& file) {
        for (int i = 0; i < size; ++i)
            for (int j = 0; j < size; ++j)
                file >> data[i][j];
    }

    void display() const {
        for (int i = 0; i < size; ++i) {
            for (int j = 0; j < size; ++j)
                cout << setw(4) << data[i][j];
            cout << endl;
        }
    }

    Matrix operator+(const Matrix& other) const {
        Matrix result(size);
        for (int i = 0; i < size; ++i)
            for (int j = 0; j < size; ++j)
                result.data[i][j] = data[i][j] + other.data[i][j];
        return result;
    }

    Matrix operator*(const Matrix& other) const {
        Matrix result(size);
        for (int i = 0; i < size; ++i)
            for (int j = 0; j < size; ++j) {
                result.data[i][j] = 0;
                for (int k = 0; k < size; ++k)
                    result.data[i][j] += data[i][k] * other.data[k][j];
            }
        return result;
    }

    int sumDiagonals() const {
        int sum = 0;
        for (int i = 0; i < size; ++i) {
            sum += data[i][i]; // Main diagonal
            sum += data[i][size - i - 1]; // Secondary diagonal
        }
        return sum;
    }

    Matrix swapRows(int r1 = 0, int r2 = 1) const {
        Matrix result(*this);
        if (r1 >= 0 && r2 >= 0 && r1 < size && r2 < size)
            for (int j = 0; j < size; ++j)
                swap(result.data[r1][j], result.data[r2][j]);
        return result;
    }

    Matrix swapCols(int c1 = 0, int c2 = 1) const {
        Matrix result(*this);
        if (c1 >= 0 && c2 >= 0 && c1 < size && c2 < size)
            for (int i = 0; i < size; ++i)
                swap(result.data[i][c1], result.data[i][c2]);
        return result;
    }

    Matrix updateValue(int row = 0, int col = 0, int value = 100) const {
        Matrix result(*this);
        if (row >= 0 && col >= 0 && row < size && col < size)
            result.data[row][col] = value;
        return result;
    }
};

int main() {
    string filename;
    cout << "Enter input filename: ";
    cin >> filename;

    ifstream file(filename);
    if (!file) {
        cerr << "Error opening file.\n";
        return 1;
    }

    int n;
    file >> n;

    Matrix A(n), B(n);
    A.readFromFile(file);
    B.readFromFile(file);

    cout << "\nMatrix A:\n"; A.display();
    cout << "\nMatrix B:\n"; B.display();

    cout << "\nA + B:\n"; (A + B).display();
    cout << "\nA * B:\n"; (A * B).display();

    cout << "\nSum of diagonals in A: " << A.sumDiagonals() << endl;

    cout << "\nSwapped rows (0 and 1) in A:\n"; A.swapRows().display();
    cout << "\nSwapped columns (0 and 1) in A:\n"; A.swapCols().display();

    cout << "\nUpdated A[0][0] to 100:\n"; A.updateValue().display();

    return 0;
}

