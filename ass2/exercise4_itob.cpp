// Bài 4: itob(n, s, b) đổi số nguyên sang chuỗi trong cơ số b (2..16).

#include <iostream>
#include <climits>
#include <cstring>

using namespace std;

void reverse(char s[], int lo, int hi) {
    while (lo < hi) {
        char t = s[lo];
        s[lo] = s[hi];
        s[hi] = t;
        lo++;
        hi--;
    }
}

// itob(n, s, b): ghi biểu diễn của n trong cơ số b vào s.
// Dùng unsigned để xử lý trị tuyệt đối và tránh tràn với INT_MIN.
void itob(int n, char s[], int b) {
    if (b < 2 || b > 16) {
        s[0] = '\0';
        return;
    }
    const char digits[] = "0123456789abcdef";
    int i = 0;
    int sign = n;

    if (n < 0) {
        unsigned u = (n == INT_MIN) ? (unsigned)INT_MIN : (unsigned)(-n);
        s[i++] = '-';
        do {
            s[i++] = digits[u % b];
            u /= b;
        } while (u > 0);
    } else {
        unsigned u = (unsigned)n;
        do {
            s[i++] = digits[u % b];
            u /= b;
        } while (u > 0);
    }
    int start = (sign < 0) ? 1 : 0;
    reverse(s, start, i - 1);
    s[i] = '\0';
}

int main() {
    // Không có input. In itob cho 255 (base 16, 2), -255 (base 16), INT_MIN (base 16).
    char s[64];
    int n = 255;
    itob(n, s, 16);
    cout << n << " (base 16) = \"" << s << "\"\n";
    itob(n, s, 2);
    cout << n << " (base 2)  = \"" << s << "\"\n";
    itob(-255, s, 16);
    cout << "-255 (base 16) = \"" << s << "\"\n";
    itob(INT_MIN, s, 16);
    cout << "INT_MIN (base 16) = \"" << s << "\"\n";
    return 0;
}
