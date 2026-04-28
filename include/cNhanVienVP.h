#ifndef CNHANVIENVP_H
#define CNHANVIENVP_H
#include <string>
#include "NgayThangNam.h"


class cNhanVienVP
{
private:
    std::string ma, ten;
    NgayThangNam birthday;
    long long luong;

public:
    // ═══ THIẾT LẬP ═══════════════════════════════════════════════════════════

    cNhanVienVP(); // Khởi tạo nhân viên với chuỗi rỗng và lương = 0

    // ═══ GETTER ═══════════════════════════════════════════════════════════════

    std::string getma() const; // Trả về mã nhân viên
    std::string getten() const; // Trả về họ tên nhân viên
    NgayThangNam getbirthday() const; // Trả về ngày sinh
    long long getluong() const; // Trả về lương cơ bản

    // ═══ SETTER ═══════════════════════════════════════════════════════════════

    void setma(const std::string& m); // Cập nhật mã nhân viên
    void setten(const std::string& name); // Cập nhật họ tên
    void setbirthday(const NgayThangNam& ngay); // Cập nhật ngày sinh
    void setluong(long long salary); // Cập nhật lương cơ bản

    // ═══ NHẬP / XUẤT ══════════════════════════════════════════════════════════

    void nhap(); // Nhập thông tin nhân viên từ bàn phím (có kiểm tra hợp lệ)
    void xuat() const;  // Xuất thông tin nhân viên ra màn hình

    // ═══ TOÁN TỬ ══════════════════════════════════════════════════════════════

    bool operator<(const cNhanVienVP& b)  const; // So sánh theo lương (tăng dần)
    bool operator==(const cNhanVienVP& b) const; // Bằng nhau khi lương bằng nhau
};

#endif // CNHANVIENVP_H
