#ifndef TAPCHICHUYENNGANH_H
#define TAPCHICHUYENNGANH_H

#include "TaiLieu.h"

class TapChiChuyenNganh : public TaiLieu {
private:
    int soKy;
    int tapSo;
    string issn;
    string chuyenNganh;

public:
    TapChiChuyenNganh();
    TapChiChuyenNganh(string ma, string ten, string tg, string tl, int nam, double g,
                      int sk, int ts, string maIssn, string cn, int slm = 0);

    double tinhPhiMuon(int soNgay) const override;
    string getLoai() const override;
    void nhap(istream& is) override;
    void hienThi(ostream& os) const override;
    void ghiFile(ostream& os) const override;
    void docFile(istream& is) override;
};

#endif
