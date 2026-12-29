#include "GiaoTrinh.h"
#include "KiemTra.h"

GiaoTrinh::GiaoTrinh() : TaiLieu()
{
    monHoc = "";
    lanTaiBan = 1;
}

GiaoTrinh::GiaoTrinh(string ma, string ten, string tg, string tl, int nam, double g,
                     string mh, int ltb, int slm)
    : TaiLieu(ma, ten, tg, tl, nam, g, slm)
{
    monHoc = mh;
    lanTaiBan = ltb;
}

double GiaoTrinh::tinhPhiMuon(int soNgay) const
{
    return soNgay * 500;
}

string GiaoTrinh::getLoai() const
{
    return "GiaoTrinh";
}

void GiaoTrinh::nhap(istream &is)
{
    TaiLieu::nhap(is);
    monHoc = nhapChuoi(is, "Nhap mon hoc: ");
    lanTaiBan = nhapSoNguyen(is, "Nhap lan tai ban (1-100): ", 1, 100);
}

void GiaoTrinh::hienThi(ostream &os) const
{
    TaiLieu::hienThi(os);
    os << " | Mon: " << monHoc << " | Tai ban: " << lanTaiBan << endl;
}

void GiaoTrinh::ghiFile(ostream &os) const
{
    os << "GiaoTrinh|";
    TaiLieu::ghiFile(os);
    os << "|" << monHoc << "|" << lanTaiBan << endl;
}

void GiaoTrinh::docFile(istream &is)
{
    TaiLieu::docFile(is);
    string tam;
    getline(is, monHoc, '|');
    getline(is, tam);
    lanTaiBan = stoi(tam);
}
