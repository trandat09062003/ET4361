#include <iostream>

using namespace std;

int main() {
    unsigned int x1 = 0xFF33, MASK1 = 0xFF00;
    int c1 = x1 & MASK1 == 0;
    cout << "Ex 2.1: " << c1 << endl;

    int x2 = 10, y2 = 2, z2 = 2;
    z2 = y2 = x2++ + ++y2 * 2;
    cout << "Ex 2.2: z=" << z2 << ", y=" << y2 << ", x=" << x2 << endl;

    int x3 = 10, y3 = 4, z3 = 1;
    y3 >>= x3 & 0x2 && z3;
    cout << "Ex 2.3: y=" << y3 << endl;

    return 0;
}