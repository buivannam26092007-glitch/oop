#include "TapChiChuyenNganh.h"
#include "KiemTra.h"

TapChiChuyenNganh::TapChiChuyenNganh() : TaiLieu()
{
    soKy = 1;
    tapSo = 1;
    issn = "";
    chuyenNganh = "";
}

TapChiChuyenNganh::TapChiChuyenNganh(string ma, string ten, string tg, string tl, int nam, double g,
                                     int sk, int ts, string maIssn, string cn, int slm)
    : TaiLieu(ma, ten, tg, tl, nam, g, slm)
{
    soKy = sk;
    tapSo = ts;
    issn = maIssn;
    chuyenNganh = cn;
}

double TapChiChuyenNganh::tinhPhiMuon(int soNgay) const
{
    return soNgay * 1500;
}

string TapChiChuyenNganh::getLoai() const
{
    return "TapChi";
}

void TapChiChuyenNganh::nhap(istream &is)
{
    TaiLieu::nhap(is);
    soKy = nhapSoNguyen(is, "Nhap so ky (1-10000): ", 1, 10000);
    tapSo = nhapSoNguyen(is, "Nhap tap so (1-10000): ", 1, 10000);
    issn = nhapChuoi(is, "Nhap ISSN: ");
    chuyenNganh = nhapChuoi(is, "Nhap chuyen nganh: ");
}

void TapChiChuyenNganh::hienThi(ostream &os) const
{
    TaiLieu::hienThi(os);
    os << " | Ky: " << soKy << " | Tap: " << tapSo
       << " | ISSN: " << issn << " | CN: " << chuyenNganh << endl;
}

void TapChiChuyenNganh::ghiFile(ostream &os) const
{
    os << "TapChi|";
    TaiLieu::ghiFile(os);
    os << "|" << soKy << "|" << tapSo << "|" << issn << "|" << chuyenNganh << endl;
}

void TapChiChuyenNganh::docFile(istream &is)
{
    TaiLieu::docFile(is);
    string tam;
    getline(is, tam, '|');
    soKy = stoi(tam);
    getline(is, tam, '|');
    tapSo = stoi(tam);
    getline(is, issn, '|');
    getline(is, chuyenNganh);
}
