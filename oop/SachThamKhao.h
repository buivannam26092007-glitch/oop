#ifndef SACHTHAMKHAO_H
#define SACHTHAMKHAO_H

#include "TaiLieu.h"

class SachThamKhao : public TaiLieu {
private:
    string linhVuc;
    string ngonNgu;

public:
    SachThamKhao();
    SachThamKhao(string ma, string ten, string tg, string tl, int nam, double g,
                 string lv, string nn, int slm = 0);

    double tinhPhiMuon(int soNgay) const override;
    string getLoai() const override;
    void nhap(istream& is) override;
    void hienThi(ostream& os) const override;
    void ghiFile(ostream& os) const override;
    void docFile(istream& is) override;
};

#endif
