#include <iostream>
#include <algorithm>
#include "cListNhanVienVP.h"

using namespace std;

// ═══════════════════════════════════════════════════════════════════════════════
// HÀM HỖ TRỢ (chỉ dùng nội bộ file)
// ═══════════════════════════════════════════════════════════════════════════════

/* Hàm đọc số nguyên dương từ bàn phím, lặp lại nếu người dùng nhập sai.
 * Input   : prompt (const char*) – chuỗi nhắc nhập
 * Output  : val (int) – số nguyên >= 1
 * Giải thuật:
 *   1. In chuỗi prompt ra màn hình.
 *   2. Đọc giá trị vào val bằng cin >>.
 *   3. Nếu cin.fail() hoặc val < 1:
 *      - Gọi cin.clear() để xóa cờ lỗi.
 *      - Gọi cin.ignore() để bỏ dữ liệu rác trong buffer.
 *      - In thông báo lỗi và quay lại bước 1.
 *   4. Nếu hợp lệ, trả về val.
 */
static int readPositiveInt(const char* prompt)
{
    int val;
    while (true)
    {
        cout << prompt;
        cin >> val;
        if (!cin.fail() && val >= 1) return val;
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Vui long nhap so nguyen duong.\n";
    }
}

// ═══════════════════════════════════════════════════════════════════════════════
// THIẾT LẬP
// ═══════════════════════════════════════════════════════════════════════════════

/* Hàm tạo mặc định: khởi tạo danh sách nhân viên rỗng.
 * Input  : Không có
 * Output : Đối tượng cListNhanVienVP với vector dsach rỗng
 */
cListNhanVienVP::cListNhanVienVP() {}

// ═══════════════════════════════════════════════════════════════════════════════
// NHẬP / XUẤT
// ═══════════════════════════════════════════════════════════════════════════════

/* Phương thức: Nhập n nhân viên văn phòng từ bàn phím.
 * Giải thuật :
 *   1. Đọc số nhân viên n (>= 1) bằng readPositiveInt().
 *   2. Dọn '\n' còn trong buffer trước khi nhập từng nhân viên.
 *   3. Resize vector thành n phần tử mặc định.
 *   4. Gọi nhap() cho từng nhân viên theo thứ tự.
 * Input      : Người dùng nhập số nhân viên và thông tin từng người
 * Output     : vector dsach được khởi tạo với n nhân viên; không có giá trị trả về
 */
void cListNhanVienVP::nhap()
{
    int n = readPositiveInt("Nhap so nhan vien: ");
    cin.ignore(1000, '\n');

    dsach.resize(n);
    for (int i = 0; i < n; ++i)
    {
        cout << "\n--- Nhan vien thu " << i + 1 << " ---\n";
        dsach[i].nhap();
    }
}

/* Phương thức: Xuất toàn bộ danh sách nhân viên ra màn hình.
 * Giải thuật : In header → duyệt vector dsach, in STT và gọi xuat() từng phần tử.
 * Input      : Không có
 * Output     : Thông tin tất cả nhân viên được in ra stdout kèm số thứ tự
 */
void cListNhanVienVP::xuat() const
{
    cout << "DANH SACH NHAN VIEN (" << dsach.size() << " nguoi)\n";
    for (int i = 0; i < (int)dsach.size(); ++i)
    {
        cout << "----------------------------\n";
        cout << "STT: " << i + 1 << "\n";
        dsach[i].xuat();
    }
}

// ═══════════════════════════════════════════════════════════════════════════════
// TÌM KIẾM / TÍNH TOÁN
// ═══════════════════════════════════════════════════════════════════════════════

/* Phương thức: Tìm tất cả nhân viên có lương cao nhất.
 * Giải thuật :
 *   1. Duyệt dsach tìm lương cao nhất bằng operator<.
 *   2. Duyệt lại, thêm vào result tất cả nhân viên có lương == max (operator==).
 *   3. Trả về danh sách result (có thể có nhiều nhân viên cùng lương cao nhất).
 * Input      : Không có (yêu cầu dsach không rỗng để có kết quả ý nghĩa)
 * Output     : cListNhanVienVP chứa tất cả nhân viên có lương cao nhất
 */
cListNhanVienVP cListNhanVienVP::timMaxLuong() const
{
    cNhanVienVP maxNV = dsach[0];
    for (size_t i = 1; i < dsach.size(); ++i)
        if (maxNV < dsach[i]) maxNV = dsach[i];

    cListNhanVienVP result;
    for (size_t i = 0; i < dsach.size(); ++i)
        if (dsach[i] == maxNV) result.dsach.push_back(dsach[i]);

    return result;
}

/* Phương thức: Tìm tất cả nhân viên có tuổi cao nhất.
 * Giải thuật :
 *   Tuổi tính theo năm sinh — cùng năm sinh là cùng tuổi.
 *   1. Duyệt dsach tìm năm sinh nhỏ nhất (sinh sớm nhất = già nhất).
 *   2. Duyệt lại, thêm vào result tất cả nhân viên có cùng năm sinh đó.
 * Input      : Không có (yêu cầu dsach không rỗng để có kết quả ý nghĩa)
 * Output     : cListNhanVienVP chứa tất cả nhân viên có tuổi cao nhất
 */
cListNhanVienVP cListNhanVienVP::timMaxTuoi() const
{
    int minNam = dsach[0].getbirthday().getNam();
    for (size_t i = 1; i < dsach.size(); ++i)
    {
        int nam = dsach[i].getbirthday().getNam();
        if (nam < minNam) minNam = nam;
    }

    cListNhanVienVP result;
    for (size_t i = 0; i < dsach.size(); ++i)
        if (dsach[i].getbirthday().getNam() == minNam)
            result.dsach.push_back(dsach[i]);

    return result;
}

/* Phương thức: Tính tổng lương toàn bộ nhân viên trong danh sách.
 * Giải thuật : Duyệt toàn bộ dsach, cộng dồn getluong() vào biến result.
 * Input      : Không có
 * Output     : Tổng lương (long long, >= 0)
 */
long long cListNhanVienVP::tinhTongLuong() const
{
    long long result = 0;
    for (size_t i = 0; i < dsach.size(); ++i)
        result += dsach[i].getluong();
    return result;
}

// ═══════════════════════════════════════════════════════════════════════════════
// SẮP XẾP
// ═══════════════════════════════════════════════════════════════════════════════

/* Phương thức: Sắp xếp danh sách nhân viên tăng dần theo lương.
 * Giải thuật : Dùng std::sort() với operator< đã định nghĩa trong cNhanVienVP
 *              (lương nhỏ hơn → đứng trước). Nhân viên lương thấp nhất đứng đầu.
 * Input      : Không có
 * Output     : vector dsach được sắp xếp tại chỗ, không có giá trị trả về
 */
void cListNhanVienVP::sapXep()
{
    sort(dsach.begin(), dsach.end());
}
