#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <numeric>
#include <iomanip>
#include <cmath>

using namespace std;

// ---------- Student Management ----------
class Student {
private:
    string name;
    int id;
    vector<double> grades;

public:
    Student(string n, int i, vector<double> g)
        : name(move(n)), id(i), grades(move(g)) {}

    string getName() const { return name; }
    int getId() const { return id; }

    double average() const {
        if (grades.empty()) return 0.0;
        return accumulate(grades.begin(), grades.end(), 0.0) / grades.size();
    }

    char letterGrade() const {
        double avg = average();
        if (avg >= 90) return 'A';
        if (avg >= 80) return 'B';
        if (avg >= 70) return 'C';
        if (avg >= 60) return 'D';
        return 'F';
    }
};

void printStudents(vector<Student>& students) {
    sort(students.begin(), students.end(),
         [](const Student& a, const Student& b) {
             return a.average() > b.average();
         });

    cout << left << setw(6) << "Rank" << setw(10) << "ID"
         << setw(15) << "Name" << setw(10) << "Average"
         << "Grade" << endl;
    cout << string(46, '-') << endl;

    int rank = 1;
    for (const auto& s : students) {
        cout << left << setw(6) << rank++ << setw(10) << s.getId()
             << setw(15) << s.getName() << setw(10) << fixed
             << setprecision(2) << s.average() << s.letterGrade() << endl;
    }
}

// ---------- Prime Numbers (Sieve of Eratosthenes) ----------
vector<int> sieve(int limit) {
    vector<bool> isPrime(limit + 1, true);
    isPrime[0] = isPrime[1] = false;
    for (int i = 2; i * i <= limit; i++) {
        if (isPrime[i]) {
            for (int j = i * i; j <= limit; j += i) isPrime[j] = false;
        }
    }
    vector<int> primes;
    for (int i = 2; i <= limit; i++)
        if (isPrime[i]) primes.push_back(i);
    return primes;
}

// ---------- Fibonacci ----------
vector<long long> fibonacci(int n) {
    vector<long long> fib = {0, 1};
    for (int i = 2; i < n; i++) fib.push_back(fib[i - 1] + fib[i - 2]);
    fib.resize(n);
    return fib;
}

// ---------- Matrix Multiplication ----------
using Matrix = vector<vector<int>>;

Matrix multiply(const Matrix& a, const Matrix& b) {
    size_t n = a.size(), m = b[0].size(), k = b.size();
    Matrix result(n, vector<int>(m, 0));
    for (size_t i = 0; i < n; i++)
        for (size_t j = 0; j < m; j++)
            for (size_t x = 0; x < k; x++)
                result[i][j] += a[i][x] * b[x][j];
    return result;
}

void printMatrix(const Matrix& mat) {
    for (const auto& row : mat) {
        for (int val : row) cout << right << setw(5) << val;
        cout << endl;
    }
}

// ---------- Main ----------
int main() {
    cout << "===== C++ Demo Running Inside Docker =====\n" << endl;

    cout << "[1] Student Grades Ranking" << endl;
    vector<Student> students = {
        Student("Ahmed", 1001, {85, 90, 78}),
        Student("Mahmoud", 1002, {95, 92, 98}),
        Student("Sara", 1003, {70, 65, 80}),
        Student("Omar", 1004, {88, 84, 91}),
        Student("Nour", 1005, {55, 62, 48})
    };
    printStudents(students);

    cout << "\n[2] Prime Numbers up to 50" << endl;
    for (int p : sieve(50)) cout << p << " ";
    cout << endl;

    cout << "\n[3] First 15 Fibonacci Numbers" << endl;
    for (long long f : fibonacci(15)) cout << f << " ";
    cout << endl;

    cout << "\n[4] Matrix Multiplication (2x3 * 3x2)" << endl;
    Matrix a = {{1, 2, 3}, {4, 5, 6}};
    Matrix b = {{7, 8}, {9, 10}, {11, 12}};
    printMatrix(multiply(a, b));

    cout << "\n===== Program Finished Successfully =====" << endl;
    return 0;
}
