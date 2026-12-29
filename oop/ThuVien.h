#ifndef THUVIEN_H
#define THUVIEN_H

#include <vector>
#include "TaiLieu.h"
#include "GiaoTrinh.h"
#include "SachThamKhao.h"
#include "TapChiChuyenNganh.h"
#include "BanSaoTaiLieu.h"
#include "DocGia.h"
#include "NhanVien.h"
#include "PhieuMuon.h"

class ThuVien {
private:
    vector<TaiLieu*> dsTaiLieu;
    vector<BanSaoTaiLieu*> dsBanSaoTaiLieu;
    vector<DocGia*> dsDocGia;
    vector<NhanVien*> dsNhanVien;
    vector<PhieuMuon*> dsPhieuMuon;

public:
    ThuVien();
    ~ThuVien();

    // Tim kiem
    TaiLieu* timTheoMa(string ma) const;
    vector<TaiLieu*> timTheoTen(string tuKhoa) const;
    BanSaoTaiLieu* timBanSao(string maBS) const;
    DocGia* timDocGia(string maDG) const;
    NhanVien* timNhanVien(string maNV) const;
    PhieuMuon* timPhieuMuon(string maPM) const;

    // Quan ly Tai lieu, Ban sao, Nguoi dung
    bool themTaiLieu(TaiLieu* tl);
    bool suaTaiLieu(string ma, TaiLieu* tlMoi);
    bool xoaTaiLieu(string ma);
    bool themBanSao(BanSaoTaiLieu* bs);
    bool capNhatTinhTrangBanSao(string maBS, string tinhTrangMoi);
    bool themDocGia(DocGia* dg);
    bool themNhanVien(NhanVien* nv);

    // Nghiep vu thuc te
    int soSachDangMuon(string maDG) const;
    bool daMuonTaiLieu(string maDG, string maTL) const;
    bool coSachQuaHan(string maDG, string ngayHienTai) const;
    bool muonSach(string maDG, string maBS, string maNV, string ngayMuon, string hanTra);
    bool traSach(string maPhieu, string ngayTra, bool biHuHong);
    bool baoMatBanSao(string maBS, string ngayBao);
    bool thuTienPhat(string maDG, double soTien);

    // Thong ke, loc, sap xep
    double tongGiaTriKho() const;
    void thongKe(ostream& os) const;
    void locTheoTheLoai(string theLoai) const;
    void sapXepTheoGia();

    // Hien thi & File
    void hienThiTatCa() const;
    void ghiFile() const;
    void docFile();
};

#endif
