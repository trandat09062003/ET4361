#include <iostream>
#include <string>

using namespace std;

long htoi(string s) {
    long n = 0;
    int i = 0;

    if (s[i] == '0') {
        i++;
        if (s[i] == 'x' || s[i] == 'X') i++;
    }

    for (; i < s.length(); ++i) {
        int digit;
        if (s[i] >= '0' && s[i] <= '9') digit = s[i] - '0';
        else if (s[i] >= 'a' && s[i] <= 'f') digit = s[i] - 'a' + 10;
        else if (s[i] >= 'A' && s[i] <= 'F') digit = s[i] - 'A' + 10;
        else break;
        
        n = 16 * n + digit;
    }
    return n;
}

int main() {
    cout << "0x1A3 to int: " << htoi("0x1A3") << endl;
    cout << "0xff to int: " << htoi("ff") << endl;
    return 0;
}