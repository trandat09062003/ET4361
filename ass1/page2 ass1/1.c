#include <iostream>
#include <climits>
#include <cmath>

using namespace std;

int main() {
    cout << "--- Ranges from <climits> ---" << endl;
    cout << "Char: " << SCHAR_MIN << " to " << SCHAR_MAX << endl;
    cout << "Short: " << SHRT_MIN << " to " << SHRT_MAX << endl;
    cout << "Int: " << INT_MIN << " to " << INT_MAX << endl;
    cout << "Long: " << LONG_MIN << " to " << LONG_MAX << endl;
    cout << "Unsigned Int: 0 to " << UINT_MAX << endl;

    cout << "\n--- Direct Computation (Example: Signed Char) ---" << endl;
    int bits = sizeof(char) * 8;
    long long min_v = -pow(2, bits - 1);
    long long max_v = pow(2, bits - 1) - 1;
    cout << "Computed: " << min_v << " to " << max_v << endl;

    return 0;
}