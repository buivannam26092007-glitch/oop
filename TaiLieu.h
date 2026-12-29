#ifndef TAILIEU_H
#define TAILIEU_H

#include <iostream>
#include <string>
using namespace std;

class TaiLieu {
protected:
    string maTaiLieu;
    string tenTaiLieu;
    string tacGia;
    string theLoai;
    int namXuatBan;
    double gia;
    int soLanMuon;

public:
    TaiLieu();
    TaiLieu(string ma, string ten, string tg, string tl, int nam, double g, int slm = 0);
    virtual ~TaiLieu();

    // Ham thuan ao -> TaiLieu la lop truu tuong (Abstract)
    virtual double tinhPhiMuon(int soNgay) const = 0;
    virtual string getLoai() const = 0;

    // Ham ao -> Da hinh
    virtual void nhap(istream& is);
    virtual void hienThi(ostream& os) const;
    virtual void ghiFile(ostream& os) const;
    virtual void docFile(istream& is);

    // Nap chong toan tu
    bool operator==(const TaiLieu& other) const;
    bool operator<(const TaiLieu& other) const;
    friend ostream& operator<<(ostream& os, const TaiLieu& tl);

    string getMa() const;
    string getTen() const;
    string getTheLoai() const;
    double getGia() const;
    int getSoLanMuon() const;

    void setMa(string ma);
    void setSoLanMuon(int slm);
    void tangSoLanMuon();
};

#endif
