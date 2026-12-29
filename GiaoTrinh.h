#ifndef GIAOTRINH_H
#define GIAOTRINH_H

#include "TaiLieu.h"

class GiaoTrinh : public TaiLieu {
private:
    string monHoc;
    int lanTaiBan;

public:
    GiaoTrinh();
    GiaoTrinh(string ma, string ten, string tg, string tl, int nam, double g,
              string mh, int ltb, int slm = 0);

    double tinhPhiMuon(int soNgay) const override;
    string getLoai() const override;
    void nhap(istream& is) override;
    void hienThi(ostream& os) const override;
    void ghiFile(ostream& os) const override;
    void docFile(istream& is) override;
};

#endif
