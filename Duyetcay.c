#include <stdio.h>
#define KICH_THUOC_MAX 100
int cay[KICH_THUOC_MAX];
int soLuongNut = 0;
void hoanDoi(int *a, int *b) {
    int tam = *a;
    *a = *b;
    *b = tam;
}

void khoiTaoCay() {
    soLuongNut = 10; 
    cay[1] = 4;
    cay[2] = 1;
    cay[3] = 3;
    cay[4] = 2;
    cay[5] = 16;
    cay[6] = 9;
    cay[7] = 10;
    cay[8] = 14;
    cay[9] = 8;
    cay[10] = 7;
}
void duyetTruoc(int chiSo) {
    if (chiSo > soLuongNut) return;
    
    printf("%d ", cay[chiSo]); // In Gốc
    duyetTruoc(2 * chiSo);     // Duyệt Trái
    duyetTruoc(2 * chiSo + 1); // Duyệt Phải
}

void duyetGiua(int chiSo) {
    if (chiSo > soLuongNut) return;
    
    duyetGiua(2 * chiSo);      // Duyệt Trái
    printf("%d ", cay[chiSo]); // In Gốc
    duyetGiua(2 * chiSo + 1);  // Duyệt Phải
}

// Duyệt sau (Post-order): Trái - Phải - Gốc
void duyetSau(int chiSo) {
    if (chiSo > soLuongNut) return;
    
    duyetSau(2 * chiSo);       // Duyệt Trái
    duyetSau(2 * chiSo + 1);   // Duyệt Phải
    printf("%d ", cay[chiSo]); // In Gốc
}

void vunDong(int chiSo) {
    int viTriLonNhat = chiSo;     
    int conTrai = 2 * chiSo;       // Vị trí con trái
    int conPhai = 2 * chiSo + 1;   // Vị trí con phải

    // Kiểm tra nếu con trái tồn tại và lớn hơn cha hiện tại
    if (conTrai <= soLuongNut && cay[conTrai] > cay[viTriLonNhat])
        viTriLonNhat = conTrai;

    // Kiểm tra nếu con phải tồn tại và lớn hơn giá trị lớn nhất hiện tại
    if (conPhai <= soLuongNut && cay[conPhai] > cay[viTriLonNhat])
        viTriLonNhat = conPhai;

    if (viTriLonNhat != chiSo) {
        hoanDoi(&cay[chiSo], &cay[viTriLonNhat]); 
        
        vunDong(viTriLonNhat); 
    }
}


void taoDongMax() {
    // Duyệt từ nút cha cuối cùng (n/2) ngược về gốc (1)
    int i;
    for (i = soLuongNut / 2; i >= 1; i--) {
        vunDong(i);
    }
}

int main() {

    khoiTaoCay();

    printf("--- CAU 1: KET QUA DUYET CAY ---\n");
    printf("Duyet truoc (NLR): ");
    duyetTruoc(1);
    printf("\n");

    printf("Duyet giua (LNR):  ");
    duyetGiua(1);
    printf("\n");

    printf("Duyet sau (LRN):   ");
    duyetSau(1);
    printf("\n\n");

    printf("--- CAU 2: THIET KE GIAI THUAT VUN DONG ---\n");

    taoDongMax();

    printf("Gia tri cac nut sau khi vun dong (Duyet truoc): ");
    duyetTruoc(1);
    printf("\n");
    
    return 0;
}