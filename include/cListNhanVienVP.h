#ifndef CLISTNHANVIENVP_H
#define CLISTNHANVIENVP_H
#include <vector>
#include "cNhanVienVP.h"


class cListNhanVienVP
{
private:
    std::vector<cNhanVienVP> dsach;

public:
    // ═══ THIẾT LẬP ═══════════════════════════════════════════════════════════

    cListNhanVienVP(); // Khởi tạo danh sách nhân viên rỗng

    // ═══ NHẬP / XUẤT ══════════════════════════════════════════════════════════

    void nhap(); // Nhập n nhân viên từ bàn phím (n do người dùng nhập)
    void xuat() const; // Xuất toàn bộ danh sách ra màn hình

    // ═══ TÌM KIẾM / TÍNH TOÁN ════════════════════════════════════════════════

    cListNhanVienVP timMaxLuong() const; // Trả về danh sách nhân viên có lương cao nhất
    cListNhanVienVP timMaxTuoi() const; // Trả về danh sách nhân viên có tuổi cao nhất
    long long tinhTongLuong() const; // Tính tổng lương toàn bộ nhân viên

    // ═══ SẮP XẾP ══════════════════════════════════════════════════════════════

    void sapXep(); // Sắp xếp danh sách tăng dần theo lương
};

#endif // CLISTNHANVIENVP_H
