#include <iostream>
#include <cstdio> // Thư viện cho getchar() và EOF

using namespace std;

int main() {
    int i, lim = 100;
    char c;
    char s[100];

    cout << "Hay nhap mot chuoi bat ky (toi da 100 ky tu): " << endl;

    /* Yeu cau: viet lai vong lap sau ma khong dung &&:
       for (i=0; i < lim-1 && (c=getchar()) != '\n' && c != EOF; ++i)
    */

    for (i = 0; i < lim - 1; ++i) {
        c = getchar();
        
        // Neu gap ky tu xuong dong (Enter), thoat vong lap
        if (c == '\n') {
            break;
        }
        
        // Neu gap ket thuc tap tin, thoat vong lap
        if (c == EOF) {
            break;
        }
        
        s[i] = c;
    }
    
    // Them ky tu ket thuc chuoi
    s[i] = '\0';

    cout << "-------------------------------" << endl;
    cout << "Ket qua chuoi ban vua nhap la: " << s << endl;

    return 0;
}