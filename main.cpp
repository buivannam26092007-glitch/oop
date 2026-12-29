#include <iostream>
#include "ThuVien.h"
#include "KiemTra.h"
using namespace std;

int main()
{
    ThuVien tv;
    tv.docFile();

    int chon;
    do
    {
        cout << "\n========= QUAN LY THU VIEN =========" << endl;
        cout << "1. Xem tat ca du lieu" << endl;
        cout << "2. Them dau sach moi" << endl;
        cout << "3. Sua dau sach" << endl;
        cout << "4. Xoa dau sach" << endl;
        cout << "5. Tim dau sach theo ten" << endl;
        cout << "6. Them ban sao / Doi tinh trang ban sao" << endl;
        cout << "7. Them doc gia / nhan vien" << endl;
        cout << "8. Muon sach" << endl;
        cout << "9. Tra sach" << endl;
        cout << "10. Bao mat sach" << endl;
        cout << "11. Thu tien phat doc gia" << endl;
        cout << "12. Thong ke, sap xep & loc theo the loai" << endl;
        cout << "0. Luu file va thoat" << endl;
        chon = nhapSoNguyen(cin, "Chon chuc nang (0-12): ", 0, 12);

        if (chon == 1)
        {
            tv.hienThiTatCa();
        }
        else if (chon == 2)
        {
            int loai = nhapSoNguyen(cin, "Loai (1-GiaoTrinh, 2-SachThamKhao, 3-TapChi): ", 1, 3);
            TaiLieu *tl = nullptr;
            if (loai == 1)
                tl = new GiaoTrinh();
            else if (loai == 2)
                tl = new SachThamKhao();
            else
                tl = new TapChiChuyenNganh();
            tl->nhap(cin);
            if (tv.themTaiLieu(tl))
            {
                cout << "Them thanh cong!" << endl;
                tv.ghiFile();
            }
        }
        else if (chon == 3)
        {
            string ma = nhapChuoi(cin, "Nhap ma dau sach can sua: ");
            TaiLieu *cu = tv.timTheoMa(ma);
            if (cu == nullptr)
            {
                cout << "Khong tim thay ma tai lieu " << ma << "!" << endl;
            }
            else
            {
                cout << "Nhap thong tin moi cho [" << cu->getLoai() << "] (ma giu nguyen " << ma << "):" << endl;
                TaiLieu *moi = nullptr;
                if (cu->getLoai() == "GiaoTrinh")
                    moi = new GiaoTrinh();
                else if (cu->getLoai() == "SachThamKhao")
                    moi = new SachThamKhao();
                else
                    moi = new TapChiChuyenNganh();
                moi->nhap(cin);
                tv.suaTaiLieu(ma, moi);
                cout << "Sua thanh cong!" << endl;
                tv.ghiFile();
            }
        }
        else if (chon == 4)
        {
            string ma = nhapChuoi(cin, "Nhap ma dau sach can xoa: ");
            if (tv.xoaTaiLieu(ma))
            {
                cout << "Xoa thanh cong!" << endl;
                tv.ghiFile();
            }
        }
        else if (chon == 5)
        {
            string kw = nhapChuoi(cin, "Nhap tu khoa ten sach: ");
            vector<TaiLieu *> kq = tv.timTheoTen(kw);
            if (kq.empty())
                cout << "Khong tim thay!" << endl;
            for (int i = 0; i < (int)kq.size(); i++)
                cout << *kq[i];
        }
        else if (chon == 6)
        {
            int sub = nhapSoNguyen(cin, "1-Them ban sao moi | 2-Doi tinh trang ban sao: ", 1, 2);
            if (sub == 1)
            {
                BanSaoTaiLieu *bs = new BanSaoTaiLieu();
                bs->nhap(cin);
                if (tv.themBanSao(bs))
                {
                    cout << "Them ban sao thanh cong!" << endl;
                    tv.ghiFile();
                }
            }
            else
            {
                string mbs = nhapChuoi(cin, "Nhap ma ban sao: ");
                int tt = nhapSoNguyen(cin, "Tinh trang moi (1-Moi, 2-Cu, 3-HuHong): ", 1, 3);
                string sTT = (tt == 1) ? "Moi" : (tt == 2 ? "Cu" : "HuHong");
                if (tv.capNhatTinhTrangBanSao(mbs, sTT))
                    tv.ghiFile();
            }
        }
        else if (chon == 7)
        {
            int sub = nhapSoNguyen(cin, "1-Them doc gia | 2-Them nhan vien: ", 1, 2);
            if (sub == 1)
            {
                DocGia *dg = new DocGia();
                dg->nhap(cin);
                if (tv.themDocGia(dg))
                {
                    cout << "Them doc gia thanh cong!" << endl;
                    tv.ghiFile();
                }
            }
            else
            {
                NhanVien *nv = new NhanVien();
                nv->nhap(cin);
                if (tv.themNhanVien(nv))
                {
                    cout << "Them nhan vien thanh cong!" << endl;
                    tv.ghiFile();
                }
            }
        }
        else if (chon == 8)
        {
            string mdg = nhapChuoi(cin, "Ma doc gia (VD: DG01): ");
            string mbs = nhapChuoi(cin, "Ma ban sao (VD: GT01-03): ");
            string mnv = nhapChuoi(cin, "Ma nhan vien (VD: NV01): ");
            string nm = nhapNgay(cin, "Ngay muon (dd/mm/yyyy): ");
            string ht = nhapNgay(cin, "Han tra (dd/mm/yyyy): ");
            if (tv.muonSach(mdg, mbs, mnv, nm, ht))
                tv.ghiFile();
        }
        else if (chon == 9)
        {
            string mpm = nhapChuoi(cin, "Ma phieu muon (VD: PM1): ");
            string nt = nhapNgay(cin, "Ngay tra (dd/mm/yyyy): ");
            int hong = nhapSoNguyen(cin, "Sach co bi hu hong khong? (1-Co, 0-Khong): ", 0, 1);
            if (tv.traSach(mpm, nt, hong == 1))
                tv.ghiFile();
        }
        else if (chon == 10)
        {
            string mbs = nhapChuoi(cin, "Ma ban sao bi mat (VD: GT01-02): ");
            string nb = nhapNgay(cin, "Ngay bao mat (dd/mm/yyyy): ");
            if (tv.baoMatBanSao(mbs, nb))
                tv.ghiFile();
        }
        else if (chon == 11)
        {
            string mdg = nhapChuoi(cin, "Ma doc gia (VD: DG03): ");
            double tien = nhapSoTien(cin, "So tien nop (VD: 50000): ");
            if (tv.thuTienPhat(mdg, tien))
                tv.ghiFile();
        }
        else if (chon == 12)
        {
            tv.thongKe(cout);
            tv.sapXepTheoGia();
            string tl = nhapChuoi(cin, "Nhap the loai can loc (VD: CNTT): ");
            tv.locTheoTheLoai(tl);
        }
    } while (chon != 0);

    tv.ghiFile();
    cout << "Da luu du lieu va thoat!" << endl;
    return 0;
}
