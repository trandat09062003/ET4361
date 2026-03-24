// Bài 2: itoa xử lý đúng INT_MIN trong biểu diễn bù hai.

#include <iostream>
#include <climits>
#include <cstring>

using namespace std;

// Đảo ngược đoạn s[lo..hi].
void reverse(char s[], int lo, int hi) {
    while (lo < hi) {
        char t = s[lo];
        s[lo] = s[hi];
        s[hi] = t;
        lo++;
        hi--;
    }
}

// itoa(n, s): chuyển số nguyên n thành chuỗi trong s, không tràn với INT_MIN
// nhờ dùng biến unsigned để xử lý trị tuyệt đối.
void itoa(int n, char s[]) {
    int i = 0;
    int sign = n;

    if (n < 0) {
        /* Tránh overflow: không làm -n khi n == INT_MIN */
        unsigned u;
        if (n == INT_MIN) {
            u = (unsigned)INT_MIN;  // Giá trị 2^31 khi xem là unsigned
        } else {
            u = (unsigned)(-n);
        }
        s[i++] = '-';
        /* Viết các chữ số của |n| từ phải sang trái vào s */
        do {
            s[i++] = (char)('0' + (u % 10));
            u /= 10;
        } while (u > 0);
    } else {
        do {
            s[i++] = (char)('0' + (n % 10));
            n /= 10;
        } while (n > 0);
    }
    /* Đảo phần số (bỏ qua dấu '-' nếu có) */
    int start = (sign < 0) ? 1 : 0;
    reverse(s, start, i - 1);
    s[i] = '\0';
}

int main() {
    // Không có input. In kết quả itoa cho 0, 123, -456, INT_MIN, INT_MAX.
    char s[32];
    itoa(0, s);
    cout << "0 -> \"" << s << "\"\n";
    itoa(123, s);
    cout << "123 -> \"" << s << "\"\n";
    itoa(-456, s);
    cout << "-456 -> \"" << s << "\"\n";
    itoa(INT_MIN, s);
    cout << "INT_MIN -> \"" << s << "\"\n";
    itoa(INT_MAX, s);
    cout << "INT_MAX -> \"" << s << "\"\n";
    return 0;
}
