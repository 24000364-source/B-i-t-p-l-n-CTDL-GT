#include <stdio.h>
#include <math.h>
#include <stdbool.h>
#include <string.h>

#define MAX 100

// KHAI BÁO CẤU TRÚC 
typedef struct {
    int data[MAX];       
    int n;            
    char tenDanhSach[50]; 
} DanhSach;

// HÀM TẠO DỮ LIỆU MẪU TỪ SQL
void taoDuLieuMau(DanhSach *ds, int soBang) {
    // Dữ liệu từ 10 bảng SQL
    int dulieu[10][12] = {
        {2, 4, 5, 7, 11, 0, 12, 17, 32, 23, -1},         
        {5, 0, 8, 0, 12, 0, 15, 0, 20, 0, 25, 0},            
        {1, 1, 2, 3, 5, 8, 13, 21, 34, 55, 89, -1},         
        {45, 12, 67, 23, 89, 34, 56, 8, 91, 3, -1},         
        {-5, 10, -3, 7, 0, 15, -8, 11, 0, -12, 6, 0},        
        {101, 97, 89, 103, 107, 109, 113, 127, 131, 137, -1}, 
        {10, 5, 8, 13, 21, 7, 3, 4, 7, 15, 20, -1},
        {2, 4, 7, 2, 8, 22, 92, 31, 54, 87, 9},
        {1, 3, 4, 7, 11, 18, 29, 47, 76, 123, 199},
        {6, 11, 20, 34, 54, 83, 142, 230, 372, 602, -1},
    };
    
    char tenBang[10][50] = {
        "Bảng 1",
        "Bảng 2",
        "Bảng 3",
        "Bảng 4",
        "Bảng 5",
        "Bảng 6",
        "Bảng 7",
        "Bảng 8",
        "Bảng 9",
        "Bảng 10",
    };
    
    if (soBang < 1 || soBang > 10) {
        printf("Số bảng không hợp lệ!\n");
        return;
    }
    
    strcpy(ds->tenDanhSach, tenBang[soBang - 1]);
    ds->n = 0;
    
    for (int i = 0; i < 12; i++) {
        if (dulieu[soBang - 1][i] == -1) break;
        ds->data[ds->n++] = dulieu[soBang - 1][i];
    }
}

// HÀM HIỂN THỊ MENU CHỌN BẢNG
void hienThiDanhSachBang() {
    printf("\n===== CHỌN DANH SÁCH DỮ LIỆU =====\n");
    printf("1. Bảng số 1\n");
    printf("2. Bảng số 2\n");
    printf("3. Bảng số 3\n");
    printf("4. Bảng số 4\n");
    printf("5. Bảng số 5\n");
    printf("6. Bảng số 6\n");
    printf("7. Bảng số 7\n");
    printf("8. Bảng số 8\n");
    printf("9. Bảng số 9\n");
    printf("10. Bảng số 10\n");
    printf("==================================\n");
}

// HÀM KIỂM TRA 
bool laNguyenTo(int n) {
    if (n < 2) return false;
    for (int i = 2; i <= sqrt(n); i++)
        if (n % i == 0)
            return false;
    return true;
}

// NHẬP / XUẤT 
void xuatDanhSach(DanhSach ds) {
    printf("\nTên danh sách: %s\n", ds.tenDanhSach);
    printf("Số phần tử: %d\n", ds.n);
    printf("Các phần tử: ");
    for (int i = 0; i < ds.n; i++) {
        printf("%d ", ds.data[i]);
    }
    printf("\n");
}

// CÁC CHỨC NĂNG 
void kiemTraNguyenTo(DanhSach ds) {
    int co = 0;
    printf("Vị trí các số nguyên tố: ");
    for (int i = 0; i < ds.n; i++) {
        if (laNguyenTo(ds.data[i])) {
            printf("%d ", i);
            co = 1;
        }
    }
    if (!co)
        printf("Không có");
    printf("\n");
}

void lietKeNguyenTo(DanhSach ds) {
    int co = 0;
    printf("Các số nguyên tố trong danh sách: ");
    for (int i = 0; i < ds.n; i++) {
        if (laNguyenTo(ds.data[i])) {
            printf("%d ", ds.data[i]);
            co = 1;
        }
    }
    if (!co)
        printf("Không có");
    printf("\n");
}

void xoaSo0(DanhSach *ds) {
    int j = 0;
    for (int i = 0; i < ds->n; i++) {
        if (ds->data[i] != 0)
            ds->data[j++] = ds->data[i];
    }
    ds->n = j;
    printf("Danh sách sau khi xóa các số 0:\n");
    xuatDanhSach(*ds);
}

void sapXepTangDan(DanhSach *ds) {
    for (int i = 0; i < ds->n - 1; i++) {
        for (int j = i + 1; j < ds->n; j++) {
            if (ds->data[i] > ds->data[j]) {
                int temp = ds->data[i];
                ds->data[i] = ds->data[j];
                ds->data[j] = temp;
            }
        }
    }
    printf("Danh sách sau khi sắp xếp tăng dần:\n");
    xuatDanhSach(*ds);
}

void kiemTraFibonacci(DanhSach ds) {
    int co = 0;
    for (int i = 0; i < ds.n - 2; i++) {
        if (ds.data[i] + ds.data[i + 1] == ds.data[i + 2]) {
            printf("Bo 3 tai vi tri (%d, %d, %d) tao Fibonacci: %d, %d, %d\n",
                   i, i + 1, i + 2,
                   ds.data[i], ds.data[i + 1], ds.data[i + 2]);
            co = 1;
        }
    }
    if (!co)
        printf("Không có bộ 3 phần tử liên tiếp nào tạo tỉ lệ Fibonacci.\n");
}

// Menu
int main() {
    DanhSach ds;
    ds.n = 0;
    int chon, soBang;

    do {
        printf("\n========== MENU ==========\n");
        printf("1. Chọn danh sách dữ liệu\n");
        printf("2. Kiểm tra vị trí số nguyên tố\n");
        printf("3. Liệt kê các số nguyên tố\n");
        printf("4. Xóa tất cả số 0\n");
        printf("5. Sắp xếp danh sách tăng dần\n");
        printf("6. Kiểm tra tỉ lệ Fibonacci\n");
        printf("0. Thóat chương trình\n");
        printf("==========================\n");
        printf("Nhập lựa chọn: ");
        scanf("%d", &chon);

        switch (chon) {
            case 1:
                hienThiDanhSachBang();
                printf("Chọn bảng (1-10): ");
                scanf("%d", &soBang);
                if (soBang >= 1 && soBang <= 10) {
                    taoDuLieuMau(&ds, soBang);
                    printf("Tải dữ liệu thành công!\n");
                    xuatDanhSach(ds);
                } else {
                    printf("Số bảng không hợp lệ!\n");
                }
                break;
            case 2:
                if (ds.n > 0)
                    kiemTraNguyenTo(ds);
                else
                    printf("Chưa có dữ liệu! Vui lòng chọn danh sách trước.\n");
                break;
            case 3:
                if (ds.n > 0)
                    lietKeNguyenTo(ds);
                else
                    printf("Chưa có dữ liệu! Vui lòng chọn danh sách trước.\n");
                break;
            case 4:
                if (ds.n > 0)
                    xoaSo0(&ds);
                else
                    printf("Chưa có dữ liệu! Vui lòng chọn danh sách trước.\n");
                break;
            case 5:
                if (ds.n > 0)
                    sapXepTangDan(&ds);
                else
                    printf("Chưa có dữ liệu! Vui lòng chọn danh sách trước.\n");
                break;
            case 6:
                if (ds.n > 0)
                    kiemTraFibonacci(ds);
                else
                    printf("Chưa có dữ liệu! Vui lòng chọn danh sách trước.\n");
                break;
            case 0:
                printf("Thóat chương trình.\n");
                break;
            default:
                printf("Lựa chọn không hợp lệ, vui lòng nhập lại.\n");
        }
    } while (chon != 0);

    return 0;
}