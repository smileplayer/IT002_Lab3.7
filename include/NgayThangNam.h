#ifndef NGAYTHANGNAM_H
#define NGAYTHANGNAM_H

class NgayThangNam
{
private:
    int iNgay, iThang, iNam;

public:
    // ═══ THIẾT LẬP ═══════════════════════════════════════════════════════════

    NgayThangNam(); // Khởi tạo ngày tháng năm mặc định (1/1/1)

    // ═══ GETTER ═══════════════════════════════════════════════════════════════

    int getNam() const; // Trả về năm

    // ═══ NHẬP / XUẤT ══════════════════════════════════════════════════════════

    void Nhap(); // Nhập ngày tháng năm từ bàn phím (có kiểm tra hợp lệ)
    void Xuat() const; // Xuất ngày tháng năm ra màn hình theo định dạng dd/mm/yyyy
};

#endif // NGAYTHANGNAM_H
