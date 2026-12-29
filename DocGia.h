#ifndef DOCGIA_H
#define DOCGIA_H

#include "NguoiDung.h"

class DocGia : public NguoiDung {
private:
    double tienPhatNo;
    static const int MAX_MUON = 5;

public:
    DocGia();
    DocGia(string m, string ten, string s, string em, double no = 0);

    void hienThi(ostream& os) const override;
    string getVaiTro() const override;

    bool coTheMuonThem(int soSachDangMuon) const;
    void themTienPhat(double soTien);
    void dongTienPhat(double soTien);
    double getTienPhatNo() const;

    void ghiFile(ostream& os) const override;
    void docFile(istream& is) override;
};

#endif
