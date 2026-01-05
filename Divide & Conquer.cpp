#include <stdio.h>
#include <stdlib.h>

/* ===================== HAM DUNG CHUNG ===================== */
void clearScreen() {
    system("cls");   /* Windows */
    /* system("clear"); */ /* Linux/Mac */
}

void pauseScreen() {
    printf("\nNhan Enter de tiep tuc...");
    getchar();   /* an '\n' con du */
    getchar();   /* doi Enter */
}

void printLine(int n) {
    int i;
    for(i = 0; i < n; i++) printf("=");
    printf("\n");
}

/* =========================================================
   BAI 1 - QUICK SORT
   ========================================================= */
#define QS_MAX 100
int qs_a[QS_MAX];
int qs_n;

void qs_display() {
    int i;
    printf("[ ");
    for(i = 0; i < qs_n; i++) printf("%d ", qs_a[i]);
    printf("]\n");
}

void qs_swap(int i, int j) {
    int t = qs_a[i];
    qs_a[i] = qs_a[j];
    qs_a[j] = t;
}

int qs_partition(int left, int right, int pivot) {
    int leftPointer = left - 1;
    int rightPointer = right;

    while(1) {
        while(qs_a[++leftPointer] < pivot) {}
        while(rightPointer > 0 && qs_a[--rightPointer] > pivot) {}

        if(leftPointer >= rightPointer) break;

        printf(" Phan tu duoc trao doi :%d,%d\n", qs_a[leftPointer], qs_a[rightPointer]);
        qs_swap(leftPointer, rightPointer);
    }

    printf(" Phan tu chot duoc trao doi :%d,%d\n", qs_a[leftPointer], qs_a[right]);
    qs_swap(leftPointer, right);

    printf("Hien thi mang sau moi lan trao doi: ");
    qs_display();

    return leftPointer;
}

void qs_quickSort(int left, int right) {
    if(right - left <= 0) return;

    {
        int pivot = qs_a[right];
        int p = qs_partition(left, right, pivot);
        qs_quickSort(left, p - 1);
        qs_quickSort(p + 1, right);
    }
}

void qs_input() {
    int i;
    printf("Nhap so phan tu cua mang: ");
    scanf("%d", &qs_n);

    printf("Nhap cac phan tu:\n");
    for(i = 0; i < qs_n; i++) {
        printf("a[%d] = ", i);
        scanf("%d", &qs_a[i]);
    }
}

void qs_run(int giamDan) {
    int i;

    qs_input();

    printf("\nMang du lieu dau vao: ");
    qs_display();
    printLine(50);

    if(giamDan == 1) {
        for(i = 0; i < qs_n; i++) qs_a[i] = -qs_a[i];
    }

    qs_quickSort(0, qs_n - 1);

    if(giamDan == 1) {
        for(i = 0; i < qs_n; i++) qs_a[i] = -qs_a[i];
    }

    printf("Mang sau khi da sap xep: ");
    qs_display();
    printLine(50);
}

void menuQuickSort() {
    int chon;
    do {
        clearScreen();
        printf("===== MENU PHU - QUICK SORT =====\n");
        printf("1. Tang dan\n");
        printf("2. Giam dan\n");
        printf("0. Ve Menu chinh)\n");
        printLine(33);
        printf("Chon: ");
        scanf("%d", &chon);

        clearScreen();
        if(chon == 1) {
            printf(">>> QUICK SORT - TANG DAN\n\n");
            qs_run(0);
            pauseScreen();
        } else if(chon == 2) {
            printf(">>> QUICK SORT - GIAM DAN\n\n");
            qs_run(1);
            pauseScreen();
        } else if(chon == 0) {
            /* ve menu chinh */
        } else {
            printf("Nhap sai!\n");
            pauseScreen();
        }
    } while(chon != 0);
}

/* =========================================================
   BAI 2 - MERGE SORT
   ========================================================= */
#define MS_MAX 100
int ms_a[MS_MAX];
int ms_b[MS_MAX];
int ms_n;

void ms_display() {
    int i;
    printf("[ ");
    for(i = 0; i < ms_n; i++) printf("%d ", ms_a[i]);
    printf("]\n");
}

void ms_merge(int low, int mid, int high) {
    int l1, l2, i;

    printf("\n-- Gop [%d..%d] va [%d..%d] --\n", low, mid, mid+1, high);

    for(l1 = low, l2 = mid + 1, i = low; l1 <= mid && l2 <= high; i++) {
        if(ms_a[l1] <= ms_a[l2]) ms_b[i] = ms_a[l1++];
        else ms_b[i] = ms_a[l2++];
    }

    while(l1 <= mid)  ms_b[i++] = ms_a[l1++];
    while(l2 <= high) ms_b[i++] = ms_a[l2++];

    for(i = low; i <= high; i++) ms_a[i] = ms_b[i];

    printf("Mang sau khi gop [%d..%d]: ", low, high);
    ms_display();
    printLine(40);
}

void ms_sort(int low, int high) {
    int mid;
    if(low < high) {
        mid = (low + high) / 2;
        printf("\nChia [%d..%d] -> [%d..%d] va [%d..%d]\n", low, high, low, mid, mid+1, high);
        ms_sort(low, mid);
        ms_sort(mid+1, high);
        ms_merge(low, mid, high);
    }
}

void ms_input() {
    int i;
    printf("Nhap so phan tu cua mang: ");
    scanf("%d", &ms_n);

    printf("Nhap cac phan tu:\n");
    for(i = 0; i < ms_n; i++) {
        printf("a[%d] = ", i);
        scanf("%d", &ms_a[i]);
    }
}

void ms_run(int giamDan) {
    int i;

    ms_input();

    printf("\nMang du lieu dau vao: ");
    ms_display();
    printLine(50);

    if(giamDan == 1) {
        for(i = 0; i < ms_n; i++) ms_a[i] = -ms_a[i];
    }

    ms_sort(0, ms_n - 1);

    if(giamDan == 1) {
        for(i = 0; i < ms_n; i++) ms_a[i] = -ms_a[i];
    }

    printf("Mang sau khi da sap xep: ");
    ms_display();
    printLine(50);
}

void menuMergeSort() {
    int chon;
    do {
        clearScreen();
        printf("===== MENU PHU - MERGE SORT =====\n");
        printf("1. Tang dan\n");
        printf("2. Giam dan\n");
        printf("0. Thoat (ve Menu chinh)\n");
        printLine(33);
        printf("Chon: ");
        scanf("%d", &chon);

        clearScreen();
        if(chon == 1) {
            printf(">>> MERGE SORT - TANG DAN\n\n");
            ms_run(0);
            pauseScreen();
        } else if(chon == 2) {
            printf(">>> MERGE SORT - GIAM DAN\n\n");
            ms_run(1);
            pauseScreen();
        } else if(chon == 0) {
            /* ve menu chinh */
        } else {
            printf("Nhap sai!\n");
            pauseScreen();
        }
    } while(chon != 0);
}

/* =========================================================
   BAI 3 - BINARY SEARCH (CHI TIET + BAT BUOC TANG DAN)
   ========================================================= */
int *bs_a;
int bs_n;

void bs_display() {
    int i;
    printf("[ ");
    for(i = 0; i < bs_n; i++) printf("%d ", bs_a[i]);
    printf("]\n");
}

int bs_find(int data) {
    int lowerBound = 0;
    int upperBound = bs_n - 1;
    int midPoint;
    int comparisons = 0;

    while (lowerBound <= upperBound) {
        printf("So sanh lan thu %d\n", comparisons + 1);
        printf("Chi muc ban dau : %d, a[%d] = %d\n",
               lowerBound, lowerBound, bs_a[lowerBound]);
        printf("Chi muc cuoi : %d, a[%d] = %d\n",
               upperBound, upperBound, bs_a[upperBound]);

        comparisons++;

        midPoint = lowerBound + (upperBound - lowerBound) / 2;

        if (bs_a[midPoint] == data) {
            printf("So phep tinh so sanh thuc hien: %d\n", comparisons);
            return midPoint;
        } else {
            if (bs_a[midPoint] < data) {
                lowerBound = midPoint + 1;
            } else {
                upperBound = midPoint - 1;
            }
        }
        printLine(40);
    }

    printf("So phep tinh so sanh thuc hien: %d\n", comparisons);
    return -1;
}

void bai3_binarySearch() {
    int i, data, pos;

    clearScreen();
    printf("===== BAI 3: BINARY SEARCH =====\n\n");

    printf("Nhap so phan tu: ");
    scanf("%d", &bs_n);

    bs_a = (int*)malloc(bs_n * sizeof(int));
    if (bs_a == NULL) {
        printf("Khong du bo nho!\n");
        pauseScreen();
        return;
    }

    printf("Nhap mang (BAT BUOC tang dan):\n");

    printf("a[0] = ");
    scanf("%d", &bs_a[0]);

    for (i = 1; i < bs_n; i++) {
        do {
            printf("a[%d] = ", i);
            scanf("%d", &bs_a[i]);

            if (bs_a[i] < bs_a[i - 1]) {
                printf("Nhap sai! Mang phai tang dan. Nhap lai!\n");
            }
        } while (bs_a[i] < bs_a[i - 1]);
    }

    printf("\nMang da nhap: ");
    bs_display();
    printLine(50);

    printf("Nhap phan tu can tim: ");
    scanf("%d", &data);

    pos = bs_find(data);

    if (pos != -1)
        printf("\nTim thay phan tu tai vi tri (1-based): %d\n", pos + 1);
    else
        printf("\nKhong tim thay phan tu.\n");

    free(bs_a);
    pauseScreen();
}

/* =========================================================
   BAI 4 - KARATSUBA (GIU LOG)
   ========================================================= */
long long k_abs(long long x) { return (x < 0) ? -x : x; }

int k_demChuSo(long long n) {
    int dem = 0;
    if(n == 0) return 1;
    n = k_abs(n);
    while(n > 0) { dem++; n /= 10; }
    return dem;
}

long long k_mu10(int k) {
    long long p = 1;
    while(k-- > 0) p *= 10;
    return p;
}

long long karatsuba(long long X, long long Y) {
    if(X < 10 || Y < 10) return X * Y;

    {
        int dx = k_demChuSo(X);
        int dy = k_demChuSo(Y);
        int n = (dx > dy) ? dx : dy;
        int half = n / 2;

        long long m = k_mu10(half);

        long long A = X / m;
        long long B = X % m;
        long long C = Y / m;
        long long D = Y % m;

        printf("\n-------------------------------------------");
        printf("\n== CHIA: X = %lld, Y = %lld (n=%d)", X, Y, n);
        printf("\n    -> Nua trai: A = %lld, C = %lld", A, C);
        printf("\n    -> Nua phai: B = %lld, D = %lld", B, D);

        {
            long long AC = karatsuba(A, C);
            long long BD = karatsuba(B, D);
            long long diff = karatsuba(A - B, D - C);
            long long mid = diff + AC + BD;

            long long kq = AC * k_mu10(2 * half) + mid * k_mu10(half) + BD;

            printf("\n== TONG HOP (X=%lld, Y=%lld):", X, Y);
            printf("\n   + Buoc 1 (AC): %lld", AC);
            printf("\n   + Buoc 2 (BD): %lld", BD);
            printf("\n   + Buoc 3 (A-B)(D-C): %lld", diff);
            printf("\n   => Ket qua XY: %lld", kq);

            return kq;
        }
    }
}

void bai4_karatsuba() {
    long long x, y, kq;

    clearScreen();
    printf("===== BAI 4: KARATSUBA =====\n\n");
    printf("Nhap X: ");
    scanf("%lld", &x);
    printf("Nhap Y: ");
    scanf("%lld", &y);

    printf("\n=== QUA TRINH PHAN TICH ===\n");
    kq = karatsuba(x, y);

    printf("\n\n-------------------------------------------\n");
    printf("KET QUA: %lld * %lld = %lld\n", x, y, kq);

    pauseScreen();
}

/* =========================================================
   BAI 5 - LICH THI DAU
   ========================================================= */
#define LT_MAX 1024
int lt_a[LT_MAX + 1][LT_MAX + 1];

int laLuyThua2(int n) {
    if(n <= 0) return 0;
    while(n % 2 == 0) n /= 2;
    return (n == 1);
}

void taoBang(int n) {
    int i, j;
    if(n == 1) { lt_a[1][1] = 1; return; }

    {
        int m = n / 2;
        taoBang(m);

        for(i = 1; i <= m; i++) {
            for(j = 1; j <= m; j++) {
                lt_a[i][j + m] = lt_a[i][j] + m;
                lt_a[i + m][j] = lt_a[i][j] + m;
                lt_a[i + m][j + m] = lt_a[i][j];
            }
        }
    }
}

void inDuongKe(int days) {
    int j;
    printf("---------|");
    for(j = 1; j <= days; j++) printf("----|");
    printf("\n");
}

void inBang(int n) {
    int i, day;
    int days = n - 1;

    printf("BANG LICH THI DAU (%d doi thu, %d ngay)\n", n, days);
    printf("DT\\Ngay  |");
    for(day = 1; day <= days; day++) printf(" %2d |", day);
    printf("\n");
    inDuongKe(days);

    for(i = 1; i <= n; i++) {
        printf("Doi %2d  |", i);
        for(day = 1; day <= days; day++) printf(" %2d |", lt_a[i][day + 1]);
        printf("\n");
    }
}

void bai5_lichThiDau() {
    int n;

    clearScreen();
    printf("===== BAI 5: LICH THI DAU =====\n\n");
    printf("Nhap n (n = 2^k): ");
    scanf("%d", &n);

    if(!laLuyThua2(n) || n > LT_MAX) {
        printf("Loi: n phai la 2^k va <= %d\n", LT_MAX);
        pauseScreen();
        return;
    }

    taoBang(n);
    printf("\n");
    inBang(n);

    pauseScreen();
}

/* ===================== MENU CHINH ===================== */
int main() {
    int chon;

    do {
        clearScreen();
        printf("=========== MENU CHINH ===========\n");
        printf("1. Quick Sort\n");
        printf("2. Merge Sort\n");
        printf("3. Binary Search\n");
        printf("4. Karatsuba\n");
        printf("5. Lich thi dau\n");
        printf("0. Thoat\n");
        printLine(33);
        printf("Chon: ");
        scanf("%d", &chon);

        if(chon == 1) menuQuickSort();
        else if(chon == 2) menuMergeSort();
        else if(chon == 3) bai3_binarySearch();
        else if(chon == 4) bai4_karatsuba();
        else if(chon == 5) bai5_lichThiDau();
        else if(chon == 0) {
            clearScreen();
            printf("Thoat!\n");
        } else {
            clearScreen();
            printf("Nhap sai!\n");
            pauseScreen();
        }

    } while(chon != 0);

    return 0;
}

