#include "NhanVien.h"
#include "KiemTra.h"

NhanVien::NhanVien() : NguoiDung()
{
    chucVu = "Thu thu";
    luong = 0;
}

NhanVien::NhanVien(string m, string ten, string s, string em, string cv, double l)
    : NguoiDung(m, ten, s, em)
{
    chucVu = cv;
    luong = l;
}

void NhanVien::hienThi(ostream &os) const
{
    os << "[NhanVien] Ma: " << ma << " | Ten: " << hoTen
       << " | SDT: " << sdt << " | Chuc vu: " << chucVu
       << " | Luong: " << (long long)luong << " VND" << endl;
}

string NhanVien::getVaiTro() const
{
    return "NhanVien";
}

void NhanVien::nhap(istream &is)
{
    NguoiDung::nhap(is);
    chucVu = nhapChuoi(is, "Nhap chuc vu: ");
    luong = nhapSoTien(is, "Nhap luong (VD: 8000000): ");
}

void NhanVien::ghiFile(ostream &os) const
{
    NguoiDung::ghiFile(os);
    os << "|" << chucVu << "|" << (long long)luong << endl;
}

void NhanVien::docFile(istream &is)
{
    NguoiDung::docFile(is);
    string tam;
    getline(is, chucVu, '|');
    getline(is, tam);
    luong = stod(tam);
}
