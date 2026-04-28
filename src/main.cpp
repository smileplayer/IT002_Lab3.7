#include <iostream>
#include "cListNhanVienVP.h"

using namespace std;

int main()
{
    cListNhanVienVP ds;

    cout << "=== NHAP DANH SACH NHAN VIEN ===\n";
    ds.nhap();

    cout << "\n=== DANH SACH NHAN VIEN ===\n";
    ds.xuat();

    cout << "\n=== NHAN VIEN CO LUONG CAO NHAT ===\n";
    ds.timMaxLuong().xuat();

    cout << "\n=== NHAN VIEN CO TUOI CAO NHAT ===\n";
    ds.timMaxTuoi().xuat();

    cout << "\n=== TONG LUONG CONG TY PHAI TRA ===\n";
    cout << "Tong luong: " << ds.tinhTongLuong() << "\n";

    cout << "\n=== DANH SACH SAP XEP TANG DAN THEO LUONG ===\n";
    ds.sapXep();
    ds.xuat();

    return 0;
}
