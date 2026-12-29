#ifndef PHIEUMUON_H
#define PHIEUMUON_H

#include <iostream>
#include <string>
using namespace std;

class PhieuMuon {
private:
    string maPhieu;
    string maDocGia;
    string maBanSao;
    string maNhanVien;
    string ngayMuon;
    string hanTra;
    string ngayTraThucTe;
    string trangThai; // DangMuon, DaTra, BaoMat
    double phiMuon;
    double tienPhat;

    static const double DON_GIA_PHAT;

public:
    PhieuMuon();
    PhieuMuon(string mp, string mdg, string mbs, string mnv, string nm, string ht);

    string getMa() const;
    string getMaDocGia() const;
    string getMaBanSao() const;
    string getNgayMuon() const;
    bool dangMuon() const;

    int tinhSoNgayMuon(string ngayKetThuc) const;
    int tinhSoNgayQuaHan(string ngayKetThuc) const;
    double tinhTienPhat(string ngayKetThuc) const;

    void xacNhanTraSach(string ngayTra, double phi);
    double xuLyMatSach(string ngayBao, double giaSach, double phi);

    void hienThi(ostream& os) const;
    void ghiFile(ostream& os) const;
    void docFile(istream& is);
};

#endif
