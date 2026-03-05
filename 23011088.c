#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MIN_PUAN 0
#define MAX_PUAN 100
#define OGRENCI_NO_UZUNLUK 8
#define MAX_AD_UZUNLUK 49
#define MAX_SOYAD_UZUNLUK 49
#define MAX_OGRENCI_NO 9
#define MAX_ETIKET_NO 20
#define MAX_TARIH 11

typedef struct Yazar {
    int yazarID;
    char ad[50];
    char soyad[50];
    struct Yazar* next;
} Yazar;

typedef struct Ogrenci {
    char numara[MAX_OGRENCI_NO];
    char isim[MAX_AD_UZUNLUK + 1];
    char soyisim[MAX_SOYAD_UZUNLUK + 1];
    int puan;
    struct Ogrenci* sonraki;
    struct Ogrenci* onceki;
} Ogrenci;

typedef struct Kitap {
    char isim[50];
    char isbn[14];
    int adet;
    struct Kitap* sonraki;
    struct KitapOrnegi* ornekler;
} Kitap;

typedef struct KitapOrnegi {
    char etiketNo[20];
    char oduncDurumu[20];
    char oduncAlmaTarihi[11];
    char iadeTarihi[11];
    struct KitapOrnegi* sonraki;
} KitapOrnegi;

typedef struct KitapYazar {
    char isbn[14];
    int yazarID;
} KitapYazar;

typedef struct OduncIslem {
    char ogrenciNo[MAX_OGRENCI_NO];
    char etiketNo[MAX_ETIKET_NO];
    int islemTuru;
    char tarih[MAX_TARIH];
    struct OduncIslem* sonraki;
} OduncIslem;

typedef int (*YazarIDKontrolFonksiyonu)(Yazar* head, int yazarID);

Kitap* yeniKitap(char* isim, char* isbn, int adet);
KitapOrnegi* yeniOrnek(char* isbn, int sira);

Yazar*yeniYazarOlustur(int yazarID, const char* ad, const char* soyad);
Yazar* yazarBul(Yazar* head, int yazarID);
Yazar* yazarEkle(Yazar** head, const char* ad, const char* soyad);

Ogrenci* yeniOgrenciOlustur(const char* numara, const char* isim, const char* soyisim);
Ogrenci* ogrenciAra(Ogrenci* baslangic, const char* numara);
Ogrenci* ekle(Ogrenci** baslangic, const char* numara, const char* isim, const char* soyisim);

//YAZAR İÇİN FUNCS
void yazarlariDosyayaKaydet(Yazar* head);
void yazarListesiniTemizle(Yazar** head);
void yazarlariDosyadanYukle(Yazar** head);
void yazarSil(Yazar** head, int yazarID);
void yazarGuncelle(Yazar** head, int yazarID, const char* yeniAd, const char* yeniSoyad);
void yazarBilgisiGoruntule(Yazar* baslangic, KitapYazar* iliskiler, int iliskiSayisi, Kitap* kitapListesi);
int yazarGirisKontrolu(Yazar* head, int yazarID, YazarIDKontrolFonksiyonu kontrolFonksiyonu);
int yazarIDKontrol(Yazar* head, int yazarID);
void yazarEklemeIslemi(Yazar** head);
void yazarSilmeIslemi(Yazar** head);
void yazarGuncellemeIslemi(Yazar** head);
void yazarProgramDongusu(Yazar** head, KitapYazar* iliskiler, int iliskiSayisi, Kitap* kitapListesi);

//ÖĞRENCİ İÇİN FUNCS
int numaraKontrol(Ogrenci* baslangic, const char* numara);
int puanKontrol(int puan);
void kaydet(Ogrenci* baslangic);
void yukle(Ogrenci** baslangic);
void sil(Ogrenci** baslangic, const char* numara);
void guncelle(Ogrenci** baslangic, const char* numara, const char* yeniIsim, const char* yeniSoyisim);
void listele(Ogrenci* baslangic);
void ogrenciEklemeIslemi(Ogrenci** baslangic);
void ogrenciSilmeIslemi(Ogrenci** baslangic);
void ogrenciGuncellemeIslemi(Ogrenci** baslangic);
void ogrenciBilgisiGoruntule(Ogrenci* baslangic, Kitap* kitapListesi);
void teslimEtmemisOgrencileriListele(Ogrenci* baslangic, Kitap* kitapListesi);
void cezaliOgrencileriListele(Ogrenci* baslangic);
void ogrenciProgramDongusu(Ogrenci** baslangic, Kitap* kitapListesi);


//KİTAP İÇİN FUNCS
void ornekleriOlustur(Kitap* kitap);
void ornekleriTemizle(KitapOrnegi** baslangic);
void kitapListesiniTemizle(Kitap** baslangic);
int isbnKontrol(Kitap* baslangic, const char* isbn);
void kitaplariDosyayaKaydet(Kitap* baslangic);
void kitaplariDosyadanYukle(Kitap** baslangic);
void kitapEkle(Kitap** baslangic);
void kitapSil(Kitap** baslangic);
void kitapGuncelle(Kitap** baslangic);
int ogrenciOduncKontrol(Kitap* baslangic, const char* ogrenciNo);
int ayniKitapKontrol(Kitap* kitap, const char* ogrenciNo);
void bugununTarihiniAl(char* tarih);
int gunFarkiHesapla(const char* tarih1, const char* tarih2);
void kitapOduncAl(Kitap** baslangic, Ogrenci** ogrenciListesi, OduncIslem** oduncIslemListesi);
void kitapIadeEt(Kitap** baslangic, Ogrenci** ogrenciListesi, OduncIslem** oduncIslemListesi);
void kitapBilgisiGoruntule(Kitap* baslangic, KitapYazar* iliskiler, int iliskiSayisi, Yazar* yazarListesi);
void raftakiKitaplariListele(Kitap* baslangic);
void gecikmeliKitaplariListele(Kitap* baslangic, Ogrenci* ogrenciListesi);
void kitapProgramDongusu(Kitap** baslangic, Ogrenci** ogrenciListesi, OduncIslem** oduncIslemListesi, KitapYazar** iliskiler, int* iliskiSayisi, Yazar* yazarListesi);

//KİTAP-YAZAR İÇİN FUNCS
void kitapYazarIliskileriniDosyadanYukle(KitapYazar** iliskiler, int* iliskiSayisi, Yazar* yazarListesi);
void kitapYazarIliskileriniDosyayaKaydet(KitapYazar* iliskiler, int iliskiSayisi);
void kitapYazarIliskiEkle(KitapYazar** iliskiler, int* iliskiSayisi, const char* isbn, int yazarID, Yazar* yazarListesi, Kitap* kitapListesi);
void kitapYazarIliskiGuncelle(KitapYazar** iliskiler, int* iliskiSayisi, const char* eskiIsbn, int eskiYazarID,const char* yeniIsbn, int yeniYazarID, Yazar* yazarListesi);
int kitapYazarIliskiKontrol(KitapYazar* iliskiler, int iliskiSayisi, const char* isbn, int yazarID);

//ÖDÜNÇ İÇİN FUNCS
void oduncIslemleriDosyadanYukle(OduncIslem** baslangic);
void oduncIslemleriDosyayaKaydet(OduncIslem* baslangic);

//MENÜLER
void anaMenu();
void ogrenciMenu();
void yazarMenu();
void kitapMenu();

//TEMİZLEME FUNCS
void temizleOgrenci(Ogrenci** baslangic);
void temizleYazar(Yazar** baslangic);
void temizleKitap(Kitap** baslangic);
void temizleOduncIslem(OduncIslem** baslangic);

int main(void) {
    int secim;
    int iliskiSayisi = 0;
    Yazar* yazarListesi = NULL;
    Ogrenci* ogrenciListesi = NULL;
    Kitap* kitapListesi = NULL;
    KitapYazar* iliskiler = NULL;
    OduncIslem* oduncIslemListesi = NULL;
    
    yazarlariDosyadanYukle(&yazarListesi);
    yukle(&ogrenciListesi);
    kitaplariDosyadanYukle(&kitapListesi);
    kitapYazarIliskileriniDosyadanYukle(&iliskiler, &iliskiSayisi, yazarListesi);
    oduncIslemleriDosyadanYukle(&oduncIslemListesi);
    
    do {
        anaMenu();
        scanf("%d", &secim);
        while (getchar() != '\n');
        
        switch (secim) {
            case 1:
                ogrenciProgramDongusu(&ogrenciListesi, kitapListesi);
                break;
            case 2:
                kitapProgramDongusu(&kitapListesi, &ogrenciListesi, &oduncIslemListesi, &iliskiler, &iliskiSayisi, yazarListesi);
                break;
            case 3:
                yazarProgramDongusu(&yazarListesi, iliskiler, iliskiSayisi, kitapListesi);
                break;
            case 0:
                printf("Program sonlandırıldı.\n");
                break;
            default:
                printf("Gecersiz secim!\n");
        }
    } while (secim != 0);
    temizleOgrenci(&ogrenciListesi);
    temizleYazar(&yazarListesi);
    temizleKitap(&kitapListesi);
    temizleOduncIslem(&oduncIslemListesi);
    free(iliskiler);
    
    return 0;
}
void anaMenu() {
    printf("\nKUTUPHANE YONETIM SISTEMI\n");
    printf("1. Ogrenci Islemleri\n");
    printf("2. Kitap Islemleri\n");
    printf("3. Yazar Islemleri\n");
    printf("0. Cikis\n");
    printf("Seciminiz: ");
}
Yazar* yeniYazarOlustur(int yazarID, const char* ad, const char* soyad) {
    int i = 0;
    Yazar* yeni = malloc(sizeof(Yazar));
    if (yeni == NULL) {
        return NULL;
    }
    yeni->yazarID = yazarID;
    while (ad[i] != '\0' && i < 49) {
        yeni->ad[i] = ad[i];
        i++;
    }
    yeni->ad[i] = '\0';
    i = 0;
    while (soyad[i] != '\0' && i < 49) {
        yeni->soyad[i] = soyad[i];
        i++;
    }
    yeni->soyad[i] = '\0';
    yeni->next = NULL;

    return yeni;
}
Yazar* yazarBul(Yazar* head, int yazarID) {
    Yazar* temp = head;
    while (temp != NULL) {
        if (temp->yazarID == yazarID) {
            return temp;
        }
        temp = temp->next;
    }
    return NULL;
}
void yazarlariDosyayaKaydet(Yazar* head) {
    FILE* file = fopen("yazarlar.csv", "w");
    if (file == NULL) {
        printf("UYARI! Dosya açılamadı!\n");
        return;
    }
    fprintf(file,"yazarID,ad,soyad \n");
    Yazar* temp = head;
    while (temp != NULL) {
        fprintf(file,"%d,%s,%s\n", temp->yazarID, temp->ad, temp->soyad);
        temp = temp->next;
    }
    fclose(file);
}
void yazarListesiniTemizle(Yazar** head) {
    Yazar* temp = *head;
    Yazar* next;
    while (temp != NULL) {
        next = temp->next;
        free(temp);
        temp = next;
    }
    *head = NULL;
}
void yazarlariDosyadanYukle(Yazar** head) {
    FILE* dosya = fopen("yazarlar.csv", "r");
    if (dosya == NULL) {
        printf("UYARI! Dosya bulunamadı.\n");
        return;
    }
    yazarListesiniTemizle(head);
    char baslik[256];
    if (fgets(baslik, sizeof(baslik), dosya) == NULL) {
        printf("Dosya boş veya hatalı format!\n");
        fclose(dosya);
        return;
    }
    char satir[256];
    while (fgets(satir, sizeof(satir), dosya)) {
        char* yazarID_str = strtok(satir, ",");
        char* yazarAdi = strtok(NULL, ",");
        char* yazarSoyadi = strtok(NULL, "\n");

        if (yazarID_str && yazarAdi && yazarSoyadi) {
            while (*yazarAdi == ' ') yazarAdi++;
            while (*yazarSoyadi == ' ') yazarSoyadi++;
            int yazarID = atoi(yazarID_str);

            if (yazarID > 0) {
                Yazar* yeniYazar = yeniYazarOlustur(yazarID, yazarAdi, yazarSoyadi);
                if (yeniYazar != NULL) {
                    if (*head == NULL) {
                        *head = yeniYazar;
                    } else {
                        Yazar* onceki = NULL;
                        Yazar* temp = *head;
                        while (temp != NULL && temp->yazarID < yazarID) {
                            onceki = temp;
                            temp = temp->next;
                        }
                        if (onceki == NULL) {
                            yeniYazar->next = *head;
                            *head = yeniYazar;
                        } else {
                            yeniYazar->next = temp;
                            onceki->next = yeniYazar;
                        }
                    }
                }
            }
        }
    }
    fclose(dosya);
}
Yazar* yazarEkle(Yazar** head, const char* ad, const char* soyad) {
    int yeniID = 1;
    if (*head != NULL) {
        Yazar* temp = *head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        yeniID = temp->yazarID + 1;
    }
    Yazar* yeniYazar = (Yazar*)malloc(sizeof(Yazar));
    if (yeniYazar == NULL) {
        printf("Bellek yetersiz! Yazar eklenemedi.\n");
        return NULL;
    }
    yeniYazar->yazarID = yeniID;
    strncpy(yeniYazar->ad, ad, 49);
    yeniYazar->ad[49] = '\0';
    strncpy(yeniYazar->soyad, soyad, 49);
    yeniYazar->soyad[49] = '\0';
    yeniYazar->next = NULL;

    if (*head == NULL) {
        *head = yeniYazar;
    } else {
        Yazar* onceki = NULL;
        Yazar* simdiki = *head;
        while (simdiki != NULL && simdiki->yazarID < yeniID) {
            onceki = simdiki;
            simdiki = simdiki->next;
        }
        if (onceki == NULL) {
            yeniYazar->next = *head;
            *head = yeniYazar;
        } else {
            yeniYazar->next = simdiki;
            onceki->next = yeniYazar;
        }
    }
    FILE* dosya = fopen("yazarlar.csv", "w");
    if (dosya == NULL) {
        printf("UYARI! Yazar bilgileri dosyaya kaydedilemedi.\n");
        return yeniYazar;
    }
    fprintf(dosya, "yazarID,ad,soyad\n");
    Yazar* temp = *head;
    while (temp != NULL) {
        fprintf(dosya, "%d,%s,%s\n", temp->yazarID, temp->ad, temp->soyad);
        temp = temp->next;
    }
    fclose(dosya);
    return yeniYazar;
}
void yazarSil(Yazar** head, int yazarID) {
    int id;
    char ad[50], soyad[50];
    char satir[256];
    if (*head == NULL) {
        printf("UYARI! Yazar listesi boş.\n");
        return;
    }
    Yazar* onceki = NULL;
    Yazar* simdiki = *head;
    while (simdiki != NULL && simdiki->yazarID != yazarID) {
        onceki = simdiki;
        simdiki = simdiki->next;
    }
    if (simdiki == NULL) {
        printf("UYARI! ID=%d olan yazar bulunamadı.\n", yazarID);
        return;
    }
    if (onceki == NULL) {
        *head = simdiki->next;
    } else {
        onceki->next = simdiki->next;
    }
    free(simdiki);
    FILE* kaynak = fopen("yazarlar.csv", "r");
    if (kaynak == NULL) {
        printf("UYARI! Dosya bulunamadı.\n");
        return;
    }
    FILE* hedef = fopen("yazarlartemp.csv", "w");
    if (hedef == NULL) {
        printf("UYARI! Geçiçi dosya açılamadı.\n");
        fclose(kaynak);
        return;
    }
    if (fgets(satir, sizeof(satir), kaynak) != NULL) {
        fprintf(hedef, "%s", satir);
    }
    while (fgets(satir, sizeof(satir), kaynak) != NULL) {
        if (sscanf(satir, "%d,%[^,],%[^\n]", &id, ad, soyad) == 3) {
            if (id == yazarID) {
                fprintf(hedef, "-1,%s,%s\n", ad, soyad);
            } else {
                fprintf(hedef, "%s", satir);
            }
        }
    }
    fclose(kaynak);
    fclose(hedef);
    if (remove("yazarlar.csv") != 0) {
        printf("UYARI! Eski dosya silinemedi!\n");
    }
    if (rename("yazarlartemp.csv", "yazarlar.csv") != 0) {
        printf("UYARI! Geçiçi dosya yeniden adlandırılamadı!\n");
    } else {
        printf("Yazar başarıyla silindi.\n");
    }
}
void yazarGuncelle(Yazar** head, int yazarID, const char* yeniAd, const char* yeniSoyad){
    int i;
    Yazar* yazar = yazarBul(*head, yazarID);
    if (yazar == NULL) {
        printf("Uyarı! Yazar bulunamadı.\n");
        return;
    }
    for (i = 0; i < 49 && yeniAd[i] != '\0'; i++) {
        yazar->ad[i] = yeniAd[i];
    }
    yazar->ad[i] = '\0';
    for (i = 0; i < 49 && yeniSoyad[i] != '\0'; i++) {
        yazar->soyad[i] = yeniSoyad[i];
    }
    yazar->soyad[i] = '\0';
    yazarlariDosyayaKaydet(*head);
    printf("Yazar guncellendi.\n");
}
void yazarBilgisiGoruntule(Yazar* baslangic, KitapYazar* iliskiler, int iliskiSayisi, Kitap* kitapListesi) {
    char yazarAdi[50];
    char tamAd[100];
    printf("Yazar adını giriniz: ");
    fgets(yazarAdi, sizeof(yazarAdi), stdin);
    yazarAdi[strcspn(yazarAdi, "\n")] = 0;
    Yazar* yazar = baslangic;
    int control = 0;
    int i;
    int kitapSayisi;
    int control2 = 0;
    while (yazar != NULL) {
        sprintf(tamAd, "%s %s", yazar->ad, yazar->soyad);
        if (strstr(tamAd, yazarAdi) != NULL) {
            printf("\nYazar Bilgileri:\n");
            printf("ID: %d\n", yazar->yazarID);
            printf("Ad: %s\n", yazar->ad);
            printf("Soyad: %s\n", yazar->soyad);
            printf("\nYazarın Kitapları:\n");
            kitapSayisi = 0;
            for (i = 0; i < iliskiSayisi; i++) {
                if (iliskiler[i].yazarID == yazar->yazarID) {
                    Kitap* kitap = kitapListesi;
                    while (kitap != NULL && control2==0) {
                        if (strcmp(kitap->isbn, iliskiler[i].isbn) == 0) {
                            printf("Kitap: %s\n", kitap->isim);
                            printf("ISBN: %s\n", kitap->isbn);
                            printf("Toplam Adet: %d\n", kitap->adet);
                            printf("------------------------------\n");
                            kitapSayisi++;
                            control2=1;
                        }
                        kitap = kitap->sonraki;
                    }
                }
            }
            if (kitapSayisi == 0) {
                printf("Bu yazarın kitabı kütüphanemizde bulunmamaktadır.\n");
            }
            control = 1;
        }
        yazar = yazar->next;
    }
    if (!control) {
        printf("Yazar bulunamadı!\n");
    }
}
void yazarMenu() {
    printf("\nYAZAR YONETIM SISTEMI(YYS)\n");
    printf("1. Yazar Ekle\n");
    printf("2. Yazar Sil\n");
    printf("3. Yazar Guncelle\n");
    printf("4. Yazar Bilgisi Görüntüle\n");
    printf("5. Ana Menuye Don\n");
    printf("Seciminiz: ");
}
int yazarGirisKontrolu(Yazar* head, int yazarID, YazarIDKontrolFonksiyonu kontrolFonksiyonu) {
    if (yazarID <= 0) {
        printf("Gecersiz ID!\n");
        return 0;
    }
    return kontrolFonksiyonu(head, yazarID);
}
int yazarIDKontrol(Yazar* head, int yazarID) {
    Yazar* yazar = yazarBul(head, yazarID);
    if (yazar == NULL) {
        return 0;
    }
    return 1;
}
void yazarEklemeIslemi(Yazar** head) {
    char ad[50];
    char soyad[50];
    printf("Yazarın adını giriniz: ");
    if (fgets(ad, sizeof(ad), stdin) == NULL) {
        printf("Okuma Hatası!\n");
        return;
    }
    ad[strcspn(ad, "\n")]= '\0';
    printf("Yazarın soyadını giriniz: ");
    if (fgets(soyad, sizeof(soyad), stdin) == NULL) {
        printf("Okuma Hatası!\n");
        return;
    }
    soyad[strcspn(soyad, "\n")]= '\0';
    Yazar* yeniYazar = yazarEkle(head, ad, soyad);
    if (yeniYazar == NULL) {
        printf("Yazar eklenemedi!\n");
    } else {
        printf("Yazar başarıyla eklendi.\n");
    }
}
void yazarSilmeIslemi(Yazar** head){
    int yazarID;
    printf("Silinecek Yazar ID: ");
    if (scanf("%d", &yazarID) != 1) {
        printf("Geçersiz ID.\n");
        while (getchar() != '\n');
        return;
    }
    getchar();
    if (yazarGirisKontrolu(*head, yazarID, yazarIDKontrol)) {
        yazarSil(head, yazarID);
    }
}
void yazarGuncellemeIslemi(Yazar** head) {
    int yazarID;
    char ad[50];
    char soyad[50];
    printf("Güncellenecek Yazar ID'sini girin: ");
    if (scanf("%d", &yazarID) != 1) {
        printf("UYARI! Geçersiz ID girdiniz.\n");
        while (getchar() != '\n');
        return;
    }
    getchar();
    if (!yazarGirisKontrolu(*head, yazarID,yazarIDKontrol)) {
        return;
    }
    printf("Yeni adı girin: ");
    if (fgets(ad, sizeof(ad), stdin) == NULL) {
        printf("Okuma Hatası!\n");
        return;
    }
    ad[strcspn(ad, "\n")]= '\0';
    printf("Yeni soyadı girin: ");
    if (fgets(soyad, sizeof(soyad), stdin) == NULL) {
        printf("Okuma Hatası!\n");
        return;
    }
    soyad[strcspn(soyad, "\n")] = '\0';
    yazarGuncelle(head, yazarID, ad, soyad);
}
void yazarProgramDongusu(Yazar** head, KitapYazar* iliskiler, int iliskiSayisi, Kitap* kitapListesi) {
    int secim;
    while (1) {
        yazarMenu();
        if (scanf("%d", &secim) == 1) {
            getchar();
            switch (secim) {
                case 1:
                    yazarEklemeIslemi(head);
                    break;
                case 2:
                    yazarSilmeIslemi(head);
                    break;
                case 3:
                    yazarGuncellemeIslemi(head);
                    break;
                case 4:
                    yazarBilgisiGoruntule(*head, iliskiler, iliskiSayisi, kitapListesi);
                    break;
                case 5:
                    return;
                default:
                    printf("Geçersiz seçim!\n");
            }
        } else {
            printf("Uyarı! Geçersiz seçim!\n");
            while (getchar() != '\n');
        }
    }
}
Ogrenci* yeniOgrenciOlustur(const char* numara, const char* isim, const char* soyisim) {
    Ogrenci* yeni = malloc(sizeof(Ogrenci));
    if (yeni == NULL) {
        printf("Bellek Hatası!\n");
        return NULL;
    }
    strncpy(yeni->numara, numara, MAX_OGRENCI_NO);
    yeni->numara[MAX_OGRENCI_NO - 1] = '\0';
    strncpy(yeni->isim, isim, MAX_AD_UZUNLUK);
    yeni->isim[MAX_AD_UZUNLUK - 1] = '\0';
    strncpy(yeni->soyisim, soyisim, MAX_SOYAD_UZUNLUK);
    yeni->soyisim[MAX_SOYAD_UZUNLUK - 1] = '\0';
    yeni->puan = 100;
    yeni->sonraki = NULL;
    yeni->onceki = NULL;
    return yeni;
}
Ogrenci* ogrenciAra(Ogrenci* baslangic, const char* numara) {
    if (numara == NULL) {
        printf("Uyarı! Geçersiz öğrenci numarası girildi.\n");
        return NULL;
    }
    Ogrenci* temp = baslangic;
    while (temp != NULL) {
        if (strcmp(temp->numara, numara) == 0) {
            return temp;
        }
        temp = temp->sonraki;
    }
    return NULL;
}
int numaraKontrol(Ogrenci* baslangic, const char* numara) {
    Ogrenci* temp = baslangic;
    int i;
    if (numara == NULL) {
        printf("UYARI! Ögrenci numarası boş olamaz.\n");
        return 0;
    }
    if (strlen(numara) != OGRENCI_NO_UZUNLUK) {
        printf("Uyarı! Ögrenci numarası %d haneli olmalıdır!\n", OGRENCI_NO_UZUNLUK);
        return 0;
    }
    for (i=0; i < OGRENCI_NO_UZUNLUK; i++) {
        if (!isdigit(numara[i])) {
            printf("UYARI! Ögrenci numarası sadece rakamlardan oluşmalıdır!\n");
            return 0;
        }
    }
    while (temp != NULL) {
        if (strcmp(temp->numara, numara) == 0) {
            printf("UYARI! Bu ögrenci numarası hali hazırda kullanılmaktadır!\n");
            return 0;
        }
        temp = temp->sonraki;
    }
    return 1;
}
int puanKontrol(int puan) {
    if (puan < MIN_PUAN) {
        printf("UYARI! Kütüphane puanı %d'den küçük olamaz!\n", MIN_PUAN);
        return 0;
    }
    if (puan > MAX_PUAN) {
        printf("UYARI! Kütüphane puanı %d'den büyük olamaz!\n", MAX_PUAN);
        return 0;
    }
    return 1;
}
void kaydet(Ogrenci* baslangic) {
    if (baslangic == NULL) {
        printf("UYARI! Kaydedilecek liste boş.\n");
        return;
    }
    FILE* dosya = fopen("Ogrenciler.csv", "w");
    if (dosya == NULL) {
        printf("UYARI! Ogrenciler.csv dosyası açılamadı.\n");
        return;
    }
    fprintf(dosya, "numara,isim,soyisim,puan \n");
    Ogrenci* temp = baslangic;
    while (temp != NULL) {
        fprintf(dosya, "%s,%s,%s,%d\n", temp->numara, temp->isim, temp->soyisim, temp->puan);
        temp = temp->sonraki;
    }
    fclose(dosya);
}
void yukle(Ogrenci** baslangic) {
    if (baslangic == NULL) {
        printf("Liste hatası!\n");
        return;
    }
    FILE* dosya = fopen("Ogrenciler.csv","r");
    if (dosya == NULL) {
        printf("UYARI! Ogrenciler.csv dosyası bulunamadı!\n");
        return;
    }
    char satir[256];
    fgets(satir, sizeof(satir), dosya);
    while (fgets(satir, sizeof(satir), dosya)) {
        char numara[9], isim[50], soyisim[50];
        int puan;
        if (sscanf(satir, "%[^,],%[^,],%[^,],%d", numara, isim, soyisim, &puan) == 4) {
            if (!numaraKontrol(*baslangic, numara)) {
                printf("Geçersiz numara: %s, atlandı.\n", numara);
                continue;//baska care bulamadım
            }
            if (!puanKontrol(puan)) {
                printf("Geçersiz puan (%s), varsayılan atandı.\n", numara);
                puan = MAX_PUAN;
            }
            Ogrenci* yeni = yeniOgrenciOlustur(numara, isim, soyisim);
            if (yeni != NULL) {
                yeni->puan = puan;
                if (*baslangic == NULL) {
                    *baslangic = yeni;
                } else {
                    Ogrenci* temp = *baslangic;
                    while (temp->sonraki != NULL) {
                        temp = temp->sonraki;
                    }
                    temp->sonraki = yeni;
                    yeni->onceki = temp;
                }
            }
        } else {
            printf("Satır hatalı, atlandı: %s", satir);
        }
    }
    fclose(dosya);
}
Ogrenci* ekle(Ogrenci** baslangic, const char* numara, const char* isim, const char* soyisim) {
    if (baslangic == NULL || numara == NULL || isim == NULL || soyisim == NULL) {
        printf("HATA!\n");
        return NULL;
    }
    if (!numaraKontrol(*baslangic, numara)) {
        return NULL;
    }
    Ogrenci* yeni = yeniOgrenciOlustur(numara, isim, soyisim);
    if (yeni == NULL) {
        return NULL;
    }
    if (*baslangic == NULL) {
        *baslangic = yeni;
    } else {
        Ogrenci* temp = *baslangic;
        while (temp->sonraki) {
            temp = temp->sonraki;
        }
        temp->sonraki = yeni;
        yeni->onceki = temp;
    }
    kaydet(*baslangic);
    return yeni;
}
void sil(Ogrenci** baslangic, const char* numara) {
    char satir[256];
    char tempnumara[9];
    Ogrenci* ogrenci = ogrenciAra(*baslangic, numara);
    if (ogrenci == NULL) {
        printf("UYARI! Öğrenci bulunamadı!\n");
        return;
    }
    if (ogrenci->onceki != NULL)
        ogrenci->onceki->sonraki = ogrenci->sonraki;
    else
        *baslangic = ogrenci->sonraki;

    if (ogrenci->sonraki != NULL)
        ogrenci->sonraki->onceki = ogrenci->onceki;

    free(ogrenci);
    FILE* dosya = fopen("Ogrenciler.csv", "r");
    if (dosya == NULL) {
        perror("Dosya açılamadı");
        return;
    }
    FILE* tempDosya = fopen("temp.csv", "w");
    if (tempDosya == NULL) {
        perror("Geçici dosya oluşturulamadı");
        fclose(dosya);
        return;
    }
    if (fgets(satir, sizeof(satir), dosya))
        fprintf(tempDosya, "%s", satir); 

    while (fgets(satir, sizeof(satir), dosya)) {
        if (sscanf(satir, "%8[^,],", tempnumara) == 1) {
            if (strcmp(tempnumara, numara) != 0)
                fprintf(tempDosya, "%s", satir);
        }
    }
    fclose(dosya);
    fclose(tempDosya);
    remove("Ogrenciler.csv");
    rename("temp.csv", "Ogrenciler.csv");

    printf("Öğrenci silindi.\n");
}
void guncelle(Ogrenci** baslangic, const char* numara, const char* yeniIsim, const char* yeniSoyisim) {
    Ogrenci* ogrenci = ogrenciAra(*baslangic, numara);
    if (ogrenci == NULL) {
        printf("Ögrenci bulunamadı!\n");
        return;
    }
    strncpy(ogrenci->isim, yeniIsim, MAX_AD_UZUNLUK);
    ogrenci->isim[MAX_AD_UZUNLUK] = '\0';
    strncpy(ogrenci->soyisim, yeniSoyisim, MAX_SOYAD_UZUNLUK);
    ogrenci->soyisim[MAX_SOYAD_UZUNLUK] = '\0';

    kaydet(*baslangic);
    printf("Ögrenci güncellendi.\n");
}
void listele(Ogrenci* baslangic) {
    if (baslangic == NULL) {
        printf("Liste bos!\n");
        return;
    }
    printf("\n    OGRENCI LISTESI     \n");
    printf("\n");
    printf("Numara  Isim     Soyisim  Puan\n");
    printf("-----------------------------------\n");
    Ogrenci* temp = baslangic;
    while (temp != NULL) {
        printf("%-7s %-8s %-8s %d\n", temp->numara, temp->isim, temp->soyisim, temp->puan);
        temp = temp->sonraki;
    }
    printf("-----------------------------------\n");
}
void ogrenciMenu() {
    printf("\nOGRENCI YONETIM SISTEMI(OYS)\n");
    printf("1. Ögrenci Ekle\n");
    printf("2. Ögrenci Sil\n");
    printf("3. Ögrenci Guncelle\n");
    printf("4. Ögrenci Bilgisi Görüntüle\n");
    printf("5. Kitap Teslim Etmemiş Öğrencileri Listele\n");
    printf("6. Cezalı Öğrencileri Listele\n");
    printf("7. Tüm Öğrencileri Listele\n");
    printf("8. Kitap Ödünç Al/Teslim Et\n");
    printf("9. Ana Menuye Dön\n");
    printf("Seciminiz: ");
}
void ogrenciEklemeIslemi(Ogrenci** baslangic) {
    char numara[9], isim[50], soyisim[50];
    printf("Ögrenci No (8 haneli): ");
    scanf("%8s", numara);
    while (getchar() != '\n'); 
    
    printf("Ögrenci Adı: ");
    scanf("%49s", isim);
    while (getchar() != '\n'); 
    
    printf("Ögrenci Soyadı: ");
    scanf("%49s", soyisim);
    while (getchar() != '\n'); 
    if (strlen(isim) == 0 || strlen(soyisim) == 0) {
        printf("UYARI! İsim ya da soyisim boş olamaz.\n");
        return;
    }
    Ogrenci* yeni = ekle(baslangic, numara, isim, soyisim);
    if (yeni != NULL) {
        printf("Ögrenci eklendi.\n");
    } else {
        printf("UYARI! Ögrenci eklenemedi!\n");
    }
}
void ogrenciSilmeIslemi(Ogrenci** baslangic) {
    char numara[9];
    printf("Silinecek Ögrenci No: ");
    if (fgets(numara, sizeof(numara), stdin) == NULL) {
        printf("OKUMA HATASI.\n");
        return;
    }
    numara[strcspn(numara, "\n")] = 0;
    sil(baslangic, numara);
}
void ogrenciGuncellemeIslemi(Ogrenci** baslangic) {
    char numara[9], isim[50], soyisim[50];

    printf("Güncellenecek Ögrenci No: ");
    scanf("%8s", numara);
    while (getchar() != '\n'); 
    printf("Yeni Ad: ");
    scanf("%49s", isim);
    while (getchar() != '\n'); 
    printf("Yeni Soyad: ");
    scanf("%49s", soyisim);
    while (getchar() != '\n'); 
    if (strlen(isim) == 0 || strlen(soyisim) == 0) {
        printf("OKUMA HATASI.\n");
        return;
    }
    guncelle(baslangic, numara, isim, soyisim);
}
void ogrenciBilgisiGoruntule(Ogrenci* baslangic, Kitap* kitapListesi) {
    char arama[50];
    int secim;

    printf("Arama yapmak istediğiniz bilgiyi seçin:\n");
    printf("1. Öğrenci Numarası\n");
    printf("2. Öğrenci Adı\n");
    printf("Seciminiz: ");
    scanf("%d", &secim);
    while (getchar() != '\n');  
    printf("Arama değerini girin: ");
    if (secim == 1) {
        scanf("%8s", arama);
        while (getchar() != '\n'); 
    } else {
        if (fgets(arama, sizeof(arama), stdin) != NULL) {
            arama[strcspn(arama, "\n")] = 0;
        }
    }
    Ogrenci* ogrenci = NULL;
    if (secim == 1) {
        ogrenci = ogrenciAra(baslangic, arama);
    } else {
        Ogrenci* temp = baslangic;
        int ctrl= 0;
        while (temp != NULL && !ctrl) {
            char tamAd[100];
            snprintf(tamAd, sizeof(tamAd), "%s %s", temp->isim, temp->soyisim);
            if (strstr(tamAd, arama) != NULL) {
                ogrenci = temp;
                ctrl = 1;
            } else {
                temp = temp->sonraki;
            }
        }
    }
    if (ogrenci == NULL) {
        printf("Öğrenci bulunamadı!\n");
        return;
    }
    printf("\nÖğrenci Bilgileri:\n");
    printf("Numara: %s\n", ogrenci->numara);
    printf("Ad: %s\n", ogrenci->isim);
    printf("Soyad: %s\n", ogrenci->soyisim);
    printf("Kütüphane Puanı: %d\n", ogrenci->puan);
    printf("\nKitap Hareketleri\n");
    Kitap* kitap = kitapListesi;
    int kitapSayisi = 0;

    while (kitap != NULL) {
        KitapOrnegi* ornek = kitap->ornekler;
        while (ornek != NULL) {
            if (strcmp(ornek->oduncDurumu, ogrenci->numara) == 0) {
                printf("Kitap: %s\n", kitap->isim);
                printf("ISBN: %s\n", kitap->isbn);
                printf("Etiket No: %s\n", ornek->etiketNo);
                printf("Ödünç Alma Tarihi: %s\n", ornek->oduncAlmaTarihi);
                printf("İade Tarihi: %s\n", ornek->iadeTarihi);
                printf("------------------------\n");
                kitapSayisi++;
            }
            ornek = ornek->sonraki;
        }
        kitap = kitap->sonraki;
    }
    if (kitapSayisi == 0) {
        printf("Öğrencinin ödünç aldığı kitap bulunmamaktadır.\n");
    }
}
void teslimEtmemisOgrencileriListele(Ogrenci* baslangic, Kitap* kitapListesi){
    printf("\nKitap Teslim Etmemiş Öğrenciler\n");
    printf("-----------------------------------\n");
    Ogrenci* ogrenci = baslangic;
    int control = 0;
    int control2 = 0;
    while (ogrenci != NULL) {
        control=0;
        Kitap* kitap = kitapListesi;
        while (kitap != NULL && control == 0) {
            KitapOrnegi* ornek = kitap->ornekler;
            while (ornek != NULL && control == 0) {
                if (strcmp(ornek->oduncDurumu, ogrenci->numara) == 0) {
                    control = 1;
                } else {
                    ornek = ornek->sonraki;
                }
            }
            if (control == 0) {
                kitap = kitap->sonraki;
            }
        }
        if (control == 1){
            printf("Numara: %s\n", ogrenci->numara);
            printf("Ad: %s\n", ogrenci->isim);
            printf("Soyad: %s\n", ogrenci->soyisim);
            printf("Kütüphane Puanı: %d\n", ogrenci->puan);
            printf("------------------------\n");
            control2 = 1;
        }
        ogrenci = ogrenci->sonraki;
    }
 if (control2 == 0) {
        printf("Teslim edilmemiş kitabı olan öğrenci bulunmamaktadır.\n");
    }
}    
void cezaliOgrencileriListele(Ogrenci* baslangic) {
    printf("\nCezalı Öğrenciler\n");
    printf("----------------------------\n");
    Ogrenci* ogrenci = baslangic;
    int control = 0;
    while (ogrenci != NULL) {
        if (ogrenci->puan < 0) {
            printf("Numara: %s\n", ogrenci->numara);
            printf("Ad: %s\n", ogrenci->isim);
            printf("Soyad: %s\n", ogrenci->soyisim);
            printf("Kütüphane Puanı: %d\n", ogrenci->puan);
            printf("----------------------------\n");
            control = 1;
        }
        ogrenci = ogrenci->sonraki;
    }
    if (!control) {
        printf("Cezalı öğrenci bulunmamaktadır.\n");
    }
}
void ogrenciProgramDongusu(Ogrenci** baslangic, Kitap* kitapListesi) {
    int secim;
    OduncIslem* oduncIslemListesi = NULL; 
    while (1) {
        ogrenciMenu();
        if (scanf("%d", &secim) == 1) {
            getchar(); 
            switch (secim) {
                case 1:
                    ogrenciEklemeIslemi(baslangic);
                    break;
                case 2:
                    ogrenciSilmeIslemi(baslangic);
                    break;
                case 3:
                    ogrenciGuncellemeIslemi(baslangic);
                    break;
                case 4:
                    ogrenciBilgisiGoruntule(*baslangic, kitapListesi);
                    break;
                case 5:
                    teslimEtmemisOgrencileriListele(*baslangic, kitapListesi);
                    break;
                case 6:
                    cezaliOgrencileriListele(*baslangic);
                    break;
                case 7:
                    listele(*baslangic);
                    break;
                case 8:
                    printf("1. Kitap Ödünç Al\n");
                    printf("2. Kitap İade Et\n");
                    printf("Seçiminiz: ");
                    int altSecim;
                    scanf("%d", &altSecim);
                    while (getchar() != '\n');
                    
                    if (altSecim == 1) {
                        kitapOduncAl(&kitapListesi, baslangic, &oduncIslemListesi);
                    } else if (altSecim == 2) {
                        kitapIadeEt(&kitapListesi, baslangic, &oduncIslemListesi);
                    } else {
                        printf("Geçersiz seçim!\n");
                    }
                    break;
                case 9:
                    temizleOduncIslem(&oduncIslemListesi); 
                    return;
                default:
                    printf("Geçersiz seçim!\n");
            }
        } else {
            printf("Geçersiz seçim!\n");
            while (getchar() != '\n');
        }
    }
}
Kitap* yeniKitap(char* isim, char* isbn, int adet) {
    Kitap* yeni = malloc(sizeof(Kitap));
    if (yeni == NULL) {
        printf("Bellek hatası!\n");
        return NULL;
    }
    strncpy(yeni->isim, isim, 49);
    yeni->isim[49] = '\0';
    
    strncpy(yeni->isbn, isbn, 13);
    yeni->isbn[13] = '\0';
    yeni->adet = adet;
    yeni->sonraki = NULL;
    yeni->ornekler = NULL;
    return yeni;
}
KitapOrnegi* yeniOrnek(char* isbn, int sira) {
    KitapOrnegi* yeni = malloc(sizeof(KitapOrnegi));
    if (yeni == NULL) {
        printf("Bellek hatası!\n");
        return NULL;
    }
    sprintf(yeni->etiketNo, "%s_%d", isbn, sira);
    strcpy(yeni->oduncDurumu, "RAFTA");
    strcpy(yeni->oduncAlmaTarihi, "");
    strcpy(yeni->iadeTarihi, "");
    yeni->sonraki = NULL;
    return yeni;
}
void ornekleriOlustur(Kitap* kitap) {
    int i;
    for (i = 1; i <= kitap->adet; i++) {
        KitapOrnegi* yeni = yeniOrnek(kitap->isbn, i);
        if (yeni == NULL) {
            printf("Bellek hatası!");
            return;
        }
        if (kitap->ornekler == NULL) {
            kitap->ornekler = yeni;
        } else {
            KitapOrnegi* temp = kitap->ornekler;
            while (temp->sonraki != NULL) {
                temp = temp->sonraki;
            }
            temp->sonraki = yeni;
        }
    }
}
void ornekleriTemizle(KitapOrnegi** baslangic) {
    KitapOrnegi* temp = *baslangic;
    while (temp != NULL) {
        KitapOrnegi* next = temp->sonraki;
        free(temp);
        temp = next;
    }
    *baslangic = NULL;
}
void kitapListesiniTemizle(Kitap** baslangic) {
    Kitap* temp = *baslangic;
    while (temp != NULL) {
        Kitap* next = temp->sonraki;
        ornekleriTemizle(&(temp->ornekler));
        free(temp);
        temp = next;
    }
    *baslangic = NULL;
}
int isbnKontrol(Kitap* baslangic, const char* isbn) {
    int i;
    Kitap* temp = baslangic;
    if (strlen(isbn) != 13) {
        printf("ISBN 13 haneli olmalıdır!\n");
        return 0;
    }
    for (i = 0; i < 13; i++) {
        if (!isdigit(isbn[i])) {
            printf("ISBN sadece rakamlardan oluşmalıdır!\n");
            return 0;
        }
    }
    while (temp != NULL) {
        if (strcmp(temp->isbn, isbn) == 0) {
            printf("Bu ISBN hali hazırda kullanılmaktadır.\n");
            return 0;
        }
        temp = temp->sonraki;
    }
    return 1;
}
void kitaplariDosyayaKaydet(Kitap* baslangic) {
    Kitap* kitap = baslangic;
    if (baslangic == NULL) {
        printf("UYARI! Liste boş!\n");
        return;
    }
    FILE* dosya = fopen("Kitaplar.csv", "w");
    if (dosya == NULL) {
        printf("UYARI! Kitaplar.csv dosyası açılamadı!\n");
        return;
    }
    fprintf(dosya, "isim,isbn,adet,etiketNo,oduncDurumu,oduncAlmaTarihi,iadeTarihi\n");
    while (kitap) {
        KitapOrnegi* ornek = kitap->ornekler;
        while (ornek) {
            fprintf(dosya, "%s,%s,%d,%s,%s,%s,%s\n",kitap->isim,kitap->isbn,kitap->adet,ornek->etiketNo,ornek->oduncDurumu,ornek->oduncAlmaTarihi,ornek->iadeTarihi);
            ornek = ornek->sonraki;
        }
        kitap = kitap->sonraki;
    }
    fclose(dosya);
}
void kitaplariDosyadanYukle(Kitap** baslangic) {
    int control;
    char isim[100], isbn[14], etiketNo[20], oduncDurumu[20], oduncAlmaTarihi[11], iadeTarihi[11];
    int adet;
    FILE* dosya = fopen("Kitaplar.csv", "r");
    if (dosya == NULL) {
        printf("UYARI! Kitaplar.csv dosyası bulunamadı!\n");
        return;
    }
    kitapListesiniTemizle(baslangic);
    char satir[256];
    if (fgets(satir, sizeof(satir), dosya) == NULL) {
        printf("UYARI! Dosya boş!\n");
        fclose(dosya);
        return;
    }
    while (fgets(satir, sizeof(satir), dosya)) {
        if (sscanf(satir, "%[^,],%[^,],%d,%[^,],%[^,],%[^,],%[^\n]",isim, isbn, &adet, etiketNo, oduncDurumu, oduncAlmaTarihi, iadeTarihi) == 7){
            Kitap* mevcutKitap = NULL;
            Kitap* temp = *baslangic;
            while (temp && mevcutKitap == NULL) {
                if (strcmp(temp->isbn, isbn) == 0) {
                    mevcutKitap = temp;
                }
                temp = temp->sonraki;
            }
            if (mevcutKitap == NULL) {
                mevcutKitap = yeniKitap(isim, isbn, adet);
                if (mevcutKitap) {
                    if (*baslangic == NULL) {
                        *baslangic = mevcutKitap;
                    } else {
                        Kitap* temp = *baslangic;
                        while (temp->sonraki) {
                            temp = temp->sonraki;
                        }
                        temp->sonraki = mevcutKitap;
                    }
                    ornekleriOlustur(mevcutKitap);
                }
            }
            if (mevcutKitap) {
                KitapOrnegi* ornek = mevcutKitap->ornekler;
                control = 0;
                while (ornek && !control) {
                    if (strcmp(ornek->etiketNo, etiketNo) == 0) {
                        strcpy(ornek->oduncDurumu, oduncDurumu);
                        strcpy(ornek->oduncAlmaTarihi, oduncAlmaTarihi);
                        strcpy(ornek->iadeTarihi, iadeTarihi);
                        control = 1;
                    }
                    ornek = ornek->sonraki;
                }
            }
        }
    }
    fclose(dosya);
}
void kitapEkle(Kitap** baslangic) {
    char isim[50], isbn[14];
    int adet;
    printf("Kitap adı: ");
    scanf(" %[^\n]", isim);  
    while (getchar() != '\n');
    printf("ISBN (13 haneli): ");
    scanf("%13s", isbn);
    while (getchar() != '\n');
    printf("Adet: ");
    scanf("%d", &adet);
    while (getchar() != '\n');
    if (!isbnKontrol(*baslangic, isbn)) {
        return;
    }
    Kitap* yeni = yeniKitap(isim, isbn, adet);
    ornekleriOlustur(yeni);
    if (*baslangic == NULL) {
        *baslangic = yeni;
    } else {
        Kitap* temp = *baslangic;
        while (temp->sonraki != NULL) {
            temp = temp->sonraki;
        }
        temp->sonraki = yeni;
    }
    kitaplariDosyayaKaydet(*baslangic);
    printf("Kitap eklendi!\n");
}
void kitapSil(Kitap** baslangic) {
    Kitap* temp = *baslangic;
    Kitap* onceki = NULL;
    if (*baslangic == NULL) {
        printf("UYARI! Liste boş!\n");
        return;
    }
    char isbn[14];
    printf("Silinecek kitabın ISBN : ");
    scanf("%s", isbn);
    while (getchar() != '\n');
    
    while (temp != NULL && strcmp(temp->isbn, isbn) != 0) {
        onceki = temp;
        temp = temp->sonraki;
    }
    if (temp == NULL) {
        printf("UYARI! Kitap bulunamadı!\n");
        return;
    }
    if (onceki == NULL) {
        *baslangic = temp->sonraki;
    } else {
        onceki->sonraki = temp->sonraki;
    }
    ornekleriTemizle(&(temp->ornekler));
    free(temp);
    if (*baslangic == NULL) {
        FILE* dosya = fopen("Kitaplar.csv", "w");
        if (dosya != NULL) {
            fprintf(dosya, "isim,isbn,adet,etiketNo,oduncDurumu,oduncAlmaTarihi,iadeTarihi\n");
            fclose(dosya);
        }
    } else {
        kitaplariDosyayaKaydet(*baslangic);
    }
    printf("Kitap silindi!\n");
}
void kitapGuncelle(Kitap** baslangic){
    Kitap* temp = *baslangic;
    char isbn[14], yeniIsim[50];
    int yeniAdet;
    if (*baslangic == NULL) {
        printf("UYARI! Liste boş.\n");
        return;
    }
    printf("Güncellenecek kitabin ISBN: ");
    scanf("%s", isbn);
    while (getchar() != '\n');
    while (temp != NULL && strcmp(temp->isbn, isbn) != 0) {
        temp = temp->sonraki;
    }
    if (temp == NULL) {
        printf("Kitap bulunamadı!\n");
        return;
    }
    printf("Yeni isim: ");
    fgets(yeniIsim, sizeof(yeniIsim), stdin);
    yeniIsim[strcspn(yeniIsim, "\n")] = 0;
    
    printf("Yeni adet: ");
    scanf("%d", &yeniAdet);
    while (getchar() != '\n');
    
    strncpy(temp->isim, yeniIsim, 49);
    temp->isim[49] = '\0';
    temp->adet = yeniAdet;
    ornekleriTemizle(&(temp->ornekler));
    ornekleriOlustur(temp);
    kitaplariDosyayaKaydet(*baslangic);
    printf("Kitap güncellendi.\n");
}
int ogrenciOduncKontrol(Kitap* baslangic, const char* ogrenciNo){
    int kitapSayisi = 0;
    Kitap* kitap = baslangic;
    while (kitap != NULL) {
        KitapOrnegi* ornek = kitap->ornekler;
        while (ornek != NULL) {
            if (strcmp(ornek->oduncDurumu, ogrenciNo) == 0) {
                kitapSayisi++;
            }
            ornek = ornek->sonraki;
        }
        kitap = kitap->sonraki;
    }
    return kitapSayisi;
}
int ayniKitapKontrol(Kitap* kitap, const char* ogrenciNo){
    KitapOrnegi* ornek = kitap->ornekler;
    while (ornek != NULL) {
        if (strcmp(ornek->oduncDurumu, ogrenciNo)== 0) {
            return 1;
        }
        ornek = ornek->sonraki;
    }
    return 0;
}
void bugununTarihiniAl(char* tarih) {
    time_t t = time(NULL);
    struct tm* tm = localtime(&t);
    sprintf(tarih, "%02d/%02d/%04d", tm->tm_mday, tm->tm_mon + 1, tm->tm_year + 1900);
}
int gunFarkiHesapla(const char* tarih1, const char* tarih2) {
    int gun1, ay1, yil1;
    int gun2, ay2, yil2;
    sscanf(tarih1, "%d/%d/%d", &gun1, &ay1, &yil1);
    sscanf(tarih2, "%d/%d/%d", &gun2, &ay2, &yil2);

    struct tm tm1 = {0}, tm2 = {0};
    tm1.tm_year = yil1 - 1900;
    tm1.tm_mon = ay1 - 1;
    tm1.tm_mday = gun1;

    tm2.tm_year = yil2 - 1900;
    tm2.tm_mon = ay2 - 1;
    tm2.tm_mday = gun2;

    time_t t1 = mktime(&tm1);
    time_t t2 = mktime(&tm2);
    return (int)(difftime(t2, t1) / (60 * 60 * 24));
}
void kitapOduncAl(Kitap** baslangic, Ogrenci** ogrenciListesi, OduncIslem** oduncIslemListesi) {
    if (*baslangic == NULL) {
        printf("UYARI! Liste boş!\n");
        return;
    }
    char isbn[14], ogrenciNo[9];
    printf("Ödünç alınacak kitabın ISBN : ");
    scanf("%s", isbn);
    while (getchar() != '\n');
    printf("Ögrenci numarası: ");
    scanf("%s", ogrenciNo);
    while (getchar() != '\n');
    Ogrenci* ogrenci = ogrenciAra(*ogrenciListesi, ogrenciNo);

    if (strlen(ogrenciNo) != 8) {
        printf("Ögrenci numarasi 8 haneli olmalıdır!\n");
        return;
    }
    if (ogrenci == NULL) {
        printf("Bbu numara ile kayıtlı öğrenci bulunmamaktadır.\n");
        return;
    }
    if (ogrenci->puan < 0) {
        printf("Bu öğrencinin kütüphane puanı 0'dan düşük olduğu için daha fazla hizmet alamaz.\n");
        return;
    }
    Kitap* kitap = *baslangic;
    while (kitap != NULL && strcmp(kitap->isbn, isbn) != 0) {
        kitap = kitap->sonraki;
    }
    if (kitap == NULL) {
        printf("Bu ISBN'ye sahip kayıtlı kitap bulunamadı!\n");
        return;
    }
    if (ogrenciOduncKontrol(*baslangic, ogrenciNo) >= 3) {
        printf("Ögrenci aynı anda en fazla 3 tane kitap ödünc alabilir.\n");
        return;
    }
    if (ayniKitapKontrol(kitap, ogrenciNo)) {
        printf("Öğrenci bu kitabı zaten ödünç almış.\n");
        return;
    }
    KitapOrnegi* ornek = kitap->ornekler;
    while (ornek != NULL) {
        if (strcmp(ornek->oduncDurumu, "RAFTA") == 0) {
            strcpy(ornek->oduncDurumu, ogrenciNo);
            bugununTarihiniAl(ornek->oduncAlmaTarihi);
            strcpy(ornek->iadeTarihi, "");
            OduncIslem* yeniIslem = (OduncIslem*)malloc(sizeof(OduncIslem));
            if (yeniIslem != NULL) {
                strcpy(yeniIslem->ogrenciNo, ogrenciNo);
                strcpy(yeniIslem->etiketNo, ornek->etiketNo);
                yeniIslem->islemTuru = 0;
                strcpy(yeniIslem->tarih, ornek->oduncAlmaTarihi);
                yeniIslem->sonraki = *oduncIslemListesi;
                *oduncIslemListesi = yeniIslem;
                oduncIslemleriDosyayaKaydet(*oduncIslemListesi);
            }
            kitaplariDosyayaKaydet(*baslangic);
            printf("Kitap ödünç alındı. Son iade tarihi 14 gün sonra\n");
            return;
        }
        ornek = ornek->sonraki;
    }
    printf("Kitabın tüm örnekleri ödünç alınmış durumdadır.Rafta şuanlık bu kitaptan bulunmamaktadır.\n");
}
void kitapIadeEt(Kitap** baslangic, Ogrenci** ogrenciListesi, OduncIslem** oduncIslemListesi){
    if (*baslangic == NULL) {
        printf("UYARI! Liste boş!\n");
        return;
    }
    char isbn[14], ogrenciNo[9];
    printf("Iade edilecek kitabin ISBN : ");
    scanf("%s", isbn);
    while (getchar() != '\n');

    printf("Ögrenci numarasi:");
    scanf("%s", ogrenciNo);
    while (getchar() != '\n');
    Ogrenci* ogrenci = ogrenciAra(*ogrenciListesi, ogrenciNo);
    if (ogrenci == NULL) {
        printf("UYARI! Bu numara ile kayıtlı öğrenci bulunmamaktadır.\n");
        return;
    }
    Kitap* kitap = *baslangic;
    while (kitap != NULL && strcmp(kitap->isbn, isbn) != 0) {
        kitap = kitap->sonraki;
    }

    if (kitap == NULL) {
        printf("UYARI! Bu ISBN'ye sahip kayıtlı kitap bulunamadı.\n");
        return;
    }
    KitapOrnegi* ornek = kitap->ornekler;
    while (ornek != NULL) {
        if (strcmp(ornek->oduncDurumu, ogrenciNo) == 0) {
            char bugun[11];
            bugununTarihiniAl(bugun);

            int gunFarki = gunFarkiHesapla(ornek->oduncAlmaTarihi, bugun);
            if (gunFarki > 14){
                printf("UYARI! Kitabın son iade tarihinin üzerinden %d gün geçmiştir.\n", gunFarki - 14);
                ogrenci->puan -= 10;
                if (ogrenci->puan < 0) ogrenci->puan = 0;
                printf("İade tarihi gecikme cezası: -10 puan\n");
                printf("Ögrencinin yeni kütüphane puanı: %d\n", ogrenci->puan);
                kaydet(*ogrenciListesi);
            }
            strcpy(ornek->oduncDurumu, "RAFTA");
            strcpy(ornek->iadeTarihi, bugun);
            OduncIslem* yeniIslem = (OduncIslem*)malloc(sizeof(OduncIslem));
            if (yeniIslem != NULL){
                strcpy(yeniIslem->ogrenciNo, ogrenciNo);
                strcpy(yeniIslem->etiketNo, ornek->etiketNo);
                yeniIslem->islemTuru = 1;
                strcpy(yeniIslem->tarih, bugun);
                yeniIslem->sonraki = *oduncIslemListesi;
                *oduncIslemListesi = yeniIslem;
                oduncIslemleriDosyayaKaydet(*oduncIslemListesi);
            }
            kitaplariDosyayaKaydet(*baslangic);
            printf("Kitap iade edildi!\n");
            return;
        }
        ornek = ornek->sonraki;
    }
    printf("Bu öğrenci ödünç kitap almamıştır.\n");
}
void kitapBilgisiGoruntule(Kitap* baslangic, KitapYazar* iliskiler, int iliskiSayisi, Yazar* yazarListesi) {
    Kitap* kitap = baslangic;
    char kitapAdi[50];
    int control = 0;
    int i;
    printf("Kitap adını giriniz: ");
    fgets(kitapAdi, sizeof(kitapAdi), stdin);
    kitapAdi[strcspn(kitapAdi, "\n")] = 0;
    while (kitap != NULL) {
        if (strstr(kitap->isim, kitapAdi) != NULL) {
            printf("\nKitap Bilgileri:\n");
            printf("Ad: %s\n", kitap->isim);
            printf("ISBN: %s\n", kitap->isbn);
            printf("Toplam Adet: %d\n", kitap->adet);
            printf("\nYazarlar:\n");
            for (i = 0; i < iliskiSayisi; i++) {
                if (strcmp(iliskiler[i].isbn, kitap->isbn) == 0) {
                    Yazar* yazar = yazarBul(yazarListesi, iliskiler[i].yazarID);
                    if (yazar != NULL) {
                        printf("- %s %s\n", yazar->ad, yazar->soyad);
                    }
                }
            }
            printf("\nKitap Örnekleri:\n");
            KitapOrnegi* ornek = kitap->ornekler;
            while (ornek != NULL) {
                printf("Etiket No: %s\n", ornek->etiketNo);
                printf("Durum: %s\n", ornek->oduncDurumu);
                if (strcmp(ornek->oduncDurumu, "RAFTA") != 0) {
                    printf("Ödünç Alma Tarihi: %s\n", ornek->oduncAlmaTarihi);
                    printf("İade Tarihi: %s\n", ornek->iadeTarihi);
                }
                printf("----------------------------\n");
                ornek = ornek->sonraki;
            }
            control = 1;
        }
        kitap = kitap->sonraki;
    }
    if (!control) {
        printf("UYARI! Kitap bulunamadı.\n");
    }
}
void raftakiKitaplariListele(Kitap* baslangic) {
    Kitap* kitap = baslangic;
    int control = 0;
    int rafcontrol=0;
    int control2=0;
    printf("\nRaftaki Kitaplar\n");
    printf("------------------------\n");
    while (kitap != NULL) {
        KitapOrnegi* ornek = kitap->ornekler;
        rafcontrol = 0;
        control2=0;
        while (ornek != NULL && control2==0) {
            if (strcmp(ornek->oduncDurumu, "RAFTA") == 0) {
                rafcontrol = 1;
                control2=1;
            }
            ornek = ornek->sonraki;
        }
        if (rafcontrol) {
            printf("Kitap: %s\n", kitap->isim);
            printf("ISBN: %s\n", kitap->isbn);
            printf("Raftaki Örnek Sayısı: ");
            int raftaSayisi = 0;
            ornek = kitap->ornekler;
            while (ornek != NULL) {
                if (strcmp(ornek->oduncDurumu, "RAFTA") == 0) {
                    raftaSayisi++;
                }
                ornek = ornek->sonraki;
            }
            printf("%d\n", raftaSayisi);
            printf("------------------------\n");
            control= 1;
        }
        kitap = kitap->sonraki;
    }
    if (!control) {
        printf("Rafta kitap bulunmamaktadır.\n");
    }
}
void gecikmeliKitaplariListele(Kitap* baslangic, Ogrenci* ogrenciListesi) {
    Kitap* kitap = baslangic;
    int control = 0;
    int gunFarki;
    printf("\nZamanında Teslim Edilmeyen Kitaplar\n");
    printf("\n");
    char bugun[11];
    bugununTarihiniAl(bugun);
    while (kitap != NULL) {
        KitapOrnegi* ornek = kitap->ornekler;
        while (ornek != NULL) {
            if (strcmp(ornek->oduncDurumu, "RAFTA") != 0) {
                 gunFarki = gunFarkiHesapla(ornek->oduncAlmaTarihi, bugun);
                if (gunFarki > 14) {
                    printf("Kitap: %s\n", kitap->isim);
                    printf("ISBN: %s\n", kitap->isbn);
                    printf("Etiket No: %s\n", ornek->etiketNo);
                    printf("Ödünç Alan Öğrenci: %s\n", ornek->oduncDurumu);
                    printf("Ödünç Alma Tarihi: %s\n", ornek->oduncAlmaTarihi);
                    printf("Gecikme Süresi: %d gün\n", gunFarki - 14);
                    printf("--------------------------------------\n");
                    control = 1;
                }
            }
            ornek = ornek->sonraki;
        }
        kitap = kitap->sonraki;
    }
    if (!control) {
        printf("Gecikmeli kitap bulunmamaktadır.\n");
    }
}
void kitapMenu() {
    printf("\nKITAP YONETIM SISTEMI(KYS)\n");
    printf("1. Kitap Ekle\n");
    printf("2. Kitap Sil\n");
    printf("3. Kitap Guncelle\n");
    printf("4. Kitap Bilgisi Görüntüle\n");
    printf("5. Raftaki Kitapları Listele\n");
    printf("6. Zamanında Teslim Edilmeyen Kitapları Listele\n");
    printf("7. Kitap-Yazar Eşleştir\n");
    printf("8. Kitabın Yazarını Güncelle\n");
    printf("9. Ana Menuye Don\n");
    printf("Seciminiz: ");
}
void kitapProgramDongusu(Kitap** baslangic, Ogrenci** ogrenciListesi, OduncIslem** oduncIslemListesi, KitapYazar** iliskiler, int* iliskiSayisi, Yazar* yazarListesi) {
    int secim;
    while (1) {
        kitapMenu();
        if (scanf("%d", &secim) == 1) {
            getchar();
            switch (secim) {
                case 1:
                    kitapEkle(baslangic);
                    break;
                case 2:
                    kitapSil(baslangic);
                    break;
                case 3:
                    kitapGuncelle(baslangic);
                    break;
                case 4:
                    kitapBilgisiGoruntule(*baslangic, *iliskiler, *iliskiSayisi, yazarListesi);
                    break;
                case 5:
                    raftakiKitaplariListele(*baslangic);
                    break;
                case 6:
                    gecikmeliKitaplariListele(*baslangic, *ogrenciListesi);
                    break;
                case 7:
                    {  char localisbn[14];
                       int localyazarID;
                        printf("ISBN (13 haneli): ");
                        scanf("%13s", localisbn);
                        while (getchar() != '\n');
                        printf("Yazar ID: ");
                        scanf("%d", &localyazarID);
                        while (getchar() != '\n');
                        kitapYazarIliskiEkle(iliskiler, iliskiSayisi, localisbn, localyazarID, yazarListesi, *baslangic);
                    }
                    break;
                case 8:
                    printf("Güncellenecek kitabın ISBN'si: ");
                    char isbn[14];
                    scanf("%13s", isbn);
                    while (getchar() != '\n');
                    printf("Yeni yazar ID: ");
                    int yeniYazarID;
                    int eskiYazarID = -1;
                    int i;
                    int control = 0;
                    scanf("%d", &yeniYazarID);
                    while (getchar() != '\n');
                    for (i = 0; i < *iliskiSayisi && !control; i++) {
                        if (strcmp((*iliskiler)[i].isbn, isbn) == 0) {
                            eskiYazarID = (*iliskiler)[i].yazarID;
                            control = 1;
                        }
                    }
                    if (eskiYazarID != -1) {
                        kitapYazarIliskiGuncelle(iliskiler, iliskiSayisi, isbn, eskiYazarID, isbn, yeniYazarID, yazarListesi);
                    } else {
                        printf("Kitap-yazar ilişkisi bulunamadı.\n");
                    }
                    break;
                case 9:
                    return;
                default:
                    printf("Geçersiz seçim!\n");
            }
        } else {
            printf("Geçersiz seçim!\n");
            while (getchar() != '\n');
        }
    }
}
void kitapYazarIliskileriniDosyadanYukle(KitapYazar** iliskiler, int* iliskiSayisi, Yazar* yazarListesi) {
    FILE* dosya = fopen("KitapYazar.csv", "r");
    if (dosya == NULL) {
        printf("UYARI! KitapYazar.csv dosyası bulunamadı.\n");
        return;
    }
    char satir[256];
    int satirSayisi = 0;
    while (fgets(satir, sizeof(satir), dosya)) {
        satirSayisi++;
    }
    satirSayisi--;
    *iliskiler = malloc(satirSayisi * sizeof(**iliskiler));
    if (*iliskiler == NULL) {
        printf("BELLEK HATASI.\n");
        fclose(dosya);
        return;
    }
    rewind(dosya);
    fgets(satir, sizeof(satir), dosya);

    *iliskiSayisi = 0;
    while (fgets(satir, sizeof(satir), dosya)) {
        char isbn[14];
        int yazarID;

        if (sscanf(satir, "%[^,],%d", isbn, &yazarID) == 2) {
            if (isbnKontrol(NULL, isbn) && yazarIDKontrol(yazarListesi, yazarID)) {
                strncpy((*iliskiler)[*iliskiSayisi].isbn, isbn, 13);
                (*iliskiler)[*iliskiSayisi].isbn[13] = '\0';
                (*iliskiler)[*iliskiSayisi].yazarID = yazarID;
                (*iliskiSayisi)++;
            } else {
                printf("UYARI! Geçersiz kitap-yazar ilişkisi atlanmak zorunda kaldı.(ISBN: %s, YazarID: %d)\n", isbn, yazarID);
            }
        }
    }
    fclose(dosya);
}
void kitapYazarIliskileriniDosyayaKaydet(KitapYazar* iliskiler, int iliskiSayisi) {
    int i;
    if (iliskiler == NULL || iliskiSayisi <= 0) {
        printf("İlişki bulunamadı.\n");
        return;
    }
    FILE* dosya = fopen("KitapYazar.csv", "w");
    if (dosya == NULL) {
        printf("UYARI! KitapYazar.csv dosyası açılamadı.\n");
        return;
    }
    fprintf(dosya, "isbn,yazarID\n");
    for (i = 0; i < iliskiSayisi; i++) {
        fprintf(dosya, "%s,%d\n",iliskiler[i].isbn,iliskiler[i].yazarID);
    }
    
    fclose(dosya);
}
int kitapYazarIliskiKontrol(KitapYazar* iliskiler, int iliskiSayisi, const char* isbn, int yazarID) {
    int i;
    if (iliskiler == NULL || iliskiSayisi <= 0) {
        return 0;
    }
    for (i = 0; i < iliskiSayisi; i++) {
        if (strcmp(iliskiler[i].isbn, isbn) == 0 && iliskiler[i].yazarID == yazarID) {
            return 1;
        }
    }
    return 0;
}
void kitapYazarIliskiEkle(KitapYazar** iliskiler, int* iliskiSayisi, const char* isbn, int yazarID, Yazar* yazarListesi, Kitap* kitapListesi) {
    if (strlen(isbn) != 13) {
        printf("ISBN 13 haneli olmalıdır.\n");
        return;
    }
    if (yazarID <= 0) {
        printf("ID geçersiz.\n");
        return;
    }
    Kitap* kitap = kitapListesi;
    int kitapVar = 0;
    int control = 0;
    while (kitap != NULL && control == 0) {
        if (strcmp(kitap->isbn, isbn) == 0) {
            kitapVar = 1;
            control = 1;
        }
        kitap = kitap->sonraki;
    }
    if (!kitapVar) {
        printf("Bu ISBN sahip kitap bulunmamaktadır.\n");
        return;
    }
    if (!yazarIDKontrol(yazarListesi, yazarID)) {
        printf("Bu ID'ye sahip yazar bulunamadı.\n");
        return;
    }
    if (kitapYazarIliskiKontrol(*iliskiler, *iliskiSayisi, isbn, yazarID)) {
        printf("Bu yazar-kitap iliskisi hali hazırda bulunmaktadır.\n");
        return;
    }
    KitapYazar* yeniIliskiler = (KitapYazar*)realloc(*iliskiler, (*iliskiSayisi + 1) * sizeof(KitapYazar));
    if (yeniIliskiler == NULL) {
        printf("BELLEK HATASI.\n");
        return;
    }
    *iliskiler = yeniIliskiler;
    strncpy((*iliskiler)[*iliskiSayisi].isbn, isbn, 13);
    (*iliskiler)[*iliskiSayisi].isbn[13] = '\0';
    (*iliskiler)[*iliskiSayisi].yazarID = yazarID;
    (*iliskiSayisi)++;
    kitapYazarIliskileriniDosyayaKaydet(*iliskiler, *iliskiSayisi);
    printf("Kitap-Yazar iliskisi eklendi.\n");
}
void kitapYazarIliskiGuncelle(KitapYazar** iliskiler, int* iliskiSayisi, const char* eskiIsbn, int eskiYazarID, const char* yeniIsbn, int yeniYazarID,Yazar* yazarListesi) {
    int i;
    int index = -1;
    int control = 0;
    if (*iliskiler == NULL || *iliskiSayisi <= 0) {
        printf("Liste boş.\n");
        return;
    }
    if (!isbnKontrol(NULL, eskiIsbn)) {
        printf("Eski ISBN sahip kitap bulunamadı.\n");
        return;
    }
    if (!yazarIDKontrol(yazarListesi, eskiYazarID)) {
        printf("Eski ID'ye sahip yazar bulunamadı.\n");
        return;
    }
    if (!isbnKontrol(NULL, yeniIsbn)) {
        printf("Yeni ISBN sahip kitap bulunamadı.\n");
        return;
    }
    if (!yazarIDKontrol(yazarListesi, yeniYazarID)) {
        printf("Yeni ID'ye sahip yazar bulunamadı.\n");
        return;
    }
    for (i = 0; i < *iliskiSayisi && control== 0; i++) {
        if (strcmp((*iliskiler)[i].isbn, eskiIsbn) == 0 && (*iliskiler)[i].yazarID == eskiYazarID) {
            index = i;
            control= 1;
        }
    }
    if (index == -1) {
        printf("İlişki bulunamadı.\n");
        return;
    }
    if (kitapYazarIliskiKontrol(*iliskiler, *iliskiSayisi, yeniIsbn, yeniYazarID)) {
        printf("Yeni ilişki zaten bulunmaktadır.\n");
        return;
    }
    strncpy((*iliskiler)[index].isbn, yeniIsbn, 13);
    (*iliskiler)[index].isbn[13] = '\0';
    (*iliskiler)[index].yazarID = yeniYazarID;
    kitapYazarIliskileriniDosyayaKaydet(*iliskiler, *iliskiSayisi);
    printf("Kitap-Yazar iliskisi güncellendi.\n");
}
void oduncIslemleriDosyadanYukle(OduncIslem** baslangic) {
    FILE* dosya = fopen("OduncIslemler.csv", "r");
    if (dosya == NULL) {
        printf("OduncIslemler.csv dosyası bulunamadı.\n");
        return;
    }
    char satir[256];
    fgets(satir, sizeof(satir), dosya); // Başlık satırı
    while (fgets(satir, sizeof(satir), dosya)) {
        OduncIslem* yeni = malloc(sizeof(OduncIslem));
        if (yeni == NULL) {
            printf("Bellek hatası!");
            fclose(dosya);
            return;
        }
        char* sym = strtok(satir, ",");
        if (sym!= NULL) strcpy(yeni->ogrenciNo,sym);
        sym= strtok(NULL, ",");
        if (sym != NULL) strcpy(yeni->etiketNo, sym);
        sym= strtok(NULL, ",");
        if (sym!= NULL) yeni->islemTuru = atoi(sym);
        sym= strtok(NULL, ",");
        if (sym != NULL) strcpy(yeni->tarih,strtok(sym,"\n"));
        yeni->sonraki = *baslangic;
        *baslangic = yeni;
    }
    fclose(dosya);
}
void oduncIslemleriDosyayaKaydet(OduncIslem* baslangic) {
    FILE* dosya = fopen("OduncIslemler.csv", "w");
    if (dosya == NULL) {
        printf("OduncIslemler.csv dosyası açılamadı.\n");
        return;
    }
    fprintf(dosya, "ogrenciNo,etiketNo,islemTuru,tarih\n");
    while (baslangic != NULL) {
        fprintf(dosya, "%s,%s,%d,%s\n", baslangic->ogrenciNo, baslangic->etiketNo, baslangic->islemTuru, baslangic->tarih);
        baslangic = baslangic->sonraki;
    }
    fclose(dosya);
}
void oduncIslemEkle(OduncIslem** baslangic) {
    OduncIslem* yeni = (OduncIslem*)malloc(sizeof(OduncIslem));
    if (yeni == NULL) {
        printf("BELLEK HATASI.\n");
        return;
    }
    printf("Ogrenci No: ");
    scanf("%s", yeni->ogrenciNo);
    printf("Etiket No: ");
    scanf("%s", yeni->etiketNo);
    printf("Islem Turu (0 = Odunc, 1 = Teslim): ");
    scanf("%d", &yeni->islemTuru);
    printf("Tarih (GG/AA/YYYY): ");
    scanf("%s", yeni->tarih);
    yeni->sonraki = *baslangic;
    *baslangic = yeni;
    oduncIslemleriDosyayaKaydet(*baslangic);
    printf("Ödünç işlemi başarıyla gerçekleşti.\n");
}
void oduncIslemSil(OduncIslem** baslangic) {
    char etiketNo[MAX_ETIKET_NO];
    printf("Silinecek işlemin etiket numarası: ");
    scanf("%s", etiketNo);
    OduncIslem* gecici = *baslangic;
    OduncIslem* onceki = NULL;
    while (gecici != NULL && strcmp(gecici->etiketNo, etiketNo) != 0) {
        onceki = gecici;
        gecici = gecici->sonraki;
    }
    if (gecici == NULL) {
        printf("İşlem bulunamadı.\n");
        return;
    }
    if (onceki == NULL) {
        *baslangic = gecici->sonraki;
    } else {
        onceki->sonraki = gecici->sonraki;
    }
    free(gecici);
    oduncIslemleriDosyayaKaydet(*baslangic);
    printf("Ödünç işlemi başarıyla silindi.\n");
}
void oduncIslemGuncelle(OduncIslem** baslangic) {
    char etiketNo[MAX_ETIKET_NO];
    printf("Güncellenecek işlemin etiket numarası: ");
    scanf("%s", etiketNo);
    OduncIslem* gecici = *baslangic;
    while (gecici != NULL && strcmp(gecici->etiketNo, etiketNo) != 0) {
        gecici = gecici->sonraki;
    }

    if (gecici == NULL) {
        printf("İşlem Bulunamadı.\n");
        return;
    }
    printf("Yeni Ögrenci No: ");
    scanf("%s", gecici->ogrenciNo);
    printf("Yeni İslem Turu (0 -> Odunc, 1 -> Teslim): ");
    scanf("%d", &gecici->islemTuru);
    printf("Yeni Tarih (GG/AA/YYYY): ");
    scanf("%s", gecici->tarih);
    oduncIslemleriDosyayaKaydet(*baslangic);
    printf("Ödünç işlemi başarıyla güncellendi.\n");
}
void oduncIslemListele(OduncIslem* baslangic) {
    OduncIslem* gecici = baslangic;
    if (baslangic == NULL) {
        printf("Odunc islem listesi bos!\n");
        return;
    }
    printf("\n       ÖDÜNÇ ISLEMLERI LISTESI        \n");
    printf("\n");
    printf("Ögrenci   Etiket   Islem   Tarih\n");
    printf("----------------------------------------\n");
    while (gecici != NULL) {
        printf("%-8s %-7s %-6s %s\n",gecici->ogrenciNo,gecici->etiketNo,gecici->islemTuru == 0 ? "Odunc" : "Teslim",gecici->tarih);
        gecici = gecici->sonraki;
    }
    printf("----------------------------------------\n");
}
void temizleOgrenci(Ogrenci** baslangic) {
    Ogrenci* temp = *baslangic;
    while (temp != NULL) {
        Ogrenci* sonraki = temp->sonraki;
        free(temp);
        temp = sonraki;
    }
    *baslangic = NULL;
}
void temizleYazar(Yazar** baslangic) {
    Yazar* temp = *baslangic;
    while (temp != NULL) {
        Yazar* sonraki = temp->next;
        free(temp);
        temp = sonraki;
    }
    *baslangic = NULL;
}
void temizleKitap(Kitap** baslangic) {
    Kitap* temp = *baslangic;
    while (temp != NULL) {
        Kitap* sonraki = temp->sonraki;
        ornekleriTemizle(&(temp->ornekler));
        free(temp);
        temp = sonraki;
    }
    *baslangic = NULL;
}
void temizleOduncIslem(OduncIslem** baslangic) {
    OduncIslem* temp = *baslangic;
    while (temp != NULL) {
        OduncIslem* sonraki = temp->sonraki;
        free(temp);
        temp = sonraki;
    }
    *baslangic = NULL;
}

