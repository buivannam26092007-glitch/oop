#ifndef NGUOIDUNG_H
#define NGUOIDUNG_H

#include <iostream>
#include <string>
using namespace std;

class NguoiDung
{
protected:
    string ma;
    string hoTen;
    string sdt;
    string email;

public:
    NguoiDung();
    NguoiDung(string m, string ten, string s, string em);
    virtual ~NguoiDung();

    virtual void hienThi(ostream &os) const = 0;
    virtual string getVaiTro() const = 0;

    virtual void nhap(istream &is);
    virtual void ghiFile(ostream &os) const;
    virtual void docFile(istream &is);

    string getMa() const;
    string getHoTen() const;
};

#endif
