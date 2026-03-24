// Bài 1: chuyển for / do‑while về while tương đương.

#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

int factorial(int n) {
    int i = 2, ret = 1;          // giống for (i=2; i<=n; i++)
    while (i <= n) {
        ret *= i;
        i++;
    }
    return ret;
}

double rand_double() {
    double ret = (double)rand();
    return ret / (RAND_MAX + 1.0);
}

int sample_geometric_rv(double p) {
    double q;
    int n = 0;
    q = 1.0;              // đảm bảo vào vòng ít nhất 1 lần (giống do‑while)
    while (q >= p) {
        q = rand_double();
        n++;
    }
    return n;
}

int main() {
    // Không có input. In factorial(0..5) và 10 mẫu sample_geometric_rv(0.5)
    // để minh họa hai phép chuyển for -> while và do‑while -> while.
    srand((unsigned)time(nullptr));

    cout << "=== Factorial (while) ===\n";
    for (int k = 0; k <= 5; k++)
        cout << "factorial(" << k << ") = " << factorial(k) << "\n";

    cout << "\n=== sample_geometric_rv(p=0.5) - 10 mẫu ===\n";
    for (int i = 0; i < 10; i++)
        cout << sample_geometric_rv(0.5) << " ";
    cout << "\n";
    return 0;
}
