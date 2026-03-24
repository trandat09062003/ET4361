// Bài 3: expand(s1, s2) mở rộng shorthand như a-z, 0-9 thành chuỗi đầy đủ.

#include <iostream>
#include <cctype>
#include <cstring>

using namespace std;

// Hai ký tự cùng loại (chữ thường, hoa, số) và a <= b?
static bool same_type_and_order(char a, char b) {
    if (islower((unsigned char)a) && islower((unsigned char)b)) return a <= b;
    if (isupper((unsigned char)a) && isupper((unsigned char)b)) return a <= b;
    if (isdigit((unsigned char)a) && isdigit((unsigned char)b)) return a <= b;
    return false;
}

// expand(s1, s2): đọc s1, ghi kết quả mở rộng vào s2 (giả định s2 đủ lớn).
void expand(const char s1[], char s2[]) {
    int i = 0, j = 0;
    while (s1[i] != '\0') {
        /* Dấu - ở đầu chuỗi hoặc ngay sau ký tự khác (đã xử lý) -> literal */
        if (s1[i] == '-' && (i == 0 || s1[i + 1] == '\0')) {
            s2[j++] = '-';
            i++;
            continue;
        }
        /* Range dạng x-y: cả ba ký tự tồn tại và x <= y cùng loại */
        if (s1[i] != '-' && s1[i + 1] == '-' && s1[i + 2] != '\0' &&
            same_type_and_order(s1[i], s1[i + 2])) {
            for (char c = s1[i]; c <= s1[i + 2]; c++)
                s2[j++] = c;
            i += 3;
            continue;
        }
        /* Ký tự thường (không phải range): copy */
        s2[j++] = s1[i];
        i++;
    }
    s2[j] = '\0';
}

int main() {
    // Không có input. Thử expand trên vài chuỗi mẫu và in "s1" -> "s2".
    char s2[512];
    const char* tests[] = {
        "a-z", "A-Z", "0-9",
        "a-b-c", "a-z0-9", "-a-z", "a-z-"
    };
    for (const char* s1 : tests) {
        expand(s1, s2);
        cout << "\"" << s1 << "\" -> \"" << s2 << "\"\n";
    }
    return 0;
}
