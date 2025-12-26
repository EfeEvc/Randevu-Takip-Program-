#include <stdio.h>

#define MAX 20

/* FONKSIYONLAR */
void giris(char isim[], char soyad[]);
int randevuOlustur(
    char isimler[][20],
    char soyadlar[][20],
    char hocalar[][20],
    char tarihler[][15],
    char saatler[][10],
    int sayac,
    char aktifIsim[],
    char aktifSoyad[]
);
void randevuListele(
    char isimler[][20],
    char soyadlar[][20],
    char hocalar[][20],
    char tarihler[][15],
    char saatler[][10],
    int sayac
);
int randevuSil(
    char isimler[][20],
    char soyadlar[][20],
    char hocalar[][20],
    char tarihler[][15],
    char saatler[][10],
    int sayac
);

int main() {
    char isimler[MAX][20];
    char soyadlar[MAX][20];
    char hocalar[MAX][20];
    char tarihler[MAX][15];
    char saatler[MAX][10];

    char aktifIsim[20];
    char aktifSoyad[20];

    int secim;
    int sayac = 0;

    /* GIRIS */
    giris(aktifIsim, aktifSoyad);

    while (1) {
        printf("\n--- RANDEVU MENU ---\n");
        printf("1 - Randevu Olustur\n");
        printf("2 - Randevulari Listele\n");
        printf("3 - Randevu Sil\n");
        printf("4 - Cikis\n");
        printf("Secim: ");
        scanf("%d", &secim);

        if (secim == 1) {
            sayac = randevuOlustur(
                isimler, soyadlar, hocalar, tarihler, saatler,
                sayac, aktifIsim, aktifSoyad
            );
        }
        else if (secim == 2) {
            randevuListele(
                isimler, soyadlar, hocalar, tarihler, saatler, sayac
            );
        }
        else if (secim == 3) {
            sayac = randevuSil(
                isimler, soyadlar, hocalar, tarihler, saatler, sayac
            );
        }
        else if (secim == 4) {
            printf("\nCikis yapiliyor, gule gule %s %s\n", aktifIsim, aktifSoyad);
            break;
        }
        else {
            printf("Hatali secim\n");
        }
    }

    return 0;
}

/* ---------------- FONKSIYONLAR ---------------- */

void giris(char isim[], char soyad[]) {
    printf("=== RANDEVU SISTEMI ===\n");
    printf("Isim: ");
    scanf("%s", isim);
    printf("Soyad: ");
    scanf("%s", soyad);
    printf("\nHosgeldin %s %s\n", isim, soyad);
}

int randevuOlustur(
    char isimler[][20],
    char soyadlar[][20],
    char hocalar[][20],
    char tarihler[][15],
    char saatler[][10],
    int sayac,
    char aktifIsim[],
    char aktifSoyad[]
) {
    int hocaSecim;

    if (sayac >= MAX) {
        printf("Randevu dolu\n");
        return sayac;
    }

    printf("\nHoca Seciniz:\n");
    printf("1 - Yakup Durmuş\n");
    printf("2 - Kaan Koşaner\n");
    printf("3 - Suat Çinsar \n");
    printf("Secim: ");
    scanf("%d", &hocaSecim);

    if (hocaSecim == 1)
        strcpy(hocalar[sayac], "Yakup Durmuş");
    else if (hocaSecim == 2)
        strcpy(hocalar[sayac], "Kaan Koşaner");
    else if (hocaSecim == 3)
        strcpy(hocalar[sayac], "Suat Çinsar");
    else {
        printf("Hatali hoca secimi\n");
        return sayac;
    }

    printf("Tarih (GG/AA/YYYY): ");
    scanf("%s", tarihler[sayac]);

    printf("Saat (SS:DD): ");
    scanf("%s", saatler[sayac]);

    strcpy(isimler[sayac], aktifIsim);
    strcpy(soyadlar[sayac], aktifSoyad);

    printf("Randevu olusturuldu\n");

    return sayac + 1;
}

void randevuListele(
    char isimler[][20],
    char soyadlar[][20],
    char hocalar[][20],
    char tarihler[][15],
    char saatler[][10],
    int sayac
) {
    int i;

    if (sayac == 0) {
        printf("Hic randevu yok\n");
        return;
    }

    printf("\n--- RANDEVULAR ---\n");
    for (i = 0; i < sayac; i++) {
        printf("\nIsim   : %s %s", isimler[i], soyadlar[i]);
        printf("\nHoca   : %s", hocalar[i]);
        printf("\nTarih  : %s", tarihler[i]);
        printf("\nSaat   : %s", saatler[i]);
        printf("\n------------------");
    }
}

int randevuSil(
    char isimler[][20],
    char soyadlar[][20],
    char hocalar[][20],
    char tarihler[][15],
    char saatler[][10],
    int sayac
) {
    int i, sec;

    if (sayac == 0) {
        printf("Silinecek randevu yok\n");
        return sayac;
    }

    printf("Silmek istedigin randevu sirasi (1-%d): ", sayac);
    scanf("%d", &sec);

    if (sec < 1 || sec > sayac) {
        printf("Hatali secim\n");
        return sayac;
    }

    for (i = sec - 1; i < sayac - 1; i++) {
        strcpy(isimler[i], isimler[i + 1]);
        strcpy(soyadlar[i], soyadlar[i + 1]);
        strcpy(hocalar[i], hocalar[i + 1]);
        strcpy(tarihler[i], tarihler[i + 1]);
        strcpy(saatler[i], saatler[i + 1]);
    }

    printf("Randevu silindi\n");
    return sayac - 1;
}