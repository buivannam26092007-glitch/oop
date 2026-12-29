#include "BanSaoTaiLieu.h"
#include "KiemTra.h"

BanSaoTaiLieu::BanSaoTaiLieu()
{
    maBanSao = "";
    maTaiLieu = "";
    trangThai = "CoSan";
    tinhTrang = "Moi";
    viTriKe = "Ke A1";
}

BanSaoTaiLieu::BanSaoTaiLieu(string maBS, string maTL, string tt, string tinhTr, string ke)
{
    maBanSao = maBS;
    maTaiLieu = maTL;
    trangThai = tt;
    tinhTrang = tinhTr;
    viTriKe = ke;
}

string BanSaoTaiLieu::getMa() const { return maBanSao; }
string BanSaoTaiLieu::getMaTaiLieu() const { return maTaiLieu; }
string BanSaoTaiLieu::getTrangThai() const { return trangThai; }
string BanSaoTaiLieu::getTinhTrang() const { return tinhTrang; }
string BanSaoTaiLieu::getViTriKe() const { return viTriKe; }

bool BanSaoTaiLieu::coSan() const { return trangThai == "CoSan"; }
void BanSaoTaiLieu::capNhatTrangThai(string tt) { trangThai = tt; }
void BanSaoTaiLieu::setTinhTrang(string tinhTr) { tinhTrang = tinhTr; }
void BanSaoTaiLieu::baoMat() { trangThai = "DaMat"; }

void BanSaoTaiLieu::nhap(istream &is)
{
    maBanSao = nhapChuoi(is, "Nhap ma ban sao (VD: GT01-06): ");
    maTaiLieu = nhapChuoi(is, "Nhap ma tai lieu goc (VD: GT01): ");
    int chonTT = nhapSoNguyen(is, "Chon tinh trang (1-Moi, 2-Cu, 3-HuHong): ", 1, 3);
    if (chonTT == 1)
        tinhTrang = "Moi";
    else if (chonTT == 2)
        tinhTrang = "Cu";
    else
        tinhTrang = "HuHong";
    viTriKe = nhapChuoi(is, "Nhap vi tri ke: ");
    trangThai = "CoSan";
}

void BanSaoTaiLieu::hienThi(ostream &os) const
{
    os << "Ma BS: " << maBanSao << " | Ma TL: " << maTaiLieu
       << " | Trang thai: " << trangThai << " | Tinh trang: " << tinhTrang
       << " | Ke: " << viTriKe << endl;
}

void BanSaoTaiLieu::ghiFile(ostream &os) const
{
    os << maBanSao << "|" << maTaiLieu << "|" << trangThai
       << "|" << tinhTrang << "|" << viTriKe << endl;
}

void BanSaoTaiLieu::docFile(istream &is)
{
    getline(is, maBanSao, '|');
    getline(is, maTaiLieu, '|');
    getline(is, trangThai, '|');
    getline(is, tinhTrang, '|');
    getline(is, viTriKe);
}
