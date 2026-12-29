#include "ThuVien.h"
#include "KiemTra.h"
#include <fstream>
#include <sstream>

ThuVien::ThuVien() {}

ThuVien::~ThuVien()
{
    for (int i = 0; i < (int)dsTaiLieu.size(); i++)
        delete dsTaiLieu[i];
    for (int i = 0; i < (int)dsBanSaoTaiLieu.size(); i++)
        delete dsBanSaoTaiLieu[i];
    for (int i = 0; i < (int)dsDocGia.size(); i++)
        delete dsDocGia[i];
    for (int i = 0; i < (int)dsNhanVien.size(); i++)
        delete dsNhanVien[i];
    for (int i = 0; i < (int)dsPhieuMuon.size(); i++)
        delete dsPhieuMuon[i];
}

// --- TIM KIEM ---
TaiLieu *ThuVien::timTheoMa(string ma) const
{
    for (int i = 0; i < (int)dsTaiLieu.size(); i++)
    {
        if (dsTaiLieu[i]->getMa() == ma)
            return dsTaiLieu[i];
    }
    return nullptr;
}

vector<TaiLieu *> ThuVien::timTheoTen(string tuKhoa) const
{
    vector<TaiLieu *> kq;
    for (int i = 0; i < (int)dsTaiLieu.size(); i++)
    {
        if (dsTaiLieu[i]->getTen().find(tuKhoa) != string::npos)
        {
            kq.push_back(dsTaiLieu[i]);
        }
    }
    return kq;
}

BanSaoTaiLieu *ThuVien::timBanSao(string maBS) const
{
    for (int i = 0; i < (int)dsBanSaoTaiLieu.size(); i++)
    {
        if (dsBanSaoTaiLieu[i]->getMa() == maBS)
            return dsBanSaoTaiLieu[i];
    }
    return nullptr;
}

DocGia *ThuVien::timDocGia(string maDG) const
{
    for (int i = 0; i < (int)dsDocGia.size(); i++)
    {
        if (dsDocGia[i]->getMa() == maDG)
            return dsDocGia[i];
    }
    return nullptr;
}

NhanVien *ThuVien::timNhanVien(string maNV) const
{
    for (int i = 0; i < (int)dsNhanVien.size(); i++)
    {
        if (dsNhanVien[i]->getMa() == maNV)
            return dsNhanVien[i];
    }
    return nullptr;
}

PhieuMuon *ThuVien::timPhieuMuon(string maPM) const
{
    for (int i = 0; i < (int)dsPhieuMuon.size(); i++)
    {
        if (dsPhieuMuon[i]->getMa() == maPM)
            return dsPhieuMuon[i];
    }
    return nullptr;
}

// --- QUAN LY TAI LIEU, BAN SAO, NGUOI DUNG ---
bool ThuVien::themTaiLieu(TaiLieu *tl)
{
    if (timTheoMa(tl->getMa()) != nullptr)
    {
        cout << "Loi: Trung ma tai lieu!" << endl;
        delete tl;
        return false;
    }
    dsTaiLieu.push_back(tl);
    return true;
}

bool ThuVien::suaTaiLieu(string ma, TaiLieu *tlMoi)
{
    for (int i = 0; i < (int)dsTaiLieu.size(); i++)
    {
        if (dsTaiLieu[i]->getMa() == ma)
        {
            tlMoi->setMa(ma);
            tlMoi->setSoLanMuon(dsTaiLieu[i]->getSoLanMuon());
            delete dsTaiLieu[i];
            dsTaiLieu[i] = tlMoi;
            return true;
        }
    }
    delete tlMoi;
    return false;
}

bool ThuVien::xoaTaiLieu(string ma)
{
    if (timTheoMa(ma) == nullptr)
    {
        cout << "Khong tim thay ma tai lieu!" << endl;
        return false;
    }
    for (int i = 0; i < (int)dsBanSaoTaiLieu.size(); i++)
    {
        if (dsBanSaoTaiLieu[i]->getMaTaiLieu() == ma)
        {
            if (dsBanSaoTaiLieu[i]->getTrangThai() == "DangMuon")
            {
                cout << "Loi: Dang co ban sao duoc muon, khong the xoa!" << endl;
                return false;
            }
            for (int j = 0; j < (int)dsPhieuMuon.size(); j++)
            {
                if (dsPhieuMuon[j]->getMaBanSao() == dsBanSaoTaiLieu[i]->getMa())
                {
                    cout << "Loi: Dau sach da co lich su muon tra, khong the xoa!" << endl;
                    return false;
                }
            }
        }
    }
    for (int i = (int)dsBanSaoTaiLieu.size() - 1; i >= 0; i--)
    {
        if (dsBanSaoTaiLieu[i]->getMaTaiLieu() == ma)
        {
            delete dsBanSaoTaiLieu[i];
            dsBanSaoTaiLieu.erase(dsBanSaoTaiLieu.begin() + i);
        }
    }
    for (int i = 0; i < (int)dsTaiLieu.size(); i++)
    {
        if (dsTaiLieu[i]->getMa() == ma)
        {
            delete dsTaiLieu[i];
            dsTaiLieu.erase(dsTaiLieu.begin() + i);
            break;
        }
    }
    return true;
}

bool ThuVien::themBanSao(BanSaoTaiLieu *bs)
{
    if (timTheoMa(bs->getMaTaiLieu()) == nullptr)
    {
        cout << "Loi: Ma tai lieu goc khong ton tai!" << endl;
        delete bs;
        return false;
    }
    if (timBanSao(bs->getMa()) != nullptr)
    {
        cout << "Loi: Trung ma ban sao!" << endl;
        delete bs;
        return false;
    }
    dsBanSaoTaiLieu.push_back(bs);
    return true;
}

bool ThuVien::capNhatTinhTrangBanSao(string maBS, string tinhTrangMoi)
{
    BanSaoTaiLieu *bs = timBanSao(maBS);
    if (bs == nullptr)
    {
        cout << "Loi: Khong tim thay ban sao!" << endl;
        return false;
    }
    bs->setTinhTrang(tinhTrangMoi);
    cout << "Da cap nhat tinh trang ban sao " << maBS << " thanh " << tinhTrangMoi << "!" << endl;
    return true;
}

bool ThuVien::themDocGia(DocGia *dg)
{
    if (timDocGia(dg->getMa()) != nullptr)
    {
        cout << "Loi: Trung ma doc gia!" << endl;
        delete dg;
        return false;
    }
    dsDocGia.push_back(dg);
    return true;
}

bool ThuVien::themNhanVien(NhanVien *nv)
{
    if (timNhanVien(nv->getMa()) != nullptr)
    {
        cout << "Loi: Trung ma nhan vien!" << endl;
        delete nv;
        return false;
    }
    dsNhanVien.push_back(nv);
    return true;
}

// --- NGHIEP VU MUON / TRA / BAO MAT ---
int ThuVien::soSachDangMuon(string maDG) const
{
    int dem = 0;
    for (int i = 0; i < (int)dsPhieuMuon.size(); i++)
    {
        if (dsPhieuMuon[i]->dangMuon() && dsPhieuMuon[i]->getMaDocGia() == maDG)
        {
            dem++;
        }
    }
    return dem;
}

bool ThuVien::daMuonTaiLieu(string maDG, string maTL) const
{
    for (int i = 0; i < (int)dsPhieuMuon.size(); i++)
    {
        if (dsPhieuMuon[i]->dangMuon() && dsPhieuMuon[i]->getMaDocGia() == maDG)
        {
            BanSaoTaiLieu *bs = timBanSao(dsPhieuMuon[i]->getMaBanSao());
            if (bs != nullptr && bs->getMaTaiLieu() == maTL)
                return true;
        }
    }
    return false;
}

bool ThuVien::coSachQuaHan(string maDG, string ngayHienTai) const
{
    for (int i = 0; i < (int)dsPhieuMuon.size(); i++)
    {
        if (dsPhieuMuon[i]->dangMuon() &&
            dsPhieuMuon[i]->getMaDocGia() == maDG &&
            dsPhieuMuon[i]->tinhSoNgayQuaHan(ngayHienTai) > 0)
        {
            return true;
        }
    }
    return false;
}

bool ThuVien::muonSach(string maDG, string maBS, string maNV, string ngayMuon, string hanTra)
{
    if (!kiemTraNgayHopLe(ngayMuon) || !kiemTraNgayHopLe(hanTra))
    {
        cout << "Loi: Ngay muon hoac han tra khong hop le!" << endl;
        return false;
    }
    if (doiNgayRaSo(hanTra) < doiNgayRaSo(ngayMuon))
    {
        cout << "Loi: Han tra khong duoc truoc ngay muon!" << endl;
        return false;
    }

    DocGia *dg = timDocGia(maDG);
    BanSaoTaiLieu *bs = timBanSao(maBS);
    if (dg == nullptr)
    {
        cout << "Loi: Khong co doc gia nay!" << endl;
        return false;
    }
    if (bs == nullptr)
    {
        cout << "Loi: Khong co ban sao nay!" << endl;
        return false;
    }
    if (timNhanVien(maNV) == nullptr)
    {
        cout << "Loi: Khong co nhan vien nay!" << endl;
        return false;
    }
    if (!bs->coSan())
    {
        cout << "Loi: Ban sao hien khong co san!" << endl;
        return false;
    }
    if (bs->getTinhTrang() == "HuHong")
    {
        cout << "Loi: Ban sao nay bi hu hong, khong the cho muon!" << endl;
        return false;
    }
    if (!dg->coTheMuonThem(soSachDangMuon(maDG)))
    {
        cout << "Loi: Doc gia da muon du 5 cuon hoac dang no tien phat!" << endl;
        return false;
    }
    if (coSachQuaHan(maDG, ngayMuon))
    {
        cout << "Loi: Doc gia dang giu sach qua han, vui long tra sach truoc khi muon them!" << endl;
        return false;
    }
    if (daMuonTaiLieu(maDG, bs->getMaTaiLieu()))
    {
        cout << "Loi: Doc gia dang muon 1 ban khac cua dau sach nay roi!" << endl;
        return false;
    }

    TaiLieu *tl = timTheoMa(bs->getMaTaiLieu());
    int soThuTu = 1;
    while (timPhieuMuon("PM" + to_string(soThuTu)) != nullptr)
        soThuTu++;
    string maPM = "PM" + to_string(soThuTu);
    dsPhieuMuon.push_back(new PhieuMuon(maPM, maDG, maBS, maNV, ngayMuon, hanTra));

    bs->capNhatTrangThai("DangMuon");
    if (tl != nullptr)
        tl->tangSoLanMuon();
    cout << "Muon sach thanh cong! Ma phieu: " << maPM << endl;
    return true;
}

bool ThuVien::traSach(string maPhieu, string ngayTra, bool biHuHong)
{
    if (!kiemTraNgayHopLe(ngayTra))
    {
        cout << "Loi: Ngay tra khong hop le!" << endl;
        return false;
    }

    PhieuMuon *pm = timPhieuMuon(maPhieu);
    if (pm == nullptr || !pm->dangMuon())
    {
        cout << "Loi: Khong tim thay phieu dang muon!" << endl;
        return false;
    }
    if (doiNgayRaSo(ngayTra) < doiNgayRaSo(pm->getNgayMuon()))
    {
        cout << "Loi: Ngay tra khong duoc truoc ngay muon (" << pm->getNgayMuon() << ")!" << endl;
        return false;
    }

    BanSaoTaiLieu *bs = timBanSao(pm->getMaBanSao());
    TaiLieu *tl = (bs != nullptr) ? timTheoMa(bs->getMaTaiLieu()) : nullptr;
    DocGia *dg = timDocGia(pm->getMaDocGia());
    if (tl == nullptr || dg == nullptr)
    {
        cout << "Loi: Du lieu phieu khong khop!" << endl;
        return false;
    }

    int soNgay = pm->tinhSoNgayMuon(ngayTra);
    double phi = tl->tinhPhiMuon(soNgay);
    double phat = pm->tinhTienPhat(ngayTra);

    pm->xacNhanTraSach(ngayTra, phi);
    if (phat > 0)
        dg->themTienPhat(phat);

    bs->capNhatTrangThai("CoSan");
    if (biHuHong)
    {
        bs->setTinhTrang("HuHong");
        cout << "Luu y: Da cap nhat tinh trang ban sao " << bs->getMa() << " thanh HuHong!" << endl;
    }

    cout << "Tra sach thanh cong! Phi muon (thu tai quay): " << (long long)phi
         << " VND | Tien phat tre han (ghi no): " << (long long)phat << " VND" << endl;
    return true;
}

bool ThuVien::baoMatBanSao(string maBS, string ngayBao)
{
    if (!kiemTraNgayHopLe(ngayBao))
    {
        cout << "Loi: Ngay bao mat khong hop le!" << endl;
        return false;
    }

    BanSaoTaiLieu *bs = timBanSao(maBS);
    if (bs == nullptr || bs->getTrangThai() == "DaMat")
    {
        cout << "Loi: Khong co ban sao hoac da bao mat truoc do!" << endl;
        return false;
    }

    TaiLieu *tl = timTheoMa(bs->getMaTaiLieu());
    double giaSach = (tl != nullptr) ? tl->getGia() : 100000;

    for (int i = 0; i < (int)dsPhieuMuon.size(); i++)
    {
        if (dsPhieuMuon[i]->dangMuon() && dsPhieuMuon[i]->getMaBanSao() == maBS)
        {
            if (doiNgayRaSo(ngayBao) < doiNgayRaSo(dsPhieuMuon[i]->getNgayMuon()))
            {
                cout << "Loi: Ngay bao mat khong duoc truoc ngay muon ("
                     << dsPhieuMuon[i]->getNgayMuon() << ")!" << endl;
                return false;
            }
            DocGia *dg = timDocGia(dsPhieuMuon[i]->getMaDocGia());
            int soNgay = dsPhieuMuon[i]->tinhSoNgayMuon(ngayBao);
            double phi = (tl != nullptr) ? tl->tinhPhiMuon(soNgay) : 0;
            double phat = dsPhieuMuon[i]->xuLyMatSach(ngayBao, giaSach, phi);

            if (dg != nullptr)
            {
                dg->themTienPhat(phat);
                cout << "Truy vet: Doc gia " << dg->getHoTen() << " (" << dg->getMa()
                     << ") lam mat cuon " << maBS << "!" << endl;
                cout << "Phi muon (thu tai quay): " << (long long)phi
                     << " VND | Tien phat + den bu (ghi no): " << (long long)phat << " VND" << endl;
            }
            break;
        }
    }

    bs->baoMat();
    cout << "Da cap nhat trang thai DaMat cho ban sao " << maBS << "." << endl;
    return true;
}

bool ThuVien::thuTienPhat(string maDG, double soTien)
{
    DocGia *dg = timDocGia(maDG);
    if (dg == nullptr)
    {
        cout << "Khong tim thay doc gia!" << endl;
        return false;
    }
    if (dg->getTienPhatNo() == 0)
    {
        cout << "Doc gia nay khong no tien phat!" << endl;
        return false;
    }
    if (soTien <= 0)
    {
        cout << "So tien phai > 0!" << endl;
        return false;
    }

    double noHienTai = dg->getTienPhatNo();
    if (soTien > noHienTai)
    {
        dg->dongTienPhat(noHienTai);
        cout << "Da thu du " << (long long)noHienTai
             << " VND! Tien thoi lai cho khach: " << (long long)(soTien - noHienTai) << " VND" << endl;
    }
    else
    {
        dg->dongTienPhat(soTien);
        cout << "Thu tien thanh cong! No con lai: " << (long long)dg->getTienPhatNo() << " VND" << endl;
    }
    return true;
}

// --- THONG KE, LOC, SAP XEP ---
double ThuVien::tongGiaTriKho() const
{
    double tong = 0;
    for (int i = 0; i < (int)dsBanSaoTaiLieu.size(); i++)
    {
        if (dsBanSaoTaiLieu[i]->getTrangThai() != "DaMat")
        {
            TaiLieu *tl = timTheoMa(dsBanSaoTaiLieu[i]->getMaTaiLieu());
            if (tl != nullptr)
                tong += tl->getGia();
        }
    }
    return tong;
}

void ThuVien::thongKe(ostream &os) const
{
    int dangMuon = 0, daMat = 0;
    for (int i = 0; i < (int)dsBanSaoTaiLieu.size(); i++)
    {
        if (dsBanSaoTaiLieu[i]->getTrangThai() == "DangMuon")
            dangMuon++;
        if (dsBanSaoTaiLieu[i]->getTrangThai() == "DaMat")
            daMat++;
    }

    // Giu nguyen kieu tim 1 con tro top (chua xu ly dong hang) de lam de van dap
    TaiLieu *top = nullptr;
    for (int i = 0; i < (int)dsTaiLieu.size(); i++)
    {
        if (top == nullptr || dsTaiLieu[i]->getSoLanMuon() > top->getSoLanMuon())
        {
            top = dsTaiLieu[i];
        }
    }

    os << "\n===== THONG KE THU VIEN =====" << endl;
    os << "So dau sach     : " << dsTaiLieu.size() << endl;
    os << "So ban sao      : " << dsBanSaoTaiLieu.size()
       << " (Dang muon: " << dangMuon << ", Da mat: " << daMat << ")" << endl;
    os << "So doc gia      : " << dsDocGia.size() << endl;
    os << "Tong gia tri kho: " << (long long)tongGiaTriKho() << " VND" << endl;
    if (top != nullptr && top->getSoLanMuon() > 0)
    {
        os << "Muon nhieu nhat : " << top->getTen() << endl;
    }
}

void ThuVien::locTheoTheLoai(string theLoai) const
{
    cout << "\n--- Tai lieu the loai: " << theLoai << " ---" << endl;
    bool thay = false;
    for (int i = 0; i < (int)dsTaiLieu.size(); i++)
    {
        if (dsTaiLieu[i]->getTheLoai() == theLoai)
        {
            cout << *dsTaiLieu[i];
            thay = true;
        }
    }
    if (!thay)
        cout << "Khong co tai lieu nao!" << endl;
}

void ThuVien::sapXepTheoGia()
{
    for (int i = 0; i < (int)dsTaiLieu.size() - 1; i++)
    {
        for (int j = i + 1; j < (int)dsTaiLieu.size(); j++)
        {
            if (*dsTaiLieu[j] < *dsTaiLieu[i])
            {
                TaiLieu *tam = dsTaiLieu[i];
                dsTaiLieu[i] = dsTaiLieu[j];
                dsTaiLieu[j] = tam;
            }
        }
    }
    cout << "Da sap xep tai lieu tang dan theo gia!" << endl;
}

// --- HIEN THI & DOC / GHI FILE ---
void ThuVien::hienThiTatCa() const
{
    cout << "\n--- DANH SACH DAU SACH ---" << endl;
    for (int i = 0; i < (int)dsTaiLieu.size(); i++)
        cout << *dsTaiLieu[i];

    cout << "\n--- DANH SACH BAN SAO ---" << endl;
    for (int i = 0; i < (int)dsBanSaoTaiLieu.size(); i++)
        dsBanSaoTaiLieu[i]->hienThi(cout);

    cout << "\n--- DANH SACH DOC GIA ---" << endl;
    for (int i = 0; i < (int)dsDocGia.size(); i++)
        dsDocGia[i]->hienThi(cout);

    cout << "\n--- DANH SACH NHAN VIEN ---" << endl;
    for (int i = 0; i < (int)dsNhanVien.size(); i++)
        dsNhanVien[i]->hienThi(cout);

    cout << "\n--- DANH SACH PHIEU MUON ---" << endl;
    for (int i = 0; i < (int)dsPhieuMuon.size(); i++)
        dsPhieuMuon[i]->hienThi(cout);
}

void ThuVien::ghiFile() const
{
    ofstream f1("tailieu.txt");
    for (int i = 0; i < (int)dsTaiLieu.size(); i++)
        dsTaiLieu[i]->ghiFile(f1);
    f1.close();

    ofstream f2("bansao.txt");
    for (int i = 0; i < (int)dsBanSaoTaiLieu.size(); i++)
        dsBanSaoTaiLieu[i]->ghiFile(f2);
    f2.close();

    ofstream f3("docgia.txt");
    for (int i = 0; i < (int)dsDocGia.size(); i++)
        dsDocGia[i]->ghiFile(f3);
    f3.close();

    ofstream f4("nhanvien.txt");
    for (int i = 0; i < (int)dsNhanVien.size(); i++)
        dsNhanVien[i]->ghiFile(f4);
    f4.close();

    ofstream f5("phieumuon.txt");
    for (int i = 0; i < (int)dsPhieuMuon.size(); i++)
        dsPhieuMuon[i]->ghiFile(f5);
    f5.close();
}

void ThuVien::docFile()
{
    string dong;

    ifstream f1("tailieu.txt");
    while (getline(f1, dong))
    {
        if (!dong.empty() && dong.back() == '\r')
            dong.pop_back();
        if (dong == "")
            continue;
        stringstream ss(dong);
        string loai;
        getline(ss, loai, '|');
        TaiLieu *tl = nullptr;
        if (loai == "GiaoTrinh")
            tl = new GiaoTrinh();
        else if (loai == "SachThamKhao")
            tl = new SachThamKhao();
        else if (loai == "TapChi")
            tl = new TapChiChuyenNganh();
        if (tl != nullptr)
        {
            tl->docFile(ss);
            dsTaiLieu.push_back(tl);
        }
    }
    f1.close();

    ifstream f2("bansao.txt");
    while (getline(f2, dong))
    {
        if (!dong.empty() && dong.back() == '\r')
            dong.pop_back();
        if (dong == "")
            continue;
        stringstream ss(dong);
        BanSaoTaiLieu *bs = new BanSaoTaiLieu();
        bs->docFile(ss);
        dsBanSaoTaiLieu.push_back(bs);
    }
    f2.close();

    ifstream f3("docgia.txt");
    while (getline(f3, dong))
    {
        if (!dong.empty() && dong.back() == '\r')
            dong.pop_back();
        if (dong == "")
            continue;
        stringstream ss(dong);
        DocGia *dg = new DocGia();
        dg->docFile(ss);
        dsDocGia.push_back(dg);
    }
    f3.close();

    ifstream f4("nhanvien.txt");
    while (getline(f4, dong))
    {
        if (!dong.empty() && dong.back() == '\r')
            dong.pop_back();
        if (dong == "")
            continue;
        stringstream ss(dong);
        NhanVien *nv = new NhanVien();
        nv->docFile(ss);
        dsNhanVien.push_back(nv);
    }
    f4.close();

    ifstream f5("phieumuon.txt");
    while (getline(f5, dong))
    {
        if (!dong.empty() && dong.back() == '\r')
            dong.pop_back();
        if (dong == "")
            continue;
        stringstream ss(dong);
        PhieuMuon *pm = new PhieuMuon();
        pm->docFile(ss);
        dsPhieuMuon.push_back(pm);
    }
    f5.close();
}
