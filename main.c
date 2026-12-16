
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MALZEME_SAYISI 8
#define C_SU 4186.0

const char *malzemeler[MALZEME_SAYISI] = {
    "Aluminyum", "Bakir", "Demir", "Gumus",
    "Altin", "Kursun", "Titanyum", "Cam"
};

const double ozgulIsi[MALZEME_SAYISI] = {
    900, 385, 450, 235, 129, 128, 523, 840
};

const double ozkutle[MALZEME_SAYISI] = {
    2700, 8960, 7870, 10490, 19300, 11340, 4510, 2500
};

const double genlesme[MALZEME_SAYISI] = {
    23e-6, 17e-6, 12e-6, 19e-6,
    14e-6, 29e-6, 8.6e-6, 9e-6
};

const double iletkenlik[MALZEME_SAYISI] = {
    237, 401, 80, 429, 318, 35, 22, 1.0
};


double sayiOku(const char *mesaj);
double pozitifOku(const char *mesaj, int sifirYasak);
void metinOku(const char *mesaj, char *hedef, int boyut);

void tutanakBaslik(const char *isim, const char *sicil,
                   int deneyNo, const char *deneyAdi);

void enBuyukEnKucuk(const double *sonuclar, int n,
                    int *maxIndis, int *minIndis);

void sonuclariYaz(const char *const *isimler,
                  const double *sonuclar,
                  const char *birim,
                  int n);

int deney1(const char *, const char *, const char *const *,
           const double *, const double *, const double *);

int deney2(const char *, const char *, const char *const *,
           const double *, const double *, const double *);

int deney3(const char *, const char *, const char *const *,
           const double *, const double *);

int deney4(const char *, const char *, const char *const *,
           const double *, const double *, const double *);

int deney5(const char *, const char *, const char *const *,
           const double *, const double *, const double *);

int deney6(const char *, const char *, const char *const *,
           const double *, const double *, const double *);

int deney7(const char *, const char *, const char *const *,
           const double *, const double *, const double *,
           const double *, const double *);

int deney8(const char *, const char *, const char *const *,
           const double *, const double *, const double *,
           const double *);

int deney9(const char *, const char *, const char *const *,
           const double *, const double *, const double *,
           const double *, const double *);


double sayiOku(const char *mesaj)
{
    char satir[128];
    char *son;
    double deger;

    while (1) {
        printf("%s", mesaj);

        if (fgets(satir, sizeof(satir), stdin) == NULL) {
            printf("Giris okunamadi. Tekrar deneyiniz.\n");
            clearerr(stdin);
            continue;
        }

        deger = strtod(satir, &son);

        if (son == satir) {
            printf("Hatali giris! Sayisal deger giriniz.\n");
            continue;
        }

        while (isspace((unsigned char)*son)) {
            son++;
        }

        if (*son != '\0') {
            printf("Gecersiz karakter girdiniz.\n");
            continue;
        }

        if (!isfinite(deger)) {
            printf("Sonlu bir sayi giriniz.\n");
            continue;
        }

        return deger;
    }
}



double pozitifOku(const char *mesaj, int sifirYasak)
{
    double deger;

    while (1) {
        deger = sayiOku(mesaj);

        deger = (deger < 0) ? -deger : deger;

        if (sifirYasak && deger == 0) {
            printf("Bu deger sifir olamaz. Tekrar giriniz.\n");
            continue;
        }

        return deger;
    }
}



void metinOku(const char *mesaj, char *hedef, int boyut)
{
    while (1) {
        printf("%s", mesaj);

        if (fgets(hedef, boyut, stdin) == NULL) {
            printf("Giris okunamadi.\n");
            clearerr(stdin);
            continue;
        }

        hedef[strcspn(hedef, "\n")] = '\0';

        if (strlen(hedef) == 0) {
            printf("Bu alan bos birakilamaz.\n");
            continue;
        }

        return;
    }
}


void tutanakBaslik(const char *isim, const char *sicil,
                   int deneyNo, const char *deneyAdi)
{
    printf("\n");
    printf("============================================\n");
    printf("             DENEY TUTANAGI\n");
    printf("============================================\n");

    printf("Muhendis : %s\n", isim);
    printf("Sicil No : %s\n", sicil);

    printf("Deney %d : %s\n", deneyNo, deneyAdi);

    printf("--------------------------------------------\n");
}


void enBuyukEnKucuk(const double *sonuclar, int n,
                    int *maxIndis, int *minIndis)
{
    int i;

    *maxIndis = 0;
    *minIndis = 0;

    for (i = 1; i < n; i++) {

        if (*(sonuclar + i) > *(sonuclar + *maxIndis)) {
            *maxIndis = i;
        }

        if (*(sonuclar + i) < *(sonuclar + *minIndis)) {
            *minIndis = i;
        }
    }
}

void sonuclariYaz(const char *const *isimler,
                  const double *sonuclar,
                  const char *birim,
                  int n)
{
    int i;
    int maxIndis;
    int minIndis;

    for (i = 0; i < n; i++) {
        printf("%-12s : %.2f %s\n",
               *(isimler + i),
               *(sonuclar + i),
               birim);
    }

    printf("--------------------------------------------\n");

    enBuyukEnKucuk(sonuclar, n, &maxIndis, &minIndis);

    printf("En yuksek : %s (%.2f %s)\n",
           *(isimler + maxIndis),
           *(sonuclar + maxIndis),
           birim);

    printf("En dusuk  : %s (%.2f %s)\n",
           *(isimler + minIndis),
           *(sonuclar + minIndis),
           birim);
}


int deney1(const char *isim, const char *sicil,
           const char *const *ad,
           const double *c,
           const double *m,
           const double *dT)
{
    double *sonuc;
    int i;

    sonuc = (double *)malloc(MALZEME_SAYISI * sizeof(double));

    if (sonuc == NULL) {
        printf("Bellek ayrilamadi!\n");
        return 0;
    }

    tutanakBaslik(isim, sicil, 1, "Isi Miktari");

    printf("Kutle: %.2f kg\n", *m);
    printf("Sicaklik degisimi: %.2f C\n", *dT);

    for (i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuc + i) = (*m) * (*(c + i)) * (*dT);
    }

    sonuclariYaz(ad, sonuc, "J", MALZEME_SAYISI);

    if (*dT < 0)
        printf("Yorum: Cisim isi verdi.\n");
    else if (*dT > 0)
        printf("Yorum: Cisim isi aldi.\n");
    else
        printf("Yorum: Sicaklik degismedi, isi alisverisi olmadi.\n");

    free(sonuc);
    return 1;
}


int deney2(const char *isim, const char *sicil,
           const char *const *ad,
           const double *c,
           const double *Q,
           const double *m)
{
    double *sonuc;
    int i;

    sonuc = (double *)malloc(MALZEME_SAYISI * sizeof(double));

    if (sonuc == NULL) {
        printf("Bellek ayrilamadi!\n");
        return 0;
    }

    tutanakBaslik(isim, sicil, 2, "Sicaklik Degisimi");

    printf("Isi miktari: %.2f J\n", *Q);
    printf("Kutle: %.2f kg\n", *m);

    for (i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuc + i) = (*Q) / ((*m) * (*(c + i)));
    }

    sonuclariYaz(ad, sonuc, "C", MALZEME_SAYISI);

    free(sonuc);
    return 1;
}


int deney3(const char *isim, const char *sicil,
           const char *const *ad,
           const double *rho,
           const double *V)
{
    double *sonuc;
    int i;

    sonuc = (double *)malloc(MALZEME_SAYISI * sizeof(double));

    if (sonuc == NULL) {
        printf("Bellek ayrilamadi!\n");
        return 0;
    }

    tutanakBaslik(isim, sicil, 3, "Kutle Olcumu");

    printf("Hacim: %.2f m3\n", *V);

    for (i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuc + i) = (*(rho + i)) * (*V);
    }

    sonuclariYaz(ad, sonuc, "kg", MALZEME_SAYISI);

    free(sonuc);
    return 1;
}


int deney4(const char *isim, const char *sicil,
           const char *const *ad,
           const double *rho,
           const double *c,
           const double *V)
{
    double *sonuc;
    int i;

    sonuc = (double *)malloc(MALZEME_SAYISI * sizeof(double));

    if (sonuc == NULL) {
        printf("Bellek ayrilamadi!\n");
        return 0;
    }

    tutanakBaslik(isim, sicil, 4, "Isi Sigasi");

    printf("Hacim: %.2f m3\n", *V);

    for (i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuc + i) = (*(rho + i)) * (*V) * (*(c + i));
    }

    sonuclariYaz(ad, sonuc, "J/K", MALZEME_SAYISI);

    free(sonuc);
    return 1;
}


int deney5(const char *isim, const char *sicil,
           const char *const *ad,
           const double *alpha,
           const double *L0,
           const double *dT)
{
    double *sonuc;
    double sonBoy;
    int i;

    sonuc = (double *)malloc(MALZEME_SAYISI * sizeof(double));

    if (sonuc == NULL) {
        printf("Bellek ayrilamadi!\n");
        return 0;
    }

    tutanakBaslik(isim, sicil, 5, "Boyca Uzama");

    printf("Ilk uzunluk: %.2f m\n", *L0);
    printf("Sicaklik degisimi: %.2f C\n", *dT);

    for (i = 0; i < MALZEME_SAYISI; i++) {

        *(sonuc + i) =
            (*L0) * (*(alpha + i)) * (*dT) * 1000.0;

        sonBoy = (*L0) + (*(sonuc + i) / 1000.0);

        printf("%-12s : DeltaL = %.2f mm, L = %.6f m\n",
               *(ad + i), *(sonuc + i), sonBoy);
    }

    printf("--------------------------------------------\n");

    sonuclariYaz(ad, sonuc, "mm", MALZEME_SAYISI);

    free(sonuc);
    return 1;
}


int deney6(const char *isim, const char *sicil,
           const char *const *ad,
           const double *alpha,
           const double *V0,
           const double *dT)
{
    double *sonuc;
    int i;

    sonuc = (double *)malloc(MALZEME_SAYISI * sizeof(double));

    if (sonuc == NULL) {
        printf("Bellek ayrilamadi!\n");
        return 0;
    }

    tutanakBaslik(isim, sicil, 6, "Hacimce Genlesme");

    printf("Ilk hacim: %.2f m3\n", *V0);
    printf("Sicaklik degisimi: %.2f C\n", *dT);

    for (i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuc + i) =
            (*V0) * 3.0 * (*(alpha + i)) * (*dT) * 1000000.0;
    }

    sonuclariYaz(ad, sonuc, "cm3", MALZEME_SAYISI);

    free(sonuc);
    return 1;
}


int deney7(const char *isim, const char *sicil,
           const char *const *ad,
           const double *k,
           const double *A,
           const double *d,
           const double *T1,
           const double *T2)
{
    double *sonuc;
    int i;

    sonuc = (double *)malloc(MALZEME_SAYISI * sizeof(double));

    if (sonuc == NULL) {
        printf("Bellek ayrilamadi!\n");
        return 0;
    }

    tutanakBaslik(isim, sicil, 7, "Isi Iletimi");

    printf("Alan: %.2f m2\n", *A);
    printf("Kalinlik: %.2f m\n", *d);
    printf("Sicak taraf: %.2f C\n", *T1);
    printf("Soguk taraf: %.2f C\n", *T2);

    for (i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuc + i) =
            (*(k + i)) * (*A) * ((*T1) - (*T2)) / (*d);
    }

    sonuclariYaz(ad, sonuc, "W", MALZEME_SAYISI);

    if (*T1 > *T2)
        printf("Isi sicak taraftan soguk tarafa akar.\n");
    else if (*T1 < *T2)
        printf("Isi soguk taraftan sicak tarafa akar.\n");
    else
        printf("Sicaklik farki olmadigi icin isi iletimi yoktur.\n");

    free(sonuc);
    return 1;
}


int deney8(const char *isim, const char *sicil,
           const char *const *ad,
           const double *c,
           const double *m,
           const double *dT,
           const double *P)
{
    double *sonuc;
    double dakika;
    double kalanSaniye;
    int i;

    sonuc = (double *)malloc(MALZEME_SAYISI * sizeof(double));

    if (sonuc == NULL) {
        printf("Bellek ayrilamadi!\n");
        return 0;
    }

    tutanakBaslik(isim, sicil, 8, "Isitici Suresi");

    printf("Kutle: %.2f kg\n", *m);
    printf("Sicaklik artisi: %.2f C\n", *dT);
    printf("Isitici gucu: %.2f W\n", *P);

    for (i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuc + i) = (*m) * (*(c + i)) * (*dT) / (*P);

        dakika = (int)(*(sonuc + i) / 60.0);
        kalanSaniye = *(sonuc + i) - (dakika * 60.0);

        printf("%-12s : t = %.2f saniye (%d:%.2f)\n",
               *(ad + i), *(sonuc + i),
               (int)dakika, kalanSaniye);
    }

printf("--------------------------------------------\n");

 sonuclariYaz(ad, sonuc, "s", MALZEME_SAYISI);

    free(sonuc);
    return 1;
}


int deney9(const char *isim, const char *sicil,
           const char *const *ad,
           const double *c,
           const double *m1,
           const double *T1,
           const double *m2,
           const double *T2)
{
    double *sonuc;
    int i;

    sonuc = (double *)malloc(MALZEME_SAYISI * sizeof(double));

    if (sonuc == NULL) {
        printf("Bellek ayrilamadi!\n");
        return 0;
    }

    tutanakBaslik(isim, sicil, 9, "Isil Denge (Kalorimetre)");

    printf("Malzeme kutlesi: %.2f kg\n", *m1);
    printf("Malzeme sicakligi: %.2f C\n", *T1);
    printf("Su kutlesi: %.2f kg\n", *m2);
    printf("Su sicakligi: %.2f C\n", *T2);

    for (i = 0; i < MALZEME_SAYISI; i++) {

        *(sonuc + i) =
            ((*m1) * (*(c + i)) * (*T1) +
             (*m2) * C_SU * (*T2)) /
            ((*m1) * (*(c + i)) + (*m2) * C_SU);
    }

    sonuclariYaz(ad, sonuc, "C", MALZEME_SAYISI);

    if (*T1 > *T2)
        printf("Malzeme isi verdi, su isi aldi.\n");
    else if (*T1 < *T2)
        printf("Malzeme isi aldi, su isi verdi.\n");
    else
        printf("Isi alisverisi olmadi.\n");

    free(sonuc);
    return 1;
}


int main(void)
{
    char isim[100];
    char sicil[40];

    int secim;
    int deneySayisi = 0;
    double menuDegeri;

    double m, Q, V, L0, dT;
    double A, d, T1, T2, P, m1, m2;

    printf("============================================\n");
    printf("          ISIL DENEY LABORATUVARI\n");
    printf("============================================\n");

    metinOku("Muhendisin adi soyadi: ", isim, sizeof(isim));
    metinOku("Laboratuvar sicil numarasi: ", sicil, sizeof(sicil));

    do {

        printf("\n============== DENEY MENUSU ==============\n");
        printf("1 - Isi Miktari Deneyi\n");
        printf("2 - Sicaklik Degisimi Deneyi\n");
        printf("3 - Kutle Olcum Deneyi\n");
        printf("4 - Isi Sigasi Deneyi\n");
        printf("5 - Boyca Uzama Deneyi\n");
        printf("6 - Hacimce Genlesme Deneyi\n");
        printf("7 - Isi Iletimi Deneyi\n");
        printf("8 - Isitici Suresi Deneyi\n");
        printf("9 - Isil Denge Deneyi\n");
        printf("0 - Cikis\n");

        menuDegeri = sayiOku("Seciminiz: ");

        if (menuDegeri < 0 || menuDegeri > 9 ||
            menuDegeri != (int)menuDegeri) {
            printf("Gecersiz secim! 0-9 arasinda secim yapiniz.\n");
            continue;
        }

        secim = (int)menuDegeri;

        switch (secim) {

        case 1:
            m = pozitifOku("Kutle (kg): ", 0);
            dT = sayiOku("Sicaklik degisimi (C): ");

            deneySayisi += deney1(isim, sicil, malzemeler,
                                  ozgulIsi, &m, &dT);
            break;

        case 2:
            Q = sayiOku("Isi miktari (J): ");
            m = pozitifOku("Kutle (kg): ", 1);

            deneySayisi += deney2(isim, sicil, malzemeler,
                                  ozgulIsi, &Q, &m);
            break;

        case 3:
            V = pozitifOku("Hacim (m3): ", 0);

            deneySayisi += deney3(isim, sicil, malzemeler,
                                  ozkutle, &V);
            break;

        case 4:
            V = pozitifOku("Hacim (m3): ", 0);

            deneySayisi += deney4(isim, sicil, malzemeler,
                                  ozkutle, ozgulIsi, &V);
            break;

        case 5:
            L0 = pozitifOku("Ilk uzunluk (m): ", 0);
            dT = sayiOku("Sicaklik degisimi (C): ");

            deneySayisi += deney5(isim, sicil, malzemeler,
                                  genlesme, &L0, &dT);
            break;

        case 6:
            V = pozitifOku("Ilk hacim (m3): ", 0);
            dT = sayiOku("Sicaklik degisimi (C): ");

            deneySayisi += deney6(isim, sicil, malzemeler,
                                  genlesme, &V, &dT);
            break;

        case 7:
            A = pozitifOku("Levha alani (m2): ", 0);
            d = pozitifOku("Levha kalinligi (m): ", 1);
            T1 = sayiOku("Sicak taraf sicakligi (C): ");
            T2 = sayiOku("Soguk taraf sicakligi (C): ");

            deneySayisi += deney7(isim, sicil, malzemeler,
                                  iletkenlik, &A, &d, &T1, &T2);
            break;

        case 8:
            m = pozitifOku("Kutle (kg): ", 0);

            do {
                dT = sayiOku("Sicaklik artisi (C): ");

                if (dT < 0) {
                    printf("Sicaklik artisi negatif olamaz.\n");
                }

            } while (dT < 0);

            P = pozitifOku("Isitici gucu (W): ", 1);

            deneySayisi += deney8(isim, sicil, malzemeler,
                                  ozgulIsi, &m, &dT, &P);
            break;

        case 9:

            do {
                m1 = pozitifOku("Malzeme kutlesi (kg): ", 0);
                m2 = pozitifOku("Su kutlesi (kg): ", 0);

                if (m1 == 0 && m2 == 0) {
                    printf("Iki kutle ayni anda sifir olamaz.\n");
                }

            } while (m1 == 0 && m2 == 0);

            T1 = sayiOku("Malzeme sicakligi (C): ");
            T2 = sayiOku("Su sicakligi (C): ");

            deneySayisi += deney9(isim, sicil, malzemeler,
                                  ozgulIsi, &m1, &T1, &m2, &T2);
            break;

        case 0:
            printf("\nProgram kapatiliyor...\n");
            break;
        }

    } while (secim != 0);


    printf("\n============================================\n");
    printf("               OTURUM OZETI\n");
    printf("============================================\n");

    printf("Muhendis: %s\n", isim);
    printf("Sicil No: %s\n", sicil);
    printf("Gerceklestirilen deney sayisi: %d\n", deneySayisi);

    printf("Laboratuvar simülasyonu sona erdi.\n");

    return 0;
}

