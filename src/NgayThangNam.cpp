#include <iostream>
#include "NgayThangNam.h"

using namespace std;

// ═══════════════════════════════════════════════════════════════════════════════
// HÀM HỖ TRỢ (chỉ dùng nội bộ file)
// ═══════════════════════════════════════════════════════════════════════════════

/* Hàm đọc số nguyên từ bàn phím, lặp lại nếu người dùng nhập sai.
 * Input   : prompt (const char*) – chuỗi nhắc nhập
 * Output  : val (int) – số nguyên hợp lệ
 * Giải thuật:
 *   1. In chuỗi prompt ra màn hình.
 *   2. Đọc giá trị vào val bằng cin >>.
 *   3. Nếu cin.fail() (nhập ký tự không phải số):
 *      - Gọi cin.clear() để xóa cờ lỗi.
 *      - Gọi cin.ignore() để bỏ dữ liệu rác trong buffer.
 *      - In thông báo lỗi và quay lại bước 1.
 *   4. Nếu hợp lệ, trả về val.
 */
static int readInt(const char* prompt)
{
    int val;
    while (true)
    {
        cout << prompt;
        cin >> val;
        if (!cin.fail()) return val;
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Vui long nhap so nguyen.\n";
    }
}

/* Hàm kiểm tra năm nhuận.
 * Input   : nam (int) – năm cần kiểm tra
 * Output  : true nếu là năm nhuận, false nếu không
 * Giải thuật: Năm nhuận thỏa một trong hai điều kiện:
 *             1. Chia hết cho 400, HOẶC
 *             2. Chia hết cho 4 VÀ không chia hết cho 100.
 */
static bool isLeapYear(int nam)
{
    return (nam % 4 == 0 && nam % 100 != 0) || (nam % 400 == 0);
}

/* Hàm trả về số ngày tối đa của một tháng trong năm cụ thể.
 * Input   : thang (int) – tháng cần kiểm tra (1–12)
 *           nam   (int) – năm (để xét năm nhuận cho tháng 2)
 * Output  : Số ngày tối đa (int): 28, 29, 30 hoặc 31
 * Giải thuật:
 *   - Tháng 2: năm nhuận → 29, không nhuận → 28.
 *   - Tháng 4, 6, 9, 11 → 30 ngày.
 *   - Còn lại → 31 ngày.
 */
static int dayLimit(int thang, int nam)
{
    if (thang == 2)
        return isLeapYear(nam) ? 29 : 28;
    if (thang == 4 || thang == 6 || thang == 9 || thang == 11)
        return 30;
    return 31;
}

// ═══════════════════════════════════════════════════════════════════════════════
// THIẾT LẬP
// ═══════════════════════════════════════════════════════════════════════════════

/* Hàm tạo mặc định: khởi tạo ngày tháng năm với giá trị 1/1/1.
 * Input  : Không có
 * Output : Đối tượng NgayThangNam với iNgay = iThang = iNam = 1
 */
NgayThangNam::NgayThangNam() : iNgay(1), iThang(1), iNam(1) {}

// ═══════════════════════════════════════════════════════════════════════════════
// GETTER
// ═══════════════════════════════════════════════════════════════════════════════

/* Phương thức: Trả về năm.
 * Input  : Không có
 * Output : iNam (int)
 */
int NgayThangNam::getNam() const { return iNam; }

// ═══════════════════════════════════════════════════════════════════════════════
// NHẬP / XUẤT
// ═══════════════════════════════════════════════════════════════════════════════

/* Phương thức: Nhập ngày, tháng, năm từ bàn phím (có kiểm tra hợp lệ).
 * Giải thuật :
 *   1. Dùng readInt() đọc lần lượt iNgay, iThang, iNam — mỗi lần đọc
 *      tự xử lý lỗi nhập ký tự không phải số.
 *   2. Kiểm tra ràng buộc: ngày/tháng/năm > 0, tháng <= 12,
 *      ngày <= dayLimit(tháng, năm).
 *   3. Nếu không hợp lệ: in thông báo và lặp lại từ bước 1.
 *   4. Nếu hợp lệ: thoát vòng lặp.
 * Input      : Người dùng nhập từ bàn phím
 * Output     : iNgay, iThang, iNam được cập nhật; không có giá trị trả về
 */
void NgayThangNam::Nhap()
{
    while (true)
    {
        iNgay = readInt("Nhap ngay : ");
        iThang = readInt("Nhap thang: ");
        iNam = readInt("Nhap nam  : ");

        if (iNgay  <= 0 || iThang <= 0 || iNam <= 0 ||
            iThang > 12 || iNgay  > dayLimit(iThang, iNam))
        {
            cout << "Ngay thang nam khong hop le, vui long nhap lai.\n";
            continue;
        }

        break;
    }
}

/* Phương thức: Xuất ngày tháng năm ra màn hình theo định dạng dd/mm/yyyy.
 * Input  : Không có
 * Output : Chuỗi "dd/mm/yyyy" được in ra stdout
 */
void NgayThangNam::Xuat() const
{
    if (iNgay < 10) cout << 0;
    cout << iNgay << '/';
    if (iThang < 10) cout << 0;
    cout << iThang << '/';
    if (iNam < 10) cout << 0;
    cout << iNam;
}
