#include "TaiLieu.h"
#include "KiemTra.h"

TaiLieu::TaiLieu()
{
    maTaiLieu = "";
    tenTaiLieu = "";
    tacGia = "";
    theLoai = "";
    namXuatBan = 2024;
    gia = 0;
    soLanMuon = 0;
}

TaiLieu::TaiLieu(string ma, string ten, string tg, string tl, int nam, double g, int slm)
{
    maTaiLieu = ma;
    tenTaiLieu = ten;
    tacGia = tg;
    theLoai = tl;
    namXuatBan = nam;
    gia = g;
    soLanMuon = slm;
}

TaiLieu::~TaiLieu() {}

void TaiLieu::nhap(istream &is)
{
    maTaiLieu = nhapChuoi(is, "Nhap ma tai lieu: ");
    tenTaiLieu = nhapChuoi(is, "Nhap ten tai lieu: ");
    tacGia = nhapChuoi(is, "Nhap tac gia: ");
    theLoai = nhapChuoi(is, "Nhap the loai: ");
    namXuatBan = nhapSoNguyen(is, "Nhap nam xuat ban (1900-2026): ", 1900, 2026);
    gia = nhapSoTien(is, "Nhap gia sach (VD: 85000): ");
    soLanMuon = 0;
}

void TaiLieu::hienThi(ostream &os) const
{
    os << "[" << getLoai() << "] Ma: " << maTaiLieu
       << " | Ten: " << tenTaiLieu
       << " | TG: " << tacGia
       << " | TL: " << theLoai
       << " | Nam: " << namXuatBan
       << " | Gia: " << (long long)gia
       << " | Luot muon: " << soLanMuon;
}

void TaiLieu::ghiFile(ostream &os) const
{
    os << maTaiLieu << "|" << tenTaiLieu << "|" << tacGia << "|"
       << theLoai << "|" << namXuatBan << "|" << (long long)gia << "|" << soLanMuon;
}

void TaiLieu::docFile(istream &is)
{
    string tam;
    getline(is, maTaiLieu, '|');
    getline(is, tenTaiLieu, '|');
    getline(is, tacGia, '|');
    getline(is, theLoai, '|');
    getline(is, tam, '|');
    namXuatBan = stoi(tam);
    getline(is, tam, '|');
    gia = stod(tam);
    getline(is, tam, '|');
    soLanMuon = stoi(tam);
}

bool TaiLieu::operator==(const TaiLieu &other) const
{
    return maTaiLieu == other.maTaiLieu;
}

bool TaiLieu::operator<(const TaiLieu &other) const
{
    return gia < other.gia;
}

ostream &operator<<(ostream &os, const TaiLieu &tl)
{
    tl.hienThi(os);
    return os;
}

string TaiLieu::getMa() const { return maTaiLieu; }
string TaiLieu::getTen() const { return tenTaiLieu; }
string TaiLieu::getTheLoai() const { return theLoai; }
double TaiLieu::getGia() const { return gia; }
int TaiLieu::getSoLanMuon() const { return soLanMuon; }

void TaiLieu::setMa(string ma) { maTaiLieu = ma; }
void TaiLieu::setSoLanMuon(int slm) { soLanMuon = slm; }
void TaiLieu::tangSoLanMuon() { soLanMuon++; }
