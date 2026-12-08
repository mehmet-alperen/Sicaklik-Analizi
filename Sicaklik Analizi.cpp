#include <iostream>

using namespace std;

int main() {
    // const kullanmak yerine normal bir degisken tanimliyoruz
    int gunSayisi = 50;

    // vector yerine temel C++ dizisi (array) kullaniyoruz
    int sicakliklar[50];

    // cstdlib ve ctime kutuphanelerini (rand ve time) sildigimiz icin,
    // bilgisayarin gercekten rastgele sayi uretmesi zorlasir. 
    // Bunun yerine dongu icinde surekli degisen basit bir matematiksel 
    // islem yaparak rastgeleymis gibi gorunen sayilar uretiyoruz.
    int sahteRastgeleSayi = 12; // Baslangic icin siradan bir deger

    cout << "--- Uretilen 50 Gunluk Sicaklik Degerleri ---" << endl;
    for (int i = 0; i < gunSayisi; i++) {
        // Degeri her adimda karsiklastirmak icin formulumuz
        sahteRastgeleSayi = (sahteRastgeleSayi * 17 + 43) % 101;

        // 0 ile 100 arasindaki degeri, -20 ile 80 arasina kaydiriyoruz
        sicakliklar[i] = sahteRastgeleSayi - 20;

        cout << sicakliklar[i] << "\t";
        if ((i + 1) % 10 == 0) {
            cout << endl; // Her 10 adimda bir alt satira in
        }
    }
    cout << "=============================================\n";

    // A) Ortalama Sicaklik
    double toplam = 0;
    for (int i = 0; i < gunSayisi; i++) {
        toplam = toplam + sicakliklar[i];
    }
    double ortalama = toplam / gunSayisi;

    cout << "\nA) Ortalama Sicaklik" << endl;
    cout << "   Tum gunlerin ortalamasi: " << ortalama << " derece\n";

    // B) Kritik Gun Analizi
    int kirkUstu = 0;
    int sifirAlti = 0;
    int yirmibesOlan = 0;

    for (int i = 0; i < gunSayisi; i++) {
        if (sicakliklar[i] > 40) {
            kirkUstu = kirkUstu + 1;
        }
        if (sicakliklar[i] < 0) {
            sifirAlti = sifirAlti + 1;
        }
        if (sicakliklar[i] == 25) {
            yirmibesOlan = yirmibesOlan + 1;
        }
    }
    cout << "\nB) Kritik Gun Analizi" << endl;
    cout << "   - 40 dereceden yuksek gun sayisi: " << kirkUstu << endl;
    cout << "   - 0 dereceden dusuk gun sayisi  : " << sifirAlti << endl;
    cout << "   - Tam olarak 25 derece olan gun : " << yirmibesOlan << endl;

    // C) En Uzun Artis Serisi
    int enUzunSeri = 1;
    int guncelSeri = 1;

    for (int i = 1; i < gunSayisi; i++) {
        if (sicakliklar[i] > sicakliklar[i - 1]) {
            guncelSeri = guncelSeri + 1;
        }
        else {
            if (guncelSeri > enUzunSeri) {
                enUzunSeri = guncelSeri;
            }
            guncelSeri = 1;
        }
    }
    // Dongu bittiginde hala devam eden bir seri varsa rekoru guncelle
    if (guncelSeri > enUzunSeri) {
        enUzunSeri = guncelSeri;
    }
    cout << "\nC) En Uzun Artis Serisi" << endl;
    cout << "   - Arka arkaya artan en uzun sure: " << enUzunSeri << " gun\n";

    // D) Ani Degisim Analizi
    int aniDegisimSayisi = 0;
    for (int i = 1; i < gunSayisi; i++) {
        int fark = sicakliklar[i] - sicakliklar[i - 1];

        // abs() kutuphane fonksiyonu yerine manuel mutlak deger:
        // Eger fark negatifse, -1 ile carparak pozitife ceviririz.
        if (fark < 0) {
            fark = fark * -1;
        }

        if (fark > 15) {
            aniDegisimSayisi = aniDegisimSayisi + 1;
        }
    }
    cout << "\nD) Ani Degisim Analizi" << endl;
    cout << "   - 15 dereceden buyuk fark olan (ani degisim) gun sayisi: " << aniDegisimSayisi << endl;

    // E) Tekrar Eden Degerler
    // map() ve auto const yerine "Frekans Dizisi (Sayac Dizisi)" kullaniyoruz.
    // Sicakliklarimiz -20 ile 80 arasinda oldugu icin toplam 101 farkli ihtimal var.
    int frekanslar[101];

    // Ilk olarak sayac dizisindeki her seyi 0'liyoruz
    for (int i = 0; i < 101; i++) {
        frekanslar[i] = 0;
    }

    // Sicakliklari sayiyoruz
    for (int i = 0; i < gunSayisi; i++) {
        // Dizilerin indeksi eksi (negatif) olamaz.
        // Bu yuzden -20 derecenin 0. indekse gelmesi icin 20 ekliyoruz.
        int indeks = sicakliklar[i] + 20;
        frekanslar[indeks] = frekanslar[indeks] + 1;
    }

    cout << "\nE) Tekrar Eden Degerler" << endl;
    bool tekrarEdenBulundu = false;

    for (int i = 0; i < 101; i++) {
        if (frekanslar[i] > 1) { // Eger deger 1'den buyukse birden fazla gecmistir
            // Indeksi geriye dondurerek gercek sicakligi buluyoruz
            int gercekSicaklik = i - 20;
            cout << "   - " << gercekSicaklik << " derece: " << frekanslar[i] << " kez tekrar etti." << endl;
            tekrarEdenBulundu = true;
        }
    }

    if (tekrarEdenBulundu == false) {
        cout << "   - Tekrar eden hicbir deger bulunmadi.\n";
    }

    return 0;
}