// Bài 5: máy tính RPN với các lệnh mới cho stack: in đỉnh, nhân bản, đổi chỗ, xóa.

#include <iostream>
#include <cctype>
#include <cstdlib>
#include <cstring>

using namespace std;

#define MAXVAL 100
#define NUMBER '0'

static double val[MAXVAL];
static int sp = 0;  /* stack pointer: vị trí tiếp theo sẽ ghi */

void push(double f) {
    if (sp < MAXVAL) {
        val[sp++] = f;
    } else {
        cout << "error: stack full, can't push " << f << "\n";
    }
}

double pop(void) {
    if (sp > 0) {
        return val[--sp];
    } else {
        cout << "error: stack empty\n";
        return 0.0;
    }
}

// In phần tử đỉnh mà không lấy ra (không pop).
void print_top(void) {
    if (sp > 0) {
        cout << "top: " << val[sp - 1] << "\n";
    } else {
        cout << "error: stack empty, no top\n";
    }
}

// Nhân bản phần tử đỉnh: push thêm một bản copy của top.
void duplicate_top(void) {
    if (sp > 0) {
        push(val[sp - 1]);
    } else {
        cout << "error: stack empty, can't duplicate\n";
    }
}

// Hoán đổi hai phần tử trên cùng.
void swap_top_two(void) {
    if (sp >= 2) {
        double a = val[sp - 1];
        double b = val[sp - 2];
        val[sp - 1] = b;
        val[sp - 2] = a;
    } else {
        cout << "error: need at least 2 elements to swap\n";
    }
}

// Xóa toàn bộ stack (đặt sp = 0).
void clear_stack(void) {
    sp = 0;
    cout << "stack cleared\n";
}

/* ========== Máy tính RPN đơn giản ========== */
int getop(char s[]);
int getch(void);
void ungetch(int);

int main() {
    char s[64];
    int type;
    double op2;

    // Input: số và toán tử / lệnh RPN đọc từ stdin.
    // Output: giá trị đỉnh stack và các thông báo lỗi.
    // Cách giải: dùng stack val[] với push/pop và thêm lệnh p, d, s, c trong switch.
    cout << "RPN calculator. Commands: p=print top, d=duplicate, s=swap, c=clear, q=quit\n";
    while ((type = getop(s)) != EOF) {
        switch (type) {
            case NUMBER:
                push(atof(s));
                break;
            case '+':
                push(pop() + pop());
                break;
            case '*':
                push(pop() * pop());
                break;
            case '-':
                op2 = pop();
                push(pop() - op2);
                break;
            case '/':
                op2 = pop();
                if (op2 != 0.0) push(pop() / op2);
                else cout << "error: zero divisor\n";
                break;
            case 'p': /* print top */
                print_top();
                break;
            case 'd': /* duplicate top */
                duplicate_top();
                break;
            case 's': /* swap top two */
                swap_top_two();
                break;
            case 'c': /* clear stack */
                clear_stack();
                break;
            case 'q':
                return 0;
            case '\n':
                if (sp > 0) cout << "\t" << val[sp - 1] << "\n";
                break;
            default:
                cout << "error: unknown command " << (char)type << "\n";
                break;
        }
    }
    return 0;
}

/* Đơn giản: đọc token (số hoặc 1 ký tự) */
#define BUFSIZE 100
static char buf[BUFSIZE];
static int bufp = 0;

int getch(void) {
    return (bufp > 0) ? buf[--bufp] : cin.get();
}
void ungetch(int c) {
    if (bufp >= BUFSIZE) cout << "ungetch: too many chars\n";
    else buf[bufp++] = (char)c;
}

int getop(char s[]) {
    int i, c;
    while ((s[0] = (char)(c = getch())) == ' ' || c == '\t') {}
    s[1] = '\0';
    if (!std::isdigit((unsigned char)c) && c != '.' && c != '-')
        return c;
    i = 0;
    if (c == '-') {
        int next = getch();
        if (std::isdigit((unsigned char)next) || next == '.') {
            s[++i] = (char)next;
            c = next;
        } else {
            ungetch(next);
            return '-';
        }
    }
    if (std::isdigit((unsigned char)c))
        while (std::isdigit((unsigned char)(s[++i] = (char)getch()))) {}
    if (c == '.' || s[i] == '.') {
        if (c != '.') i++;
        while (std::isdigit((unsigned char)(s[++i] = (char)getch()))) {}
    }
    int stop = (unsigned char)s[i];  /* ký tự vừa đọc không thuộc số */
    s[i] = '\0';
    if (stop != EOF && stop != '\0') ungetch(stop);
    return NUMBER;
}
