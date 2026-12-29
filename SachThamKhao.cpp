#include "SachThamKhao.h"
#include "KiemTra.h"

SachThamKhao::SachThamKhao() : TaiLieu()
{
    linhVuc = "";
    ngonNgu = "Tieng Viet";
}

SachThamKhao::SachThamKhao(string ma, string ten, string tg, string tl, int nam, double g,
                           string lv, string nn, int slm)
    : TaiLieu(ma, ten, tg, tl, nam, g, slm)
{
    linhVuc = lv;
    ngonNgu = nn;
}

double SachThamKhao::tinhPhiMuon(int soNgay) const
{
    return soNgay * 1000;
}

string SachThamKhao::getLoai() const
{
    return "SachThamKhao";
}

void SachThamKhao::nhap(istream &is)
{
    TaiLieu::nhap(is);
    linhVuc = nhapChuoi(is, "Nhap linh vuc: ");
    ngonNgu = nhapChuoi(is, "Nhap ngon ngu: ");
}

void SachThamKhao::hienThi(ostream &os) const
{
    TaiLieu::hienThi(os);
    os << " | Linh vuc: " << linhVuc << " | Ngon ngu: " << ngonNgu << endl;
}

void SachThamKhao::ghiFile(ostream &os) const
{
    os << "SachThamKhao|";
    TaiLieu::ghiFile(os);
    os << "|" << linhVuc << "|" << ngonNgu << endl;
}

void SachThamKhao::docFile(istream &is)
{
    TaiLieu::docFile(is);
    getline(is, linhVuc, '|');
    getline(is, ngonNgu);
}
