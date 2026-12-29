#ifndef NHANVIEN_H
#define NHANVIEN_H

#include "NguoiDung.h"

class NhanVien : public NguoiDung
{
private:
    string chucVu;
    double luong;

public:
    NhanVien();
    NhanVien(string m, string ten, string s, string em, string cv, double l);

    void hienThi(ostream &os) const override;
    string getVaiTro() const override;
    void nhap(istream &is) override;
    void ghiFile(ostream &os) const override;
    void docFile(istream &is) override;
};

#endif
