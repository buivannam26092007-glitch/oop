#include "KiemTra.h"
#include <cstdlib>

string nhapChuoi(istream& is, string loiNhac) {
    string s;
    while (true) {
        cout << loiNhac;
        if (!getline(is, s)) {
            cout << "\nHet du lieu nhap, thoat chuong trinh." << endl;
            exit(0);
        }
        if (!s.empty() && s.back() == '\r') s.pop_back();
        if (s.empty()) {
            cout << "Loi: Khong duoc de trong!" << endl;
            continue;
        }
        if (s.find('|') != string::npos) {
            cout << "Loi: Khong duoc chua ky tu '|'!" << endl;
            continue;
        }
        return s;
    }
}

int nhapSoNguyen(istream& is, string loiNhac, int minVal, int maxVal) {
    while (true) {
        string s = nhapChuoi(is, loiNhac);
        bool hopLe = (s.size() <= 9);
        for (int i = 0; i < (int)s.size(); i++) {
            if (s[i] < '0' || s[i] > '9') hopLe = false;
        }
        if (hopLe) {
            int x = stoi(s);
            if (x >= minVal && x <= maxVal) return x;
        }
        cout << "Loi: Vui long nhap so nguyen tu " << minVal << " den " << maxVal << "!" << endl;
    }
}

double nhapSoTien(istream& is, string loiNhac) {
    while (true) {
        string s = nhapChuoi(is, loiNhac);
        bool hopLe = (s.size() <= 12);
        for (int i = 0; i < (int)s.size(); i++) {
            if (s[i] < '0' || s[i] > '9') hopLe = false;
        }
        if (hopLe) return stod(s);
        cout << "Loi: Chi nhap chu so lien nhau, khong dung dau cham (VD: 50000)!" << endl;
    }
}

bool laNamNhuan(int nam) {
    return (nam % 4 == 0 && nam % 100 != 0) || (nam % 400 == 0);
}

int soNgayTrongThang(int thang, int nam) {
    int ngayThang[13] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (thang == 2 && laNamNhuan(nam)) return 29;
    return ngayThang[thang];
}

// Kiem tra dinh dang dd/mm/yyyy bang tay (khong goi stoi khi chuoi sai -> khong crash)
bool kiemTraNgayHopLe(string s) {
    int p1 = (int)s.find('/');
    if (p1 <= 0) return false;
    int p2 = (int)s.find('/', p1 + 1);
    if (p2 <= p1 + 1 || p2 >= (int)s.size() - 1) return false;
    if (s.find('/', p2 + 1) != string::npos) return false;

    string sd = s.substr(0, p1);
    string sm = s.substr(p1 + 1, p2 - p1 - 1);
    string sy = s.substr(p2 + 1);
    if (sd.size() > 2 || sm.size() > 2 || sy.size() != 4) return false;

    for (int i = 0; i < (int)sd.size(); i++) if (sd[i] < '0' || sd[i] > '9') return false;
    for (int i = 0; i < (int)sm.size(); i++) if (sm[i] < '0' || sm[i] > '9') return false;
    for (int i = 0; i < (int)sy.size(); i++) if (sy[i] < '0' || sy[i] > '9') return false;

    int d = stoi(sd);
    int m = stoi(sm);
    int y = stoi(sy);
    if (y < 1900 || y > 2100 || m < 1 || m > 12) return false;
    if (d < 1 || d > soNgayTrongThang(m, y)) return false;
    return true;
}

// Dem chinh xac so ngay ke tu 01/01/1900 (tinh dung thang 28/29/30/31 ngay va nam nhuan)
long doiNgayRaSo(string s) {
    if (!kiemTraNgayHopLe(s)) return -1;
    int p1 = (int)s.find('/');
    int p2 = (int)s.find('/', p1 + 1);
    int d = stoi(s.substr(0, p1));
    int m = stoi(s.substr(p1 + 1, p2 - p1 - 1));
    int y = stoi(s.substr(p2 + 1));

    long tong = 0;
    for (int nam = 1900; nam < y; nam++) {
        tong += laNamNhuan(nam) ? 366 : 365;
    }
    for (int thang = 1; thang < m; thang++) {
        tong += soNgayTrongThang(thang, y);
    }
    tong += d;
    return tong;
}

string nhapNgay(istream& is, string loiNhac) {
    while (true) {
        string s = nhapChuoi(is, loiNhac);
        if (kiemTraNgayHopLe(s)) return s;
        cout << "Loi: Ngay khong hop le! Nhap dung dinh dang dd/mm/yyyy (VD: 15/12/2026)." << endl;
    }
}
