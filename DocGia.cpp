#include "DocGia.h"

DocGia::DocGia() : NguoiDung() {
    tienPhatNo = 0;
}

DocGia::DocGia(string m, string ten, string s, string em, double no)
    : NguoiDung(m, ten, s, em) {
    tienPhatNo = no;
}

void DocGia::hienThi(ostream& os) const {
    os << "[DocGia] Ma: " << ma << " | Ten: " << hoTen
       << " | SDT: " << sdt << " | Email: " << email
       << " | Tien no: " << (long long)tienPhatNo << " VND" << endl;
}

string DocGia::getVaiTro() const {
    return "DocGia";
}

bool DocGia::coTheMuonThem(int soSachDangMuon) const {
    return soSachDangMuon < MAX_MUON && tienPhatNo == 0;
}

void DocGia::themTienPhat(double soTien) {
    tienPhatNo += soTien;
}

void DocGia::dongTienPhat(double soTien) {
    tienPhatNo -= soTien;
    if (tienPhatNo < 0) tienPhatNo = 0;
}

double DocGia::getTienPhatNo() const {
    return tienPhatNo;
}

void DocGia::ghiFile(ostream& os) const {
    NguoiDung::ghiFile(os);
    os << "|" << (long long)tienPhatNo << endl;
}

void DocGia::docFile(istream& is) {
    NguoiDung::docFile(is);
    string tam;
    getline(is, tam);
    tienPhatNo = stod(tam);
}
