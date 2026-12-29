#ifndef HOTRO_H
#define HOTRO_H

#include <iostream>
#include <string>
using namespace std;

// Cac ham ho tro nhap lieu an toan va tinh ngay chinh xac
string nhapChuoi(istream &is, string loiNhac);
int nhapSoNguyen(istream &is, string loiNhac, int minVal, int maxVal);
double nhapSoTien(istream &is, string loiNhac);

bool laNamNhuan(int nam);
int soNgayTrongThang(int thang, int nam);
bool kiemTraNgayHopLe(string s);
long doiNgayRaSo(string s);
string nhapNgay(istream &is, string loiNhac);

#endif
