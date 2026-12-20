#include <stdio.h>

#define MUSTERI_SAYISI 5

typedef struct {
    const char *ad;
    int islem_suresi;
} Musteri;

/* Tum musterilerin gelis zamani 0 kabul edilir. */
static void sonuclari_goster(const char *baslik,
                             const Musteri musteriler[],
                             const int sira[]) {
    int zaman = 0;
    int toplam_bekleme = 0;
    int toplam_tamamlanma = 0;
    int i;

    printf("\n=== %s ===\n", baslik);
    printf("%-10s %10s %10s %12s\n",
           "Musteri", "Islem", "Bekleme", "Tamamlanma");

    for (i = 0; i < MUSTERI_SAYISI; i++) {
        int indeks = sira[i];
        int sure = musteriler[indeks].islem_suresi;
        int bekleme = zaman;

        zaman += sure;
        toplam_bekleme += bekleme;
        toplam_tamamlanma += zaman;
        printf("%-10s %10d %10d %12d\n",
               musteriler[indeks].ad, sure, bekleme, zaman);
    }

    printf("Ortalama bekleme: %.2f dk\n",
           (double)toplam_bekleme / MUSTERI_SAYISI);
    printf("Ortalama tamamlanma: %.2f dk\n",
           (double)toplam_tamamlanma / MUSTERI_SAYISI);

    printf("Islem zaman cizelgesi: ");
    zaman = 0;
    for (i = 0; i < MUSTERI_SAYISI; i++) {
        int indeks = sira[i];
        int bitis = zaman + musteriler[indeks].islem_suresi;
        printf("[%d-%d: %s] ", zaman, bitis, musteriler[indeks].ad);
        zaman = bitis;
    }
    printf("\n");
}

int main(void) {
    const Musteri musteriler[MUSTERI_SAYISI] = {
        {"Ali", 5}, {"Ayse", 2}, {"Mehmet", 8},
        {"Elif", 3}, {"Can", 4}
    };
    int fcfs[MUSTERI_SAYISI];
    int sjf[MUSTERI_SAYISI];
    int i, j;

    /* FCFS: Kayit sirasi gelis sirasidir. */
    for (i = 0; i < MUSTERI_SAYISI; i++) {
        fcfs[i] = i;
        sjf[i] = i;
    }

    /* SJF: Sureye gore sirala. Esit surelerde gelis sirasi korunur. */
    for (i = 1; i < MUSTERI_SAYISI; i++) {
        int secilen = sjf[i];
        j = i - 1;
        while (j >= 0 &&
               musteriler[sjf[j]].islem_suresi >
               musteriler[secilen].islem_suresi) {
            sjf[j + 1] = sjf[j];
            j--;
        }
        sjf[j + 1] = secilen;
    }

    printf("BANKA ISLEM SIRALAMA SIMULASYONU\n");
    printf("Gelis zamani: Tum musteriler icin 0 dk\n");
    printf("Sureler dakika cinsindendir.\n");
    sonuclari_goster("FCFS - Gelis sirasi", musteriler, fcfs);
    sonuclari_goster("SJF - En kisa islem once", musteriler, sjf);
    return 0;
}
