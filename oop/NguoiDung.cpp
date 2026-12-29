#include "NguoiDung.h"
#include "KiemTra.h"

NguoiDung::NguoiDung() {
    ma = "";
    hoTen = "";
    sdt = "";
    email = "";
}

NguoiDung::NguoiDung(string m, string ten, string s, string em) {
    ma = m;
    hoTen = ten;
    sdt = s;
    email = em;
}

NguoiDung::~NguoiDung() {}

void NguoiDung::nhap(istream& is) {
    ma = nhapChuoi(is, "Nhap ma: ");
    hoTen = nhapChuoi(is, "Nhap ho ten: ");
    sdt = nhapChuoi(is, "Nhap SDT: ");
    email = nhapChuoi(is, "Nhap email: ");
}

void NguoiDung::ghiFile(ostream& os) const {
    os << ma << "|" << hoTen << "|" << sdt << "|" << email;
}

void NguoiDung::docFile(istream& is) {
    getline(is, ma, '|');
    getline(is, hoTen, '|');
    getline(is, sdt, '|');
    getline(is, email, '|');
}

string NguoiDung::getMa() const { return ma; }
string NguoiDung::getHoTen() const { return hoTen; }
