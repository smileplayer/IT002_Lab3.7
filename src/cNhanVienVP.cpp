#include <iostream>
#include "cNhanVienVP.h"

using namespace std;

// ═══════════════════════════════════════════════════════════════════════════════
// HÀM HỖ TRỢ (chỉ dùng nội bộ file)
// ═══════════════════════════════════════════════════════════════════════════════

/* Hàm đọc một số nguyên không âm từ bàn phím, lặp lại nếu nhập sai.
 * Input     : prompt (const char*) – chuỗi nhắc nhập
 * Output    : val (long long) – giá trị >= 0
 * Giải thuật:
 *   1. In chuỗi prompt ra màn hình.
 *   2. Đọc giá trị vào val bằng cin >>.
 *   3. Nếu cin.fail() hoặc val < 0:
 *      - Gọi cin.clear() để xóa cờ lỗi.
 *      - Gọi cin.ignore() để bỏ dữ liệu rác trong buffer.
 *      - In thông báo lỗi và quay lại bước 1.
 *   4. Nếu hợp lệ, trả về val.
 */
static long long readNonNegLL(const char* prompt)
{
    long long val;
    while (true)
    {
        cout << prompt;
        cin >> val;
        if (!cin.fail() && val >= 0) return val;
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Luong khong hop le, vui long nhap so nguyen khong am.\n";
    }
}

// ═══════════════════════════════════════════════════════════════════════════════
// THIẾT LẬP
// ═══════════════════════════════════════════════════════════════════════════════

/* Hàm tạo mặc định: khởi tạo nhân viên với chuỗi rỗng và lương = 0.
 * Input  : Không có
 * Output : Đối tượng cNhanVienVP với ma = ten = "", luong = 0,
 *          birthday theo NgayThangNam() mặc định (1/1/1)
 */
cNhanVienVP::cNhanVienVP() : ma(""), ten(""), birthday(), luong(0) {}

// ═══════════════════════════════════════════════════════════════════════════════
// GETTER
// ═══════════════════════════════════════════════════════════════════════════════

/*
 * Phương thức: getma() / getten() / getbirthday() / getluong()
 * Mô tả      : Trả về giá trị các thuộc tính tương ứng.
 * Input      : Không có
 * Output     : Giá trị của thuộc tính (theo kiểu tương ứng)
 */
string       cNhanVienVP::getma()       const { return ma; }
string       cNhanVienVP::getten()      const { return ten; }
NgayThangNam cNhanVienVP::getbirthday() const { return birthday; }
long long    cNhanVienVP::getluong()    const { return luong; }

// ═══════════════════════════════════════════════════════════════════════════════
// SETTER
// ═══════════════════════════════════════════════════════════════════════════════

/*
 * Phương thức: setma() / setten() / setbirthday() / setluong()
 * Mô tả      : Cập nhật giá trị các thuộc tính tương ứng.
 * Input      : Giá trị mới (theo kiểu tương ứng)
 * Output     : Thuộc tính được cập nhật; không có giá trị trả về
 */
void cNhanVienVP::setma(const string& m)                { ma = m; }
void cNhanVienVP::setten(const string& name)            { ten = name; }
void cNhanVienVP::setbirthday(const NgayThangNam& ngay) { birthday = ngay; }
void cNhanVienVP::setluong(long long salary)            { luong = salary; }

// ═══════════════════════════════════════════════════════════════════════════════
// NHẬP / XUẤT
// ═══════════════════════════════════════════════════════════════════════════════

/* Phương thức: Nhập thông tin nhân viên từ bàn phím (có kiểm tra hợp lệ).
 * Giải thuật :
 *   - Mã       : đọc bằng cin >> (không có khoảng trắng).
 *   - Tên      : bỏ '\n' còn trong buffer bằng cin.ignore() → đọc bằng getline()
 *                để nhận chuỗi có khoảng trắng.
 *   - Ngày sinh: gọi birthday.Nhap() — tự kiểm tra hợp lệ bên trong NgayThangNam.
 *                Sau khi Nhap() dùng cin >>, '\n' vẫn còn trong buffer → gọi
 *                cin.ignore() để dọn sạch trước các lần đọc tiếp theo.
 *   - Lương    : gọi readNonNegLL() — đảm bảo lương >= 0.
 * Input      : Người dùng nhập từ bàn phím
 * Output     : Các thuộc tính ma, ten, birthday, luong được cập nhật
 */
void cNhanVienVP::nhap()
{
    cout << "Nhap ma nhan vien: ";
    cin >> ma;
    cin.ignore(1000, '\n');

    cout << "Nhap ten nhan vien: ";
    getline(cin, ten);

    cout << "Nhap ngay thang nam sinh:\n";
    birthday.Nhap();
    cin.ignore(1000, '\n');

    luong = readNonNegLL("Nhap luong co ban: ");
    cin.ignore(1000, '\n');
}

/* Phương thức: Xuất thông tin nhân viên ra màn hình.
 * Giải thuật : In lần lượt các thuộc tính; gọi birthday.Xuat() cho ngày sinh.
 * Input      : Không có
 * Output     : Thông tin đầy đủ của nhân viên được in ra stdout
 */
void cNhanVienVP::xuat() const
{
    cout << "Ma NV    : " << ma << "\n";
    cout << "Ho ten   : " << ten << "\n";
    cout << "Ngay sinh: "; birthday.Xuat(); cout << "\n";
    cout << "Luong    : " << luong << "\n";
}

// ═══════════════════════════════════════════════════════════════════════════════
// TOÁN TỬ
// ═══════════════════════════════════════════════════════════════════════════════

/* Toán tử <: So sánh hai nhân viên theo lương (tăng dần).
 * Input      : b (const cNhanVienVP&) – nhân viên cần so sánh
 * Output     : true nếu lương của *this nhỏ hơn lương của b
 */
bool cNhanVienVP::operator<(const cNhanVienVP& b) const
{
    return luong < b.luong;
}

/* Toán tử ==: Kiểm tra hai nhân viên có cùng lương không.
 * Input      : b (const cNhanVienVP&) – nhân viên cần so sánh
 * Output     : true nếu lương của *this bằng lương của b
 */
bool cNhanVienVP::operator==(const cNhanVienVP& b) const
{
    return luong == b.luong;
}
