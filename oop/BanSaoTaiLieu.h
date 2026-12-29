#ifndef BANSAOTAILIEU_H
#define BANSAOTAILIEU_H

#include <iostream>
#include <string>
using namespace std;

class BanSaoTaiLieu {
private:
    string maBanSao;
    string maTaiLieu;
    string trangThai; // CoSan, DangMuon, DaMat
    string tinhTrang; // Moi, Cu, HuHong
    string viTriKe;

public:
    BanSaoTaiLieu();
    BanSaoTaiLieu(string maBS, string maTL, string tt = "CoSan",
                  string tinhTr = "Moi", string ke = "Ke A1");

    string getMa() const;
    string getMaTaiLieu() const;
    string getTrangThai() const;
    string getTinhTrang() const;
    string getViTriKe() const;

    bool coSan() const;
    void capNhatTrangThai(string tt);
    void setTinhTrang(string tinhTr);
    void baoMat();

    void nhap(istream& is);
    void hienThi(ostream& os) const;
    void ghiFile(ostream& os) const;
    void docFile(istream& is);
};

#endif
