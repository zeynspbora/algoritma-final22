# algoritma-final22/*
 * Algoritma ve Programlama - Grup Odevi
 * CPU Surec Zamanlayici Simulasyonu (FCFS, SJF, Round Robin)
 *
 * Kurallar: sadece stdio.h, struct yok, malloc/free yok.
 * Hazirlayan: Zeynep Bora (tek kisilik grup)
 * Surec verisi PARALEL DIZILERLE tutulur: gelis[i], cpu[i], bitis[i] ...
 * (i. indeks ayni surece aittir; surec numarasi = i + 1)
 *
 * IZIN VERILEN GLOBAL DEGISKENLER (toplam 6, hepsi Gantt semasi ile ilgili):
 *   ganttId[], ganttBas[], ganttBit[]  -> Gantt bloklari
 *   ganttSay                           -> blok sayaci
 *   baglamSayisi                       -> baglam degisimi sayaci
 *   sonSurec                           -> en son calisan surec (baglam degisimi icin)
 */
#include <stdio.h>

#define MAX_SUREC 10     /* en fazla surec sayisi   */
#define MAX_BLOK  500    /* en fazla Gantt blok sayisi */
#define BOS       -1     /* Gantt'ta bosta blogunun kimligi */

/* ---------------- GLOBAL DEGISKENLER ---------------- */
int ganttId[MAX_BLOK];   /* blok hangi surece ait (-1 = bosta) */
int ganttBas[MAX_BLOK];  /* blok baslangic zamani */
int ganttBit[MAX_BLOK];  /* blok bitis zamani */
int ganttSay = 0;        /* simdiye kadar eklenen blok sayisi */
int baglamSayisi = 0;    /* baglam degisimi sayaci */
int sonSurec = -1;       /* son calisan surec (-1: henuz hicbiri) */

/* ---------------- YARDIMCI FONKSIYONLAR ---------------- */

/* Yazan: Zeynep Bora
   Ne yapar: Iki sayidan kucugunu DEGERLE aktarim ile dondurur (by-value ornegi). */
int enKucuk(int a, int b)
{
    if (a < b)
        return a;
    return b;
}

/* Yazan: Zeynep Bora
   Ne yapar: Iki tamsayinin degerini ADRESLE aktarim ile yer degistirir (by-reference). */
void takas(int *a, int *b)
{
    int gecici = *a;
    *a = *b;
    *b = gecici;
}

/* Yazan: Zeynep Bora
   Ne yapar: Kac kez cagrildigini sayar. static lokal degisken: KAPSAMI sadece bu
   fonksiyon, OMRU ise programin sonuna kadar. Algoritma sira numarasi icin kullanilir. */
int algoritmaSirasi(void)
{
    static int sayac = 0;
    sayac++;
    return sayac;
}

/* Yazan: Zeynep Bora
   Ne yapar: Surec sayisini, quantum degerini ve her surecin geliş / CPU suresini
   klavyeden okur. n ve quantum pointer ile geri verilir; diziler zaten adresle gecer. */
void veriOku(int *n, int *quantum, int gelis[], int cpu[])
{
    int i;
    printf("Surec sayisi (1-%d): ", MAX_SUREC);
    scanf("%d", n);
    while (*n < 1 || *n > MAX_SUREC) {
        printf("Gecersiz. Tekrar girin (1-%d): ", MAX_SUREC);
        scanf("%d", n);
    }
    for (i = 0; i < *n; i++) {
        printf("P%d icin gelis zamani ve CPU suresi: ", i + 1);
        scanf("%d %d", &gelis[i], &cpu[i]);
    }
    printf("Round Robin zaman dilimi (quantum): ");
    scanf("%d", quantum);
    while (*quantum < 1) {
        printf("Quantum en az 1 olmali: ");
        scanf("%d", quantum);
    }
}

/* Yazan: Zeynep Bora
   Ne yapar: Her algoritmadan once global degiskenleri ve Gantt sayaclarini sifirlar. */
void sifirla(void)
{
    ganttSay = 0;
    baglamSayisi = 0;
    sonSurec = -1;
}

/* Yazan: Zeynep Bora
   Ne yapar: Gantt semasina bir blok ekler. Surec blogu, kendinden onceki SON SUREC
   blogundan farkliysa baglam degisimini 1 artirir. Ilk surec ve bosta bloklari sayilmaz. */
void bloguEkle(int id, int bas, int bit)
{
    if (ganttSay >= MAX_BLOK)
        return;
    ganttId[ganttSay] = id;
    ganttBas[ganttSay] = bas;
    ganttBit[ganttSay] = bit;
    ganttSay++;

    if (id != BOS) {
        if (sonSurec != -1 && sonSurec != id)
            baglamSayisi++;
        sonSurec = id;
    }
}

/* Yazan: Zeynep Bora
   Ne yapar: Gantt semasini yazdirir. Her satirda en fazla 6 blok bulunur. */
void ganttYazdir(void)
{
    int i;
    printf("Gantt: ");
    for (i = 0; i < ganttSay; i++) {
        if (ganttId[i] == BOS)
            printf("[BOS %d-%d] ", ganttBas[i], ganttBit[i]);
        else
            printf("[P%d %d-%d] ", ganttId[i] + 1, ganttBas[i], ganttBit[i]);
        if ((i + 1) % 6 == 0 && i + 1 < ganttSay)
            printf("\n       ");
    }
    printf("\n");
}

/* Yazan: Zeynep Bora
   Ne yapar: Bitis zamanindan donus ve bekleme surelerini hesaplar.
   donus = bitis - gelis ; bekleme = donus - cpu. donus[] ve bekleme[] cagirandaki
   dizilerdir (adresle gecer), bu yuzden fonksiyon onlari doldurabilir. */
void sonucHesapla(int n, int gelis[], int cpu[], int bitis[], int donus[], int bekleme[])
{
    int i;
    for (i = 0; i < n; i++) {
        donus[i] = bitis[i] - gelis[i];
        bekleme[i] = donus[i] - cpu[i];
    }
}

/* Yazan: Zeynep Bora
   Ne yapar: Sonuc tablosunu surec numarasi sirasiyla yazdirir. */
void tabloYazdir(int n, int gelis[], int cpu[], int bitis[], int donus[], int bekleme[])
{
    int i;
    printf("\nSurec  Gelis  CPU  Bitis  Donus  Bekleme\n");
    for (i = 0; i < n; i++)
        printf("P%-5d %5d %4d %6d %6d %8d\n", i + 1, gelis[i], cpu[i], bitis[i], donus[i], bekleme[i]);
}

/* Yazan: Zeynep Bora
   Ne yapar: Ortalama bekleme ve ortalama donus suresini hesaplar. return yalnizca TEK
   deger dondurebildigi icin iki sonuc POINTER parametrelerle (ortBek, ortDon) geri verilir. */
void ortalamalar(int n, int donus[], int bekleme[], double *ortBek, double *ortDon)
{
    int i;
    int topBek = 0, topDon = 0;
    for (i = 0; i < n; i++) {
        topBek += bekleme[i];
        topDon += donus[i];
    }
    *ortBek = (double)topBek / n;
    *ortDon = (double)topDon / n;
}

/* Yazan: Zeynep Bora
   Ne yapar: Bir algoritmanin ozetini (ortalamalar ve baglam degisimi) yazdirir. */
void ozetYazdir(double ortBek, double ortDon)
{
    printf("\nOrtalama bekleme suresi : %.2f\n", ortBek);
    printf("Ortalama donus suresi   : %.2f\n", ortDon);
    printf("Baglam degisimi sayisi  : %d\n", baglamSayisi);
}

/* Yazan: Zeynep Bora
   Ne yapar: Bir algoritmayi bastan sona raporlar: baslik, Gantt, tablo, ozet.
   Ortalama bekleme suresini cagirana pointer ile geri verir (karsilastirma icin). */
void raporla(const char ad[], int n, int gelis[], int cpu[], int bitis[], double *ortBek)
{
    int donus[MAX_SUREC];
    int bekleme[MAX_SUREC];
    double ortDon;

    printf("\n=== %d. ALGORITMA: %s ===\n", algoritmaSirasi(), ad);
    sonucHesapla(n, gelis, cpu, bitis, donus, bekleme);
    ganttYazdir();
    tabloYazdir(n, gelis, cpu, bitis, donus, bekleme);
    ortalamalar(n, donus, bekleme, ortBek, &ortDon);
    ozetYazdir(*ortBek, ortDon);
}

/* ---------------- ALGORITMALAR ---------------- */

/* Yazan: Zeynep Bora
   Ne yapar: FCFS. Surecleri gelis zamanina (esitse numarasina) gore siralar ve
   her birini kesintisiz calistirir. Siralama icin sira[] indeks dizisi kullanilir;
   boylece paralel diziler (gelis, cpu) yer degistirmez ve tutarli kalir. */
void fcfs(int n, int gelis[], int cpu[], int bitis[])
{
    int sira[MAX_SUREC];
    int i, j, saat = 0;

    for (i = 0; i < n; i++)
        sira[i] = i;

    /* kabarcik siralamasi: gelis, esitse indeks kucuk olan once */
    for (i = 0; i < n - 1; i++)
        for (j = 0; j < n - 1 - i; j++)
            if (gelis[sira[j]] > gelis[sira[j + 1]])
                takas(&sira[j], &sira[j + 1]);

    for (i = 0; i < n; i++) {
        int p = sira[i];
        if (saat < gelis[p]) {              /* CPU bosta */
            bloguEkle(BOS, saat, gelis[p]);
            saat = gelis[p];
        }
        bloguEkle(p, saat, saat + cpu[p]);
        saat += cpu[p];
        bitis[p] = saat;
    }
}

/* Yazan: Zeynep Bora
   Ne yapar: SJF (kesintisiz). CPU bosaldiginda gelmis ve bitmemis surecler arasindan
   CPU suresi en kisa olani secer. Esitlikte gelis zamani erken, o da esitse numarasi
   kucuk olan secilir. */
void sjf(int n, int gelis[], int cpu[], int bitis[])
{
    int bitti[MAX_SUREC];
    int i, saat = 0, bitenSay = 0;

    for (i = 0; i < n; i++)
        bitti[i] = 0;

    while (bitenSay < n) {
        int secilen = -1;
        for (i = 0; i < n; i++) {
            if (bitti[i] == 0 && gelis[i] <= saat) {
                if (secilen == -1 ||
                    cpu[i] < cpu[secilen] ||
                    (cpu[i] == cpu[secilen] && gelis[i] < gelis[secilen]))
                    secilen = i;   /* i artan gezildigi icin son esitlik: kucuk numara korunur */
            }
        }

        if (secilen == -1) {                /* hicbiri gelmemis: CPU bosta */
            int enErken = -1;
            for (i = 0; i < n; i++)
                if (bitti[i] == 0 && (enErken == -1 || gelis[i] < enErken))
                    enErken = gelis[i];
            bloguEkle(BOS, saat, enErken);
            saat = enErken;
        } else {
            bloguEkle(secilen, saat, saat + cpu[secilen]);
            saat += cpu[secilen];
            bitis[secilen] = saat;
            bitti[secilen] = 1;
            bitenSay++;
        }
    }
}

/* Yazan: Zeynep Bora
   Ne yapar: Round Robin. P1..Pn dairesel dolasilir; sirasi gelen surec gelmis ve
   bitmemisse en fazla quantum kadar calisir, degilse atlanir. Bir turda hic surec
   calismadiysa saat en erken gelise ilerletilir, bosta blogu eklenir, tur P1'den baslar.
   kalan[] dizisi cpu[] dizisinin KOPYASIDIR; boylece orijinal cpu[] bozulmaz. */
void roundRobin(int n, int gelis[], int cpu[], int bitis[], int quantum)
{
    int kalan[MAX_SUREC];
    int i, saat = 0, bitenSay = 0;

    for (i = 0; i < n; i++)
        kalan[i] = cpu[i];

    while (bitenSay < n) {
        int calisti = 0;                    /* bu turda en az bir surec calistı mi? */
        for (i = 0; i < n; i++) {
            if (kalan[i] > 0 && gelis[i] <= saat) {
                int sure = enKucuk(quantum, kalan[i]);
                bloguEkle(i, saat, saat + sure);
                saat += sure;
                kalan[i] -= sure;
                if (kalan[i] == 0) {
                    bitis[i] = saat;
                    bitenSay++;
                }
                calisti = 1;
            }
        }
        if (calisti == 0 && bitenSay < n) { /* tur bos gecti: CPU bosta */
            int enErken = -1;
            for (i = 0; i < n; i++)
                if (kalan[i] > 0 && (enErken == -1 || gelis[i] < enErken))
                    enErken = gelis[i];
            bloguEkle(BOS, saat, enErken);
            saat = enErken;
        }
    }
}

/* Yazan: Zeynep Bora
   Ne yapar: Uc algoritmanin ortalama bekleme surelerini yan yana yazar ve en dusugunu
   belirtir. Esitlikte FCFS, SJF, Round Robin sirasiyla ilki secilir (katı < kullanilir). */
void karsilastir(double bFcfs, double bSjf, double bRr)
{
    printf("\n=== KARSILASTIRMA (ortalama bekleme suresi) ===\n");
    printf("FCFS        : %.2f\n", bFcfs);
    printf("SJF         : %.2f\n", bSjf);
    printf("Round Robin : %.2f\n", bRr);

    if (bSjf < bFcfs && bSjf <= bRr)
        printf("En dusuk: SJF\n");
    else if (bRr < bFcfs && bRr < bSjf)
        printf("En dusuk: Round Robin\n");
    else
        printf("En dusuk: FCFS\n");
}

/* ---------------- ANA PROGRAM ---------------- */

/* Yazan: Zeynep Bora
   Ne yapar: Veriyi bir kez okur; ayni veriyle once FCFS, sonra SJF, sonra Round Robin
   calistirir; her birinden once sistemi sifirlar; sonunda karsilastirir. */
int main(void)
{
    int gelis[MAX_SUREC], cpu[MAX_SUREC], bitis[MAX_SUREC];
    int n, quantum;
    double bFcfs, bSjf, bRr;

    veriOku(&n, &quantum, gelis, cpu);

    sifirla();
    fcfs(n, gelis, cpu, bitis);
    raporla("FCFS", n, gelis, cpu, bitis, &bFcfs);

    sifirla();
    sjf(n, gelis, cpu, bitis);
    raporla("SJF", n, gelis, cpu, bitis, &bSjf);

    sifirla();
    roundRobin(n, gelis, cpu, bitis, quantum);
    raporla("Round Robin", n, gelis, cpu, bitis, &bRr);

    karsilastir(bFcfs, bSjf, bRr);
    return 0;
}
