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

