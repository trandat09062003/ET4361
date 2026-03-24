# Giải thích bài tập C++ (ET4361)

## Cấu trúc file

| File | Nội dung |
|------|----------|
| `exercise1_loops.cpp` | Chuyển for/do-while sang while |
| `exercise2_itoa.cpp` | itoa xử lý INT_MIN (bù hai) |
| `exercise3_expand.cpp` | Hàm expand(s1, s2) mở rộng shorthand |
| `exercise4_itob.cpp` | itob(n, s, b) – đổi số sang chuỗi cơ số b |
| `exercise5_stack.cpp` | Stack RPN + lệnh in đỉnh, nhân bản, đổi chỗ, xóa |

---

## Bài 1: Chuyển đổi vòng lặp

- **factorial:** Vòng `for (i=2; i<=n; i++) ret *= i;` được viết lại thành `while`: khởi tạo `i=2`, điều kiện `i<=n`, cuối vòng `i++`.
- **sample_geometric_rv:** Vòng `do { ... } while (q>=p);` tương đương với: gán `q = 1.0` (để vào vòng ít nhất một lần), rồi `while (q >= p) { ... }`.

---

## Bài 2: itoa và bù hai

- **Tại sao itoa dễ sai với INT_MIN?**  
  Trong bù hai, số âm lớn nhất là \(-2^{31}\) (32-bit). Không có số dương \(+2^{31}\) trong `int`. Nếu làm `n = -n` khi `n = INT_MIN` thì bị tràn (undefined behaviour).

- **Cách sửa:** Không dùng `-n` cho số âm. Với `n < 0` dùng `unsigned u`: nếu `n == INT_MIN` thì `u = (unsigned)INT_MIN` (giá trị \(2^{31}\)), ngược lại `u = (unsigned)(-n)`. Lấy từng chữ số từ `u % 10`, `u /= 10` rồi đảo chuỗi (và thêm dấu `-`).

---

## Bài 3: expand(s1, s2)

- **Ý tưởng:** Duyệt `s1`, ghi kết quả mở rộng vào `s2`.
- **Range:** Nếu gặp dạng `x-y` (cùng loại chữ thường/chữ hoa/chữ số và \(x \le y\)) thì ghi từ `x` đến `y`.
- **Dấu `-` literal:** `-` ở đầu chuỗi hoặc ở cuối (sau ký tự cuối) được in nguyên là `-`.
- **Ví dụ:** `a-z` → `abc...xyz`, `-a-z` → `-` + `a..z`, `a-z-` → `a..z` + `-`.

---

## Bài 4: itob(n, s, b)

- **Chức năng:** Đổi số nguyên `n` (có thể âm) sang chuỗi trong cơ số `b` (2–16), lưu vào `s`.
- **Cơ số 16:** `itob(n, s, 16)` cho chuỗi hex (0-9, a-f).
- **Tránh tràn:** Giống itoa, dùng `unsigned` khi `n` âm; riêng `INT_MIN` gán `u = (unsigned)INT_MIN`.
- **Chữ số:** Mảng `"0123456789abcdef"`, chữ số thứ `u % b` được nối vào chuỗi rồi đảo (và thêm `-` nếu cần).

---

## Bài 5: Stack – lệnh bổ sung

- **Print top (p):** In phần tử đỉnh (`val[sp-1]`) không pop.
- **Duplicate (d):** `push(val[sp-1])` để nhân bản đỉnh.
- **Swap (s):** Đổi chỗ `val[sp-1]` và `val[sp-2]`.
- **Clear (c):** Gán `sp = 0`.

Chương trình là máy tính RPN: nhập số, `+ - * /`, và các lệnh `p`, `d`, `s`, `c`, `q` (thoát).

---

## Biên dịch và chạy

```bash
cd /home/dat/Desktop/ET4361
g++ -o ex1 exercise1_loops.cpp && ./ex1
g++ -o ex2 exercise2_itoa.cpp && ./ex2
g++ -o ex3 exercise3_expand.cpp && ./ex3
g++ -o ex4 exercise4_itob.cpp && ./ex4
g++ -o ex5 exercise5_stack.cpp && ./ex5
```
