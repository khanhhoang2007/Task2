// Project C Quan li benh nhan.
// B25DTCN326 - VuQuocKhanh.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <ctype.h>
#define MAX 100

typedef struct Patient{
    char cardId[10];
    char name[50];
    char phone[15];
    double debt;
    int visitDays;
} Patient;
typedef struct Record{
    char recId[20];
    char cardId[10];
    char status[20];
} Record;
//
Patient list[MAX];
Record history[MAX];
int pCount = 0;
int rCount = 0;
//
void printMenu();
void addPatient();
void updatePatient();
void delPatient();
void printPatient();

int main(){
    int choice;
    do {
        printMenu();
        printf("Nhap lua chon cua ban: ");
        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            choice = -1;
        }
        getchar();
        switch(choice){
            case 1:
                addPatient();
                break;
            case 2:
                updatePatient();
                break;
            case 3:
            	delPatient();
				break;
			case 4:
				printPatient();
				break;
			case 5:
				break;
			case 6:
				break;
			case 7:
				break;
			case 8:
				break;
		
            case 0:
            	
                printf("Thoat chuong trinh.\n");
                break;
            default:
                printf("Lua chon khong hop le!\n");
        }
    } while(choice != 0);
    return 0;
}

void printMenu(){
    printf("==============MENU=============\n");
    printf("1.Nhap thong tin benh nhan\n");
    printf("2.Cap nhat thong tin benh nhan\n");
    printf("3.Xuat vien\n");
    printf("4.Hien thi danh sach benh nhan\n");
    printf("5.Tim kiem benh nhan\n");
    printf("6.Sap xep danh sach benh nhan\n");
    printf("7.Ghi nhan benh nhan\n");
    printf("8.Xem lich su kham benh\n");
    printf("0.Thoat chuong trinh\n");
    printf("===============================\n");
}
void addPatient(){
    if (pCount >= MAX) {
        printf("Danh sach da day!\n");
        return;
    }
    Patient a;
    // ===== Nhap ID =====
    while (1) {
        printf("Nhap ID (toi da 9 ki tu): ");
        fgets(a.cardId, sizeof(a.cardId), stdin);
        a.cardId[strcspn(a.cardId, "\n")] = 0;

        if (strlen(a.cardId) == 0) {
            printf("Loi: ID khong duoc de trong!\n");
        } else {
            break;
        }
    }
    // ===== Nhap Ten =====
    while (1) {
        printf("Nhap ten benh nhan: ");
        fgets(a.name, sizeof(a.name), stdin);
        a.name[strcspn(a.name, "\n")] = 0;

        if (strlen(a.name) == 0) {
            printf("Loi: Ten khong duoc de trong!\n");
        } else {
            break;
        }
    }
    // ===== Nhap So Dien Thoai =====
    while (1) {
    printf("Nhap so dien thoai (10 chu so): ");
    char buffer[20];
    fgets(buffer, sizeof(buffer), stdin);
    buffer[strcspn(buffer, "\n")] = 0;  // loại bỏ newline

    int len = strlen(buffer);
    int valid = 1;

    // kiểm tra độ dài
    if (len != 10) {
        printf("Loi: So dien thoai phai co 10 chu so!\n");
        continue;
    }

    // kiểm tra tất cả là số
    for (int i = 0; i < len; i++) {
        if (!isdigit(buffer[i])) {
            valid = 0;
            break;
        }
    }

    if (!valid) {
        printf("Loi: So dien thoai chi duoc chua chu so!\n");
        continue;
    }

    // nếu hợp lệ, sao chép vào struct
    strcpy(a.phone, buffer);
    break;  // thoát vòng lặp
}

    // ===== Nhap Cong No =====
    while (1) {
        printf("Nhap cong no: ");
        char buffer[50];
        fgets(buffer, sizeof(buffer), stdin);

        if (buffer[0] == '\n') {
            printf("Loi: Cong no khong duoc de trong!\n");
            continue;
        }

        if (sscanf(buffer, "%lf", &a.debt) != 1) {
            printf("Loi: Vui long nhap so hop le!\n");
        } else {
            break;
        }
    }
    // ===== Nhap So Ngay Kham =====
    while (1) {
        printf("Nhap so ngay kham: ");
        char buffer[50];
        fgets(buffer, sizeof(buffer), stdin);

        if (buffer[0] == '\n') {
            printf("Loi: So ngay kham khong duoc de trong!\n");
            continue;
        }

        if (sscanf(buffer, "%d", &a.visitDays) != 1) {
            printf("Loi: Vui long nhap so nguyen hop le!\n");
        } else {
            break;
        }
    }

    list[pCount] = a;
    pCount++;

    printf("Da them benh nhan thanh cong!\n");
}
void updatePatient(){
    if(pCount == 0){
        printf("Danh sach benh nhan rong!\n");
        return;
    }
    char id[10];
    printf("Nhap ID benh nhan can cap nhat: ");
    scanf("%9s", id);
    int found = 0;
for(int i = 0; i < pCount; i++){
        if(strcmp(list[i].cardId, id) == 0){
            found = 1;
            getchar();
            printf("Nhap ten moi: ");
            fgets(list[i].name, sizeof(list[i].name), stdin);
            list[i].name[strcspn(list[i].name, "\n")] = 0;
            printf("Nhap so dien thoai moi: ");
            scanf("%14s", list[i].phone);
            printf("Nhap cong no moi: ");
            scanf("%lf", &list[i].debt);
            printf("Nhap so ngay kham moi: ");
            scanf("%d", &list[i].visitDays);
            printf("Cap nhat thong tin thanh cong!\n");
            break;
        }
    }
    if(!found) {
        printf("Khong tim thay benh nhan voi ID nay.\n");
    }
}
void delPatient(){
    if(pCount == 0){
        printf("Danh sach benh nhan rong!\n");
        return;
    }

    char id[10];
    printf("Nhap cardId benh nhan can xoa: ");
    scanf("%9s", id);

    int found = -1;

    for(int i = 0; i < pCount; i++){
        if(strcmp(list[i].cardId, id) == 0){
            found = i;
            break;
        }
    }

    if(found == -1){
        printf("Khong tim thay benh nhan voi cardId nay!\n");
        return;
    }
    if(list[found].debt > 0){
        printf("CANH BAO: Benh nhan con cong no %.2lf.\nBan co chac muon xuat vien? (y/n): ", list[found].debt);
        char confirm;
        getchar(); 
        scanf("%c", &confirm);

        if(confirm != 'y' && confirm != 'Y'){
            printf("Huy thao tac xoa!\n");
            return;
        }
    }

    for(int i = found; i < pCount - 1; i++){
        list[i] = list[i + 1];
    }
    pCount--;

    printf("Da xoa benh nhan thanh cong!\n");
}
void printPatient(){
	if(pCount == 0){
        printf("Danh sach benh nhan rong!\n");
        return;
    }
    printf("\n=======================DANH SACH BENH NHAN=======================\n");
    printf("%-10s %-20s %-15s %-10s %-5s\n",
           "ID", "Ten", "SDT", "CongNo", "Ngay");
	for(int i = 0; i < pCount; i++){
        printf("%-10s %-20s %-15s %-10.2lf %-5d\n",
               list[i].cardId,
               list[i].name,
               list[i].phone,
               list[i].debt,
               list[i].visitDays);
    }
    printf("=================================================================\n");    
}

