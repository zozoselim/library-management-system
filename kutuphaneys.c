// KUTUPHANE YONETIM SISTEMI 

#include <stdio.h>  //giris ve cikis islemleri icin kutuphane
#include <stdlib.h> // genel islemler icin kutuphane
#include <unistd.h> // dosya islemleri icin kutuphane
#include <string.h> // string (karakter) islemleri icin kutuphane
#include <time.h> // zaman islemleri icin kutuphane

#define MAX_KULLANICI 100 // max kullanici sayisi 
#define MAX_KITAP 500 // max kitap sayisi

// ------ STRUCT TANIMLARI ------

// Kullanici bilgilerini tutar
typedef struct {
    // Kullanici bilgileri
    int id; 
    char kullaniciAdi[50]; 
    char sifre[50]; 
    char rol[10]; // admin veya kullanici rolu
} Kullanici;

// Kitap bilgilerini tutar
typedef struct {
    int id;  
    char ad[100]; 
    char yazar[100]; 
    char kategori[50];
    int mevcutMu; // 1=rafta , 0=odunc
} Kitap; 

// Odunc alınan kitap bilgisi
typedef struct {
    int kitapID;
    char kullaniciAdi[50];
    char oduncTarihi[11];
    char iadeTarihi[11];
} Odunc;

// ------ FONKSİYON PROTOTİPLERİ ------

void anaMenu();
void adminGirisi();
void kullaniciGirisi();
void adminPanel();
void kullaniciPanel(char kullaniciAdi[]);
void yeniKullaniciEkle();
void kitapEkle();
void kitapSil();
void kitapGuncelle();
void gecikmeKontrol();
void kitapAra();
void kitapOduncAl(char kullaniciAdi[]);
void kitapIadeEt(char kullaniciAdi[]);
void oduncDurumuGoster(char kullaniciAdi[]);

// ---> ANA MENU
void anaMenu() {
    int secim;
    while (1) {
        printf("\n------ ANA MENU ------\n");
        printf("1. Admin Girisi\n");
        printf("2. Kullanici Girisi\n");
        printf("3. Cikis\n");
        printf("Seciminizi girin: ");
        scanf("%d", &secim);

        // Secime gore ilgili fonksiyonu calistir
        switch (secim) {
            case 1:
                adminGirisi();
                break;
            case 2:
                kullaniciGirisi();
                break;
            case 3:
                printf("Cikis yapiliyor...\n");
                return; // programdan cik
            default:
                printf("Gecersiz secim.\n");
        }
    }
}

// ---> ADMIN GIRISI
void adminGirisi() {

    FILE *fp = fopen("kullanicilar.txt", "r");
    if (fp == NULL) { // dosya acilmazsa hata verir
        printf("Kullanici dosyasi acilmadi!\n");
        return;
    }

    char girilenKullaniciAdi[50], girilenSifre[50];
    printf("\nAdmin kullanici adi: ");
    scanf("%s", girilenKullaniciAdi);
    printf("Sifre: ");
    scanf("%s", girilenSifre);

    Kullanici k;
    int bulundu = 0;

    // Kullanici bilgilerini dosyadan oku ve doğrula
    while (fscanf(fp, "%[^,],%[^,],%s\n", k.kullaniciAdi, k.sifre, k.rol) != EOF) { //EOF dosya sonu demek
        if (strcmp(k.kullaniciAdi, girilenKullaniciAdi) == 0 &&
            strcmp(k.sifre, girilenSifre) == 0 &&
            strcmp(k.rol, "admin") == 0) {
            bulundu = 1; // admin girisi basarili
            break; // donguden cik
        }
    }

    fclose(fp);

    if (bulundu) {
        printf("Admin girisi basarili!\n");
        adminPanel();  // admin paneline yonlendirir
    } else {
        printf("Hatali kullanici adi veya sifre.\n");
    }
}

// ---> KULLANICI GIRISI
void kullaniciGirisi() {

    FILE *fp = fopen("kullanicilar.txt", "r");
    if (fp == NULL) {
        printf("Kullanici dosyasi acilmadi!\n");
        return;
    }

    char girilenKullaniciAdi[50], girilenSifre[50];
    printf("\nKullanici adi: ");
    scanf("%s", girilenKullaniciAdi);
    printf("Sifre: ");
    scanf("%s", girilenSifre);

    Kullanici k;
    int bulundu = 0;

    // Kullanıcı bilgilerini kontrol et
    while (fscanf(fp, "%[^,],%[^,],%s\n", k.kullaniciAdi, k.sifre, k.rol) != EOF) {
        if (strcmp(k.kullaniciAdi, girilenKullaniciAdi) == 0 &&
            strcmp(k.sifre, girilenSifre) == 0 &&
            strcmp(k.rol, "kullanici") == 0) {
            bulundu = 1; // kullanici girisi basarili
            break; // donguden cik
        }
    }

    fclose(fp);

    if (bulundu) {
        printf("Kullanici girisi basarili!\n");
        kullaniciPanel(girilenKullaniciAdi);  // kullanici paneline yonlendirir
    } else {
        printf("Hatali kullanici adi veya sifre.\n");
    }
}

// ---> ADMIN PANELI 
// Adminin kullanici ve kitap islemlerini yapabildigi menu ekrani
void adminPanel() {
    int secim;

    while (1) {
        printf("\n--- ADMIN PANELI ---\n");
        printf("1. Yeni Kullanici Ekle\n");
        printf("2. Kitap Ekle\n");
        printf("3. Kitap Sil\n");
        printf("4. Kitap Guncelle\n");
        printf("5. Geciken Kitaplari Kontrol Et\n");
        printf("6. Ana Menuye Don\n");
        printf("Seciminizi girin: ");
        scanf("%d", &secim);

        // Secilen isleme gore ilgili fonksiyon calistirir
        switch (secim) {
            case 1:
                yeniKullaniciEkle();
                break;
            case 2:
                kitapEkle(); // burada artik fonksiyonu cagiriyoruz
                break;
            case 3:
                kitapSil();
                break;
            case 4:
                kitapGuncelle();
                break;
            case 5:
                gecikmeKontrol();
                break;
            case 6:
                return; // Ana menuye don
            default:
                printf("Gecersiz secim!\n");
        }
    }
}

// ---> KULLANICI PANELI 
// Giris yapan kullanicinin erisebilecegi islemleri gosterir
void kullaniciPanel(char kullaniciAdi[]) {
    int secim;
    while (1) {
        printf("\n--- KULLANICI PANELI ---\n");
        printf("1. Kitap Ara\n");
        printf("2. Kitap Odunc Al\n");
        printf("3. Kitap Iade Et\n");
        printf("4. Odunc Durumunu Gor\n");
        printf("5. Ana Menuye Don\n");
        printf("Seciminizi girin: ");
        scanf("%d", &secim);

        // Kullanicinin sectigi islemi gerceklestir
        switch (secim) {
            case 1:
                kitapAra();
                break;
            case 2:
                kitapOduncAl(kullaniciAdi);
                break;
            case 3:
                kitapIadeEt(kullaniciAdi);
                break;
            case 4:
                oduncDurumuGoster(kullaniciAdi);
                break;
            case 5:
                return; // Ana menuye don
            default:
                printf("Gecersiz secim.\n");
        }
    }
}

// ---> YENI KULLANICI EKLE 
// Admin tarafindan yeni bir kullanici veya admin eklenmesini saglar
void yeniKullaniciEkle() {

    // Sistemdeki mevcut kullanici sayisini sayar
    int sayac = 0;
    FILE *kontrol = fopen("kullanicilar.txt", "r");
    char satir[200];
    while (fgets(satir, sizeof(satir), kontrol)) sayac++;
    fclose(kontrol);

    // Maksimum kullanici sayisina ulasilmissa islemi sonlandir
    if (sayac >= MAX_KULLANICI) {
        printf("Maksimum kullanici sayisina ulasildi!\n");
        return;
    }

    // Dosyayi ekleme modunda acar
    FILE *fp = fopen("kullanicilar.txt", "a");
    if (fp == NULL) {
        printf("Dosya acilamadi.\n");
        return;
    }

    // Yeni kullanici bilgilerini alir
    char yeniAdi[50], yeniSifre[50], rol[10];

    printf("\nYeni kullanici adi: ");
    scanf("%s", yeniAdi);

    printf("Sifre: ");
    scanf("%s", yeniSifre);

    printf("Rol (admin/kullanici): ");
    scanf("%s", rol);

    // Bilgileri dosyaya kaydeder
    fprintf(fp, "%s,%s,%s\n", yeniAdi, yeniSifre, rol);
    fclose(fp);

    printf("Kullanici eklendi.\n");
}

// ------ KITAP ISLEMLERI ------ 

// ---> KITAP EKLE
// Admin tarafindan sisteme yeni kitap eklenmesini saglar
void kitapEkle() {
    int kitapSayac = 0, mevcutID;
    FILE *kontrol = fopen("kitaplar.txt", "r");
    Kitap kontrolKitap;
    int idTekrar = 0;

    printf("\nKitap ID: ");
    scanf("%d", &mevcutID);

    // Mevcut kitaplar dosyasindan ID tekrarini ve kitap sayisini kontrol eder
    char durumStr[20];
    while (fscanf(kontrol, "%d,%[^,],%[^,],%[^,],%[^\n]\n", &kontrolKitap.id, kontrolKitap.ad, kontrolKitap.yazar, kontrolKitap.kategori, durumStr) != EOF) {
        if (kontrolKitap.id == mevcutID) idTekrar = 1; // ID zaten varsa
        kitapSayac++; // kitap sayisini sayar
    }
    fclose(kontrol);

    // Maksimum kitap sayisi asildiysa veya ID zaten varsa islem iptal edilir
    if (kitapSayac >= MAX_KITAP) {
        printf("Maksimum kitap sayisina ulasildi!\n");
        return;
    }
    if (idTekrar) {
        printf("Bu ID'ye sahip kitap zaten var!\n");
        return;
    }

    // Yeni kitap bilgileri alinir
    Kitap k;
    k.id = mevcutID;
    FILE *fp = fopen("kitaplar.txt", "a");
    if (!fp) {
        printf("kitaplar.txt dosyasi acilamadi!\n");
        return;
    }

    // Kullanici girisi ile kitap bilgileri doldurulur
    printf("Kitap Adi: "); getchar(); fgets(k.ad, sizeof(k.ad), stdin); k.ad[strcspn(k.ad, "\n")] = 0;
    printf("Yazar: "); fgets(k.yazar, sizeof(k.yazar), stdin); k.yazar[strcspn(k.yazar, "\n")] = 0;
    printf("Kategori: "); fgets(k.kategori, sizeof(k.kategori), stdin); k.kategori[strcspn(k.kategori, "\n")] = 0;
    k.mevcutMu = 1; // Yeni kitap raftadir

    // Dosyaya kitap bilgileri eklenir
    fprintf(fp, "\n%d,%s,%s,%s,%s\n", k.id, k.ad, k.yazar, k.kategori, k.mevcutMu ? "Raf" : "Oduncte");
    fclose(fp);
    printf("Kitap basariyla eklendi.\n");
}

// ---> KITAP SIL
// Verilen ID'ye sahip kitabi sistemden siler (sadece raftaysa)
void kitapSil() {
    int silinecekID;
    printf("Silinecek kitap ID: ");
    scanf("%d", &silinecekID);

    // Kitaplar.txt dosyasini okuma modunda acar, gecici.txt yazma modunda acar
    FILE *fp = fopen("kitaplar.txt", "r");
    FILE *tmp = fopen("gecici.txt", "w");
    if (!fp || !tmp) {
        printf("Dosya acma hatasi!\n");
        return;
    }

    Kitap k;
    char durumStr[20];
    int bulundu = 0;

    // Tum kitaplari okur ve silinmek istenen ID'deki kitap haric digerlerini gecici dosyaya yazar
    while (fscanf(fp, "%d,%[^,],%[^,],%[^,],%[^\n]\n", &k.id, k.ad, k.yazar, k.kategori, durumStr) != EOF) {
        k.mevcutMu = (strcmp(durumStr, "Raf") == 0) ? 1 : 0;

        if (k.id == silinecekID) {
            bulundu = 1; // silinecek kitap bulundu ama yazilmiyor
            continue;
        }

        // Digere kitaplar gecici dosyaya yazilir
        fprintf(tmp, "%d,%s,%s,%s,%s\n", k.id, k.ad, k.yazar, k.kategori, k.mevcutMu ? "Raf" : "Oduncte");
    }

    // Eski dosya silinir, gecici dosya kitaplar.txt olarak yeniden adlandirilir
    fclose(fp);
    fclose(tmp);
    remove("kitaplar.txt");
    rename("gecici.txt", "kitaplar.txt");

    // Kullaniciya sonuc bildirimi yapilir
    if (bulundu)
        printf("Kitap silindi.\n");
    else
        printf("Kitap bulunamadi.\n");
}

// ---> KITAP GUNCELLE
// Verilen kitap ID'sine sahip kitabin bilgilerini (isim, yazar, kategori, durum) gunceller
void kitapGuncelle() {
    int guncellenecekID;
    printf("Guncellenecek kitap ID: ");
    scanf("%d", &guncellenecekID); // kullanicidan guncellenecek kitabin ID'si alin

    FILE *fp = fopen("kitaplar.txt", "r");           // kitaplarin oldugu dosya okunur
    FILE *tmp = fopen("gecici.txt", "w");            // guncel bilgiler gecici dosyaya yazilir
    if (!fp || !tmp) {
        printf("Dosya acma hatasi!\n");
        return;
    }

    Kitap k;
    char durumStr[20];
    int bulundu = 0;

    // kitaplar.txt dosyasindaki her satir okunur
    while (fscanf(fp, "%d,%[^,],%[^,],%[^,],%[^\n]\n", &k.id, k.ad, k.yazar, k.kategori, durumStr) != EOF) {
        // kitap durumu "Raf" mi "Oduncte" mi kontrol edilir
        k.mevcutMu = (strcmp(durumStr, "Raf") == 0) ? 1 : 0;

        // eger bu kitap ID'si guncellenecek kitap ID'sine esitse
        if (k.id == guncellenecekID) {
            bulundu = 1;
            // yeni bilgiler kullanicidan alinir
            printf("Yeni ad: "); getchar(); fgets(k.ad, sizeof(k.ad), stdin); k.ad[strcspn(k.ad, "\n")] = 0;
            printf("Yeni yazar: "); fgets(k.yazar, sizeof(k.yazar), stdin); k.yazar[strcspn(k.yazar, "\n")] = 0;
            printf("Yeni kategori: "); fgets(k.kategori, sizeof(k.kategori), stdin); k.kategori[strcspn(k.kategori, "\n")] = 0;
            printf("Durum (1=raflarda, 0=odunc): "); scanf("%d", &k.mevcutMu);
        }

        // bilgiler gecici dosyaya yazilir
        fprintf(tmp, "%d,%s,%s,%s,%s\n", k.id, k.ad, k.yazar, k.kategori, k.mevcutMu ? "Raf" : "Oduncte");
    }

    // dosyalar kapatilir ve kitaplar.txt guncellenir
    fclose(fp);
    fclose(tmp);
    remove("kitaplar.txt");
    rename("gecici.txt", "kitaplar.txt");

    // kullaniciya bilgi verilir
    if (bulundu)
        printf("Kitap guncellendi.\n");
    else
        printf("Kitap bulunamadi.\n");
}

// ---> GECIKME KONTROL
// Gecikmis (iade tarihi bugunden once olan) kitaplari listeler
void gecikmeKontrol() {
    FILE *fp = fopen("odunc_kayitlari.txt", "r"); // odunc kayitlari dosyasini ac
    if (!fp) {
        printf("Odunc kayitlari dosyasi bulunamadi.\n");
        return;
    }

    time_t simdi = time(NULL); // suanki zamani al
    struct tm *bugun = localtime(&simdi); // yerel zamana cevir

    Odunc o;
    char satir[200];
    int bulundu = 0;

    printf("\n--- Geciken Kitaplar ---\n");
    while (fgets(satir, sizeof(satir), fp)) {
        // Dosyadaki her satiri ayir: kitapID, kullaniciAdi, oduncTarihi, iadeTarihi
        sscanf(satir, "%d,%[^,],%[^,],%s", &o.kitapID, o.kullaniciAdi, o.oduncTarihi, o.iadeTarihi);

        // Tarih bilgisini gun, ay, yil seklinde ayir
        int gun, ay, yil;
        if (sscanf(o.iadeTarihi, "%d/%d/%d", &gun, &ay, &yil) != 3) continue;

        // Iade tarihini struct tm yapisina aktar
        struct tm iadeTarih = {0};
        iadeTarih.tm_mday = gun;
        iadeTarih.tm_mon = ay - 1;      // tm_mon 0-11 arasinda olur
        iadeTarih.tm_year = yil - 1900; // tm_year 1900'den itibaren sayar

        // Iade zamanini time_t formatina cevir
        time_t iadeZamani = mktime(&iadeTarih);

        // Iade zamani bugunden onceyse gecikmistir
        if (difftime(simdi, iadeZamani) > 0) {
            printf("Kitap ID: %d | Kullanici: %s | Iade Tarihi: %s\n",
                   o.kitapID, o.kullaniciAdi, o.iadeTarihi);
            bulundu = 1;
        }
    }

    // Eger hic gecikme yoksa bilgi ver
    if (!bulundu)
        printf("Geciken kitap bulunmamaktadir.\n");

    fclose(fp); // dosyayi kapat
}

// ---> KITAP ARA  
// Kullanicinin girdigi kitap adi, yazar ya da kategoriye gore kitaplari arar ve uygun olanlari listeler.
void kitapAra() {
    FILE *fp = fopen("kitaplar.txt", "r");
    if (fp == NULL) {
        printf("Kitap dosyasi acilamadi.\n");
        return;
    }

    char aramaSatiri[300];
    printf("Kitap adi, yazar veya kategori girin (virgulle ayirabilirsiniz): ");
    while (getchar() != '\n'); // input tamponunu temizle (scanf sonrasi)
    fgets(aramaSatiri, sizeof(aramaSatiri), stdin);
    aramaSatiri[strcspn(aramaSatiri, "\n")] = 0; // satir sonu karakterini sil

    // Arama terimlerini virgule gore ayir (max 3 terim desteklenir)
    char *terimler[3] = { NULL, NULL, NULL };
    int terimSayisi = 0;
    char *parca = strtok(aramaSatiri, ",");

    while (parca != NULL && terimSayisi < 3) {
        while (*parca == ' ') parca++; // bastaki bosluklari temizle
        terimler[terimSayisi++] = parca;
        parca = strtok(NULL, ",");
    }

    Kitap k;
    char durumStr[20];
    int bulundu = 0;
    printf("\n--- Arama Sonuclari ---\n");

    // Dosyadaki kitaplari satir satir oku ve eslesenleri kontrol et
    while (fscanf(fp, "%d,%[^,],%[^,],%[^,],%[^\n]\n", &k.id, k.ad, k.yazar, k.kategori, durumStr) != EOF) {
        k.mevcutMu = (strcmp(durumStr, "Raf") == 0); // kitap rafta mi?

        int eslesme = 0;
        for (int i = 0; i < terimSayisi; i++) {
            // Kitap adi, yazar veya kategori ile arama terimlerinden biri eslesirse
            if ((strstr(k.ad, terimler[i]) || strstr(k.yazar, terimler[i]) || strstr(k.kategori, terimler[i]))) {
                eslesme = 1;
                break;
            }
        }

        // Eslesme varsa kitabi yazdir
        if (eslesme) {
            printf("ID: %d | Ad: %s | Yazar: %s | Kategori: %s | Durum: %s\n",
                   k.id, k.ad, k.yazar, k.kategori, k.mevcutMu ? "Raflarda" : "Odunc");
            bulundu = 1;
        }
    }

    // Hic eslesen kitap yoksa bilgi ver
    if (!bulundu)
        printf("Eslesen kitap bulunamadi.\n");

    fclose(fp); // dosyayi kapat
}

// ---> KITAP ODUNC AL  
// Kullanicidan kitap ID'si alir, kitap raftaysa onu odunc verir ve 15 gun sonra iade tarihi belirler.
void kitapOduncAl(char kullaniciAdi[]) {
    int kitapID;
    printf("Odunc alinacak kitap ID: ");
    scanf("%d", &kitapID);

    // Kullanicinin halihazirda kac kitap aldigini saymak icin
    int sayac = 0;
    Odunc o;
    char satir[200];

    // Odunc kayitlari dosyasini okuruz
    FILE *fp = fopen("odunc_kayitlari.txt", "r");
    if (fp != NULL) {
        while (fgets(satir, sizeof(satir), fp)) {
            char oduncKullaniciAdi[50];
            // Dosyadan satir satir veri cekip kullanici adini karsilastiririz
            sscanf(satir, "%d,%[^,],%[^,],%s", &o.kitapID, oduncKullaniciAdi, o.oduncTarihi, o.iadeTarihi);
            if (strcmp(oduncKullaniciAdi, kullaniciAdi) == 0)
                sayac++;
        }
        fclose(fp);
    }

    // Kullanici zaten 3 kitap aldiysa yeni kitap alamaz
    if (sayac >= 3) {
        printf("En fazla 3 kitap odunc alabilirsiniz.\n");
        return;
    }

    // Kitaplar dosyasini ac ve odunc verilecek kitabi bul
    FILE *kitapDosya = fopen("kitaplar.txt", "r");
    FILE *gecici = fopen("gecici.txt", "w"); // Guncelleme icin gecici dosya kullanilir
    Kitap k;
    char durumStr[20];
    int bulundu = 0;

    while (fscanf(kitapDosya, "%d,%[^,],%[^,],%[^,],%[^\n]\n", &k.id, k.ad, k.yazar, k.kategori, durumStr) != EOF) {
        // Kitap rafta mi?
        k.mevcutMu = (strcmp(durumStr, "Raf") == 0);
        // İstenen ID'deki kitap raftaysa odunc verilir
        if (k.id == kitapID && k.mevcutMu == 1) {
            bulundu = 1;
            k.mevcutMu = 0; // Kitap artik rafta degil
        }
        // Guncellenmis bilgileri gecici dosyaya yazariz
        fprintf(gecici, "%d,%s,%s,%s,%s\n", k.id, k.ad, k.yazar, k.kategori, k.mevcutMu ? "Raf" : "Oduncte");
    }

    fclose(kitapDosya);
    fclose(gecici);
    remove("kitaplar.txt"); // Eski dosya silinir
    rename("gecici.txt", "kitaplar.txt"); // Gecici dosya asil dosya olarak yeniden adlandirilir

    if (!bulundu) {
        printf("Kitap bulunamadi veya zaten odunc alindi.\n");
        return;
    }

    // su anki taih alinir
    time_t simdi = time(NULL);
    struct tm *tarih = localtime(&simdi);

    char oduncTarihi[11], iadeTarihi[11];
    strftime(oduncTarihi, sizeof(oduncTarihi), "%d/%m/%Y", tarih); //odunc alinma tarihi
    // 15 gun sonra iade tarihi hesaplanir
    tarih->tm_mday += 15;
    mktime(tarih); // Tarihi normalize eder
    strftime(iadeTarihi, sizeof(iadeTarihi), "%d/%m/%Y", tarih);

    // Odunc kaydi dosyasina yeni kayit eklenir
    FILE *odunc = fopen("odunc_kayitlari.txt", "a");
    fprintf(odunc, "%d,%s,%s,%s\n", kitapID, kullaniciAdi, oduncTarihi, iadeTarihi);
    fclose(odunc);

    // Bilgilendirme
    printf("Kitap odunc alindi.\n");
    printf("Iade tarihi: %s | (15 gun icerisinde iade edilmeli)\n", iadeTarihi);
}

// ---> KITAP IADE ET  
// Kullanıcıdan kitap ID'si alır. Eğer bu kullanıcı bu kitabı ödünç aldıysa
// 1. Idunc kaydini siler
// 2. Kitabı tekrar "raflarda" olarak isaretler
void kitapIadeEt(char kullaniciAdi[]) {
    int kitapID;
    printf("Iade edilecek kitap ID: ");
    scanf("%d", &kitapID);

    // Once odunc_kayitlari.txt dosyasından ilgili kitabi bu kullanici odunc almıs mi kontrol ederiz
    FILE *okuma = fopen("odunc_kayitlari.txt", "r");
    FILE *yazma = fopen("gecici.txt", "w");  // Guncelleme icin gecici dosya
    Odunc o;
    int bulundu = 0;  // Kitap bulundu mu kontrolu
    char satir[200], oduncKullaniciAdi[50];

    // Odunc kayitlarini satir satir kontrol ederiz
    while (fgets(satir, sizeof(satir), okuma)) {
        sscanf(satir, "%d,%[^,],%[^,],%s", &o.kitapID, oduncKullaniciAdi, o.oduncTarihi, o.iadeTarihi);

        // Eger bu satir iade edilmek istenen kitap ve kullaniciya aitse, dosyaya tekrar yazmayiz (silmiş oluruz)
        if (o.kitapID == kitapID && strcmp(oduncKullaniciAdi, kullaniciAdi) == 0) {
            bulundu = 1;
            continue;  // Satiri atla
        }

        // Diger odunc kayitlarini aynen yeni dosyaya yazariz
        fprintf(yazma, "%d,%s,%s,%s\n", o.kitapID, oduncKullaniciAdi, o.oduncTarihi, o.iadeTarihi);
    }

    fclose(okuma);
    fclose(yazma);

    // Eski dosyayi silip gecici dosyayi onun yerine koyariz
    remove("odunc_kayitlari.txt");
    rename("gecici.txt", "odunc_kayitlari.txt");

    // Eger kullanici bu kitabi hic odunc almamissa
    if (!bulundu) {
        printf("Bu kitap sizin tarafinizdan odunc alinmamis.\n");
        return;
    }

    // Kitap rafta olarak isaretlenmeli
    FILE *kitap = fopen("kitaplar.txt", "r");
    FILE *tmp = fopen("gecici.txt", "w");
    Kitap k;
    char durumStr[20];

    // Kitaplar dosyasinda kitap ID'si esleseni bul ve "Raf" olarak isaretle
    while (fscanf(kitap, "%d,%[^,],%[^,],%[^,],%[^\n]\n", &k.id, k.ad, k.yazar, k.kategori, durumStr) != EOF) {
        k.mevcutMu = (strcmp(durumStr, "Raf") == 0) ? 1 : 0;

        if (k.id == kitapID) {
            k.mevcutMu = 1;  // Kitap rafta artık
        }

        // Guncel kitap bilgilerini gecici dosyaya yazariz
        fprintf(tmp, "%d,%s,%s,%s,%s\n",
                k.id, k.ad, k.yazar, k.kategori, k.mevcutMu ? "Raf" : "Oduncte");
    }

    fclose(kitap);
    fclose(tmp);
    remove("kitaplar.txt");
    rename("gecici.txt", "kitaplar.txt");

    printf("Kitap iade edildi.\n");
}

// ---> ODUNC DURUMU GOSTER  
// Giris yapan kullanicinin uzerinde hangi kitaplar varsa ve iade tarihleri ne zaman onu gosterir.
void oduncDurumuGoster(char kullaniciAdi[]) {
    FILE *fp = fopen("odunc_kayitlari.txt", "r");  // Odunc kayitlari dosyasini okuma modunda ac
    if (fp == NULL) {
        printf("Odunc kaydi yok.\n");  // Eger dosya acilamazsa bilgi ver
        return;
    }

    Odunc o;
    int bulundu = 0;  // Kullaniciya ait odunc kaydi olup olmadigini takip eder
    printf("\n--- Odunc Alinan Kitaplar ---\n");
    char satir[200], oduncKullaniciAdi[50];

    // Dosyadaki her satiri satir satir oku
    while (fgets(satir, sizeof(satir), fp)) {
        // Satiri parcalayarak struct'a aktar
        sscanf(satir, "%d,%[^,],%[^,],%s", &o.kitapID, oduncKullaniciAdi, o.oduncTarihi, o.iadeTarihi);

        // Eger bu kayit giris yapan kullaniciya aitse ekrana yazdir
        if (strcmp(oduncKullaniciAdi, kullaniciAdi) == 0) {
            printf("Kitap ID: %d | Alis: %s | Iade: %s\n", o.kitapID, o.oduncTarihi, o.iadeTarihi);
            bulundu = 1;
        }
    }

    // Eger hic kayit yoksa bilgi ver
    if (!bulundu)
        printf("Uzerinizde kitap bulunmamaktadir.\n");

    fclose(fp);  // Dosyayi kapat
}

// ------ ANA FONKSIYON ------
// Programin calismasini baslatan ana giris noktasi
// Kullanici ana menu ile karsilasir.
int main() {
    anaMenu(); // Ana menu fonksiyonu cagrilir
    return 0;  // Program basariyla sonlanir
}




