#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define SO_BAN 10
#define SO_MON 10

typedef struct {
    int maMon;
    char tenMon[30];
    long gia;
    int daBan;
} Mon;

void xoaBoDem(void);
int docSoNguyen(void);
long docSoLong(void);
int laChuoiRong(const char chuoi[]);
void docChuoi(char chuoi[], int kichThuoc);

void khoiTaoDuLieu(Mon menu[], int *soMon, int order[][SO_MON]);
int timViTriMon(Mon menu[], int soMon, int maMon);
int laBanTrong(int order[][SO_MON], int chiSoBan);

void hienThiMenuChinh(void);
void hienThiThucDon(Mon menu[], int soMon);
void themMonMoi(Mon menu[], int *soMon);
void suaGiaMon(Mon menu[], int soMon);
void quanLyThucDon(Mon menu[], int *soMon);

void goiMonChoBan(int order[][SO_MON], Mon menu[], int soMon);
void xemOrderVaTamTinh(int order[][SO_MON], Mon menu[], int soMon);
long thanhToan(int order[][SO_MON], int ban, Mon menu[], int soMon, long *doanhThu);
void hienThiTrangThaiBan(int order[][SO_MON]);
void thongKeCuoiNgay(Mon menu[], int soMon, long doanhThu, int soHoaDon);

int main(void) {
    Mon menu[SO_MON];
    int order[SO_BAN][SO_MON];
    int soMon;
    long doanhThu;
    int soHoaDon;
    int luaChon;
    int soBan;
    long tienThanhToan;

    soMon = 0;
    doanhThu = 0;
    soHoaDon = 0;
    khoiTaoDuLieu(menu, &soMon, order);

    do {
        hienThiMenuChinh();
        printf("Chon chuc nang (0 - 6): ");
        luaChon = docSoNguyen();

        switch (luaChon) {
            case 1:
                quanLyThucDon(menu, &soMon);
                break;
            case 2:
                goiMonChoBan(order, menu, soMon);
                break;
            case 3:
                xemOrderVaTamTinh(order, menu, soMon);
                break;
            case 4:
                printf("\nNhap so ban can thanh toan (1 - %d): ", SO_BAN);
                soBan = docSoNguyen();
                tienThanhToan = thanhToan(order, soBan, menu, soMon, &doanhThu);
                if (tienThanhToan > 0) {
                    soHoaDon++;
                }
                break;
            case 5:
                hienThiTrangThaiBan(order);
                break;
            case 6:
                thongKeCuoiNgay(menu, soMon, doanhThu, soHoaDon);
                break;
            case 0:
                printf("\nCam on ban da su dung chuong trinh quan ly quan ca phe Goc Pho!\n");
                break;
            default:
                printf("\nLua chon khong hop le! Vui long chon tu 0 den 6.\n");
                break;
        }
    } while (luaChon != 0);

    return 0;
}

void xoaBoDem(void) {
    int kyTu;
    while ((kyTu = getchar()) != '\n' && kyTu != EOF) {
    }
}

int docSoNguyen(void) {
    int giaTri;
    int ketQua;
    while (1) {
        ketQua = scanf("%d", &giaTri);
        if (ketQua == EOF) {
            return 0;
        }
        xoaBoDem();
        if (ketQua == 1) {
            return giaTri;
        }
        printf("Du lieu khong hop le! Vui long nhap so nguyen: ");
    }
}

long docSoLong(void) {
    long giaTri;
    int ketQua;
    while (1) {
        ketQua = scanf("%ld", &giaTri);
        if (ketQua == EOF) {
            return 0;
        }
        xoaBoDem();
        if (ketQua == 1) {
            return giaTri;
        }
        printf("Du lieu khong hop le! Vui long nhap so hop le: ");
    }
}

int laChuoiRong(const char chuoi[]) {
    int i;
    for (i = 0; chuoi[i] != '\0'; i++) {
        if (chuoi[i] != ' ' && chuoi[i] != '\t') {
            return 0;
        }
    }
    return 1;
}

void docChuoi(char chuoi[], int kichThuoc) {
    char *viTriXuongDong;
    while (1) {
        if (fgets(chuoi, kichThuoc, stdin) == NULL) {
            chuoi[0] = '\0';
            return;
        }
        viTriXuongDong = strchr(chuoi, '\n');
        if (viTriXuongDong != NULL) {
            *viTriXuongDong = '\0';
        } else {
            xoaBoDem();
        }
        if (!laChuoiRong(chuoi)) {
            return;
        }
        printf("Khong duoc de trong! Vui long nhap lai: ");
    }
}

void khoiTaoDuLieu(Mon menu[], int *soMon, int order[][SO_MON]) {
    int i;
    int j;
    Mon danhSachMau[6] = {
        {1, "Ca phe den", 20000L, 0},
        {2, "Ca phe sua", 25000L, 0},
        {3, "Bac xiu", 30000L, 0},
        {4, "Tra dao", 45000L, 0},
        {5, "Sinh to", 40000L, 0},
        {6, "Nuoc cam", 35000L, 0}
    };

    *soMon = 6;
    for (i = 0; i < *soMon; i++) {
        menu[i] = danhSachMau[i];
    }

    for (i = 0; i < SO_BAN; i++) {
        for (j = 0; j < SO_MON; j++) {
            order[i][j] = 0;
        }
    }
}

int timViTriMon(Mon menu[], int soMon, int maMon) {
    int i;
    for (i = 0; i < soMon; i++) {
        if (menu[i].maMon == maMon) {
            return i;
        }
    }
    return -1;
}

int laBanTrong(int order[][SO_MON], int chiSoBan) {
    int i;
    for (i = 0; i < SO_MON; i++) {
        if (order[chiSoBan][i] > 0) {
            return 0;
        }
    }
    return 1;
}

void hienThiMenuChinh(void) {
    printf("\n======================================================\n");
    printf("       QUAN LY GOI MON QUAN CA PHE GOC PHO\n");
    printf("======================================================\n");
    printf("  1. Quan ly thuc don\n");
    printf("  2. Goi mon cho ban\n");
    printf("  3. Xem order va tam tinh\n");
    printf("  4. Thanh toan\n");
    printf("  5. Hien thi trang thai %d ban\n", SO_BAN);
    printf("  6. Thong ke cuoi ngay\n");
    printf("  0. Thoat\n");
    printf("======================================================\n");
}

void hienThiThucDon(Mon menu[], int soMon) {
    int i;
    printf("\n                         THUC DON QUAN CA PHE GOC PHO\n");
    printf("+--------+--------------------------------+---------------+----------+\n");
    printf("| %-6s | %-30s | %13s | %8s |\n", "Ma mon", "Ten mon", "Don gia (VND)", "Da ban");
    printf("+--------+--------------------------------+---------------+----------+\n");
    for (i = 0; i < soMon; i++) {
        printf("| %-6d | %-30s | %13ld | %8d |\n",
               menu[i].maMon, menu[i].tenMon, menu[i].gia, menu[i].daBan);
    }
    printf("+--------+--------------------------------+---------------+----------+\n");
}

void themMonMoi(Mon menu[], int *soMon) {
    Mon monMoi;
    if (*soMon >= SO_MON) {
        printf("Thuc don da day (toi da %d mon)! Khong the them mon moi.\n", SO_MON);
        return;
    }

    monMoi.maMon = *soMon + 1;
    monMoi.daBan = 0;

    printf("Ma mon moi duoc cap tu dong: %d\n", monMoi.maMon);
    printf("Nhap ten mon moi: ");
    docChuoi(monMoi.tenMon, (int)sizeof(monMoi.tenMon));

    do {
        printf("Nhap don gia (VND, > 0): ");
        monMoi.gia = docSoLong();
        if (monMoi.gia <= 0) {
            printf("Don gia phai lon hon 0!\n");
        }
    } while (monMoi.gia <= 0);

    menu[*soMon] = monMoi;
    (*soMon)++;
    printf("Da them mon '%s' voi gia %ld VND thanh cong!\n", monMoi.tenMon, monMoi.gia);
}

void suaGiaMon(Mon menu[], int soMon) {
    int maMon;
    int viTri;
    long giaMoi;

    printf("Nhap ma mon can sua gia: ");
    maMon = docSoNguyen();
    viTri = timViTriMon(menu, soMon, maMon);

    if (viTri == -1) {
        printf("Khong tim thay mon co ma %d trong thuc don!\n", maMon);
        return;
    }

    printf("Mon hien tai: %s | Gia cu: %ld VND\n", menu[viTri].tenMon, menu[viTri].gia);
    do {
        printf("Nhap don gia moi (VND, > 0): ");
        giaMoi = docSoLong();
        if (giaMoi <= 0) {
            printf("Don gia moi phai lon hon 0!\n");
        }
    } while (giaMoi <= 0);

    menu[viTri].gia = giaMoi;
    printf("Da cap nhat gia mon '%s' thanh %ld VND!\n", menu[viTri].tenMon, menu[viTri].gia);
}

void quanLyThucDon(Mon menu[], int *soMon) {
    int luaChon;
    do {
        hienThiThucDon(menu, *soMon);
        printf("1. Them mon moi\n");
        printf("2. Sua gia mon theo ma mon\n");
        printf("0. Quay lai menu chinh\n");
        printf("Chon thao tac (0 - 2): ");
        luaChon = docSoNguyen();

        switch (luaChon) {
            case 1:
                themMonMoi(menu, soMon);
                break;
            case 2:
                suaGiaMon(menu, *soMon);
                break;
            case 0:
                break;
            default:
                printf("Lua chon khong hop le! Vui long chon tu 0 den 2.\n");
                break;
        }
    } while (luaChon != 0);
}

void goiMonChoBan(int order[][SO_MON], Mon menu[], int soMon) {
    int soBan;
    int chiSoBan;
    int maMon;
    int viTri;
    int soLuong;
    int tiepTuc;

    printf("\nNhap so ban (1 - %d): ", SO_BAN);
    soBan = docSoNguyen();
    if (soBan < 1 || soBan > SO_BAN) {
        printf("So ban khong hop le! Vui long chon ban tu 1 den %d.\n", SO_BAN);
        return;
    }

    chiSoBan = soBan - 1;
    hienThiThucDon(menu, soMon);

    do {
        printf("Nhap ma mon can goi cho ban %d: ", soBan);
        maMon = docSoNguyen();
        viTri = timViTriMon(menu, soMon, maMon);

        if (viTri == -1) {
            printf("Ma mon %d khong ton tai trong thuc don!\n", maMon);
        } else {
            printf("Nhap so luong cho mon '%s' (> 0): ", menu[viTri].tenMon);
            soLuong = docSoNguyen();
            if (soLuong <= 0) {
                printf("So luong khong hop le! Phai lon hon 0.\n");
            } else {
                order[chiSoBan][viTri] += soLuong;
                printf("Da ghi nhan %d ly '%s' cho ban %d (Tong mon nay tai ban: %d ly).\n",
                       soLuong, menu[viTri].tenMon, soBan, order[chiSoBan][viTri]);
            }
        }

        printf("Goi them mon khac cho ban %d? (1: Co, 0: Khong): ", soBan);
        tiepTuc = docSoNguyen();
    } while (tiepTuc == 1);
}

void xemOrderVaTamTinh(int order[][SO_MON], Mon menu[], int soMon) {
    int soBan;
    int chiSoBan;
    int i;
    int soLuong;
    long thanhTien;
    long tamTinh;

    printf("\nNhap so ban can xem order (1 - %d): ", SO_BAN);
    soBan = docSoNguyen();
    if (soBan < 1 || soBan > SO_BAN) {
        printf("So ban khong hop le! Vui long chon ban tu 1 den %d.\n", SO_BAN);
        return;
    }

    chiSoBan = soBan - 1;
    if (laBanTrong(order, chiSoBan)) {
        printf("Ban %d hien dang trong (chua goi mon nao).\n", soBan);
        return;
    }

    tamTinh = 0;
    printf("\n                       DANH SACH GOI MON - BAN %d\n", soBan);
    printf("+--------+--------------------------------+------+-------------+---------------+\n");
    printf("| %-6s | %-30s | %4s | %11s | %13s |\n",
           "Ma mon", "Ten mon", "SL", "Don gia", "Thanh tien");
    printf("+--------+--------------------------------+------+-------------+---------------+\n");

    for (i = 0; i < soMon; i++) {
        soLuong = order[chiSoBan][i];
        if (soLuong > 0) {
            thanhTien = menu[i].gia * soLuong;
            tamTinh += thanhTien;
            printf("| %-6d | %-30s | %4d | %11ld | %13ld |\n",
                   menu[i].maMon, menu[i].tenMon, soLuong, menu[i].gia, thanhTien);
        }
    }

    printf("+--------+--------------------------------+------+-------------+---------------+\n");
    printf("Tong tien tam tinh: %ld VND\n", tamTinh);
}

long thanhToan(int order[][SO_MON], int ban, Mon menu[], int soMon, long *doanhThu) {
    int chiSoBan;
    int i;
    int soLuong;
    long thanhTien;
    long tongTien;
    long tienGiam;
    long tienPhaiTra;

    if (ban < 1 || ban > SO_BAN) {
        printf("So ban khong hop le! Vui long chon ban tu 1 den %d.\n", SO_BAN);
        return 0;
    }

    chiSoBan = ban - 1;
    if (laBanTrong(order, chiSoBan)) {
        printf("Ban %d hien dang trong, khong the thanh toan!\n", ban);
        return 0;
    }

    tongTien = 0;
    printf("\n                    HOA DON THANH TOAN - BAN %d\n", ban);
    printf("+--------+--------------------------------+------+-------------+---------------+\n");
    printf("| %-6s | %-30s | %4s | %11s | %13s |\n",
           "Ma mon", "Ten mon", "SL", "Don gia", "Thanh tien");
    printf("+--------+--------------------------------+------+-------------+---------------+\n");

    for (i = 0; i < soMon; i++) {
        soLuong = order[chiSoBan][i];
        if (soLuong > 0) {
            thanhTien = menu[i].gia * soLuong;
            tongTien += thanhTien;
            menu[i].daBan += soLuong;
            printf("| %-6d | %-30s | %4d | %11ld | %13ld |\n",
                   menu[i].maMon, menu[i].tenMon, soLuong, menu[i].gia, thanhTien);
        }
    }

    for (i = 0; i < SO_MON; i++) {
        order[chiSoBan][i] = 0;
    }

    if (tongTien >= 500000L) {
        tienGiam = tongTien / 10;
    } else {
        tienGiam = 0;
    }
    tienPhaiTra = tongTien - tienGiam;
    *doanhThu += tienPhaiTra;

    printf("+--------+--------------------------------+------+-------------+---------------+\n");
    printf("| %-60s | %13ld |\n", "Tong tien hang (VND)", tongTien);
    printf("| %-60s | %13ld |\n", "So tien giam (10% cho hoa don >= 500000)", tienGiam);
    printf("| %-60s | %13ld |\n", "TIEN PHAI TRA (VND)", tienPhaiTra);
    printf("+--------------------------------------------------------------+---------------+\n");
    printf("Thanh toan ban %d thanh cong!\n", ban);

    return tienPhaiTra;
}

void hienThiTrangThaiBan(int order[][SO_MON]) {
    int i;
    int j;
    int tongSoLy;
    int soBanCoKhach;

    soBanCoKhach = 0;
    printf("\n        TRANG THAI %d BAN TRONG QUAN\n", SO_BAN);
    printf("+------------+----------------+--------------+\n");
    printf("| %-10s | %-14s | %12s |\n", "Ban", "Trang thai", "Tong so ly");
    printf("+------------+----------------+--------------+\n");

    for (i = 0; i < SO_BAN; i++) {
        tongSoLy = 0;
        for (j = 0; j < SO_MON; j++) {
            tongSoLy += order[i][j];
        }
        if (tongSoLy > 0) {
            soBanCoKhach++;
            printf("| Ban %-6d | %-14s | %12d |\n", i + 1, "Co khach", tongSoLy);
        } else {
            printf("| Ban %-6d | %-14s | %12d |\n", i + 1, "Trong", 0);
        }
    }

    printf("+------------+----------------+--------------+\n");
    printf("Tong ket: %d ban co khach, %d ban trong.\n", soBanCoKhach, SO_BAN - soBanCoKhach);
}

void thongKeCuoiNgay(Mon menu[], int soMon, long doanhThu, int soHoaDon) {
    int i;
    int maxDaBan;

    maxDaBan = 0;
    for (i = 0; i < soMon; i++) {
        if (menu[i].daBan > maxDaBan) {
            maxDaBan = menu[i].daBan;
        }
    }

    printf("\n======================================================\n");
    printf("            THONG KE CUOI NGAY - GOC PHO\n");
    printf("======================================================\n");
    printf("Tong so hoa don da thanh toan : %d hoa don\n", soHoaDon);
    printf("Tong doanh thu trong ngay     : %ld VND\n", doanhThu);
    printf("------------------------------------------------------\n");

    if (maxDaBan == 0) {
        printf("Mon ban chay nhat             : Chua ban duoc ly nao.\n");
    } else {
        printf("Mon ban chay nhat (%d ly da ban):\n", maxDaBan);
        for (i = 0; i < soMon; i++) {
            if (menu[i].daBan == maxDaBan) {
                printf("  + [Ma %d] %-28s : %d ly (Gia: %ld VND)\n",
                       menu[i].maMon, menu[i].tenMon, menu[i].daBan, menu[i].gia);
            }
        }
    }
    printf("======================================================\n");
}
