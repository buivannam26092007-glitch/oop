#include "PhieuMuon.h"
#include "KiemTra.h"

const double PhieuMuon::DON_GIA_PHAT = 5000;

PhieuMuon::PhieuMuon()
{
    maPhieu = "";
    maDocGia = "";
    maBanSao = "";
    maNhanVien = "";
    ngayMuon = "";
    hanTra = "";
    ngayTraThucTe = "-";
    trangThai = "DangMuon";
    phiMuon = 0;
    tienPhat = 0;
}

PhieuMuon::PhieuMuon(string mp, string mdg, string mbs, string mnv, string nm, string ht)
{
    maPhieu = mp;
    maDocGia = mdg;
    maBanSao = mbs;
    maNhanVien = mnv;
    ngayMuon = nm;
    hanTra = ht;
    ngayTraThucTe = "-";
    trangThai = "DangMuon";
    phiMuon = 0;
    tienPhat = 0;
}

string PhieuMuon::getMa() const { return maPhieu; }
string PhieuMuon::getMaDocGia() const { return maDocGia; }
string PhieuMuon::getMaBanSao() const { return maBanSao; }
string PhieuMuon::getNgayMuon() const { return ngayMuon; }
bool PhieuMuon::dangMuon() const { return trangThai == "DangMuon"; }

int PhieuMuon::tinhSoNgayMuon(string ngayKetThuc) const
{
    long n = doiNgayRaSo(ngayKetThuc) - doiNgayRaSo(ngayMuon);
    return (n > 0) ? (int)n : 1; // tinh it nhat 1 ngay
}

int PhieuMuon::tinhSoNgayQuaHan(string ngayKetThuc) const
{
    long n = doiNgayRaSo(ngayKetThuc) - doiNgayRaSo(hanTra);
    return (n > 0) ? (int)n : 0;
}

double PhieuMuon::tinhTienPhat(string ngayKetThuc) const
{
    return tinhSoNgayQuaHan(ngayKetThuc) * DON_GIA_PHAT;
}

void PhieuMuon::xacNhanTraSach(string ngayTra, double phi)
{
    ngayTraThucTe = ngayTra;
    phiMuon = phi;
    tienPhat = tinhTienPhat(ngayTra);
    trangThai = "DaTra";
}

double PhieuMuon::xuLyMatSach(string ngayBao, double giaSach, double phi)
{
    ngayTraThucTe = ngayBao;
    phiMuon = phi;
    tienPhat = tinhTienPhat(ngayBao) + 1.5 * giaSach; // den 150% gia sach
    trangThai = "BaoMat";
    return tienPhat;
}

void PhieuMuon::hienThi(ostream &os) const
{
    os << "Phieu: " << maPhieu << " | DG: " << maDocGia
       << " | BS: " << maBanSao << " | NV: " << maNhanVien
       << " | Muon: " << ngayMuon << " | Han: " << hanTra
       << " | Tra/Bao: " << ngayTraThucTe << " | TT: " << trangThai
       << " | Phi: " << (long long)phiMuon << " | Phat: " << (long long)tienPhat << endl;
}

void PhieuMuon::ghiFile(ostream &os) const
{
    os << maPhieu << "|" << maDocGia << "|" << maBanSao << "|" << maNhanVien << "|"
       << ngayMuon << "|" << hanTra << "|" << ngayTraThucTe << "|" << trangThai << "|"
       << (long long)phiMuon << "|" << (long long)tienPhat << endl;
}

void PhieuMuon::docFile(istream &is)
{
    string tam;
    getline(is, maPhieu, '|');
    getline(is, maDocGia, '|');
    getline(is, maBanSao, '|');
    getline(is, maNhanVien, '|');
    getline(is, ngayMuon, '|');
    getline(is, hanTra, '|');
    getline(is, ngayTraThucTe, '|');
    getline(is, trangThai, '|');
    getline(is, tam, '|');
    phiMuon = stod(tam);
    getline(is, tam);
    tienPhat = stod(tam);
}
