
#include "NotDefteri.h"
#include <cassert>
#include <cmath>
#include <cstdio>
#include <iostream>
#include <memory>

int main() {
    using namespace okul;

    // 1. Ogrenci dogrulama ve karsilastirma testleri
    Ogrenci gecersiz1("12", "", "Yilmaz");
    Ogrenci gecersiz2("12345678a", "Ali", "Veli");
    Ogrenci gecerli1("202612345", "Ayse", "Yilmaz");
    Ogrenci gecerli2("202612345", "Farkli", "Isim");
    assert(!gecersiz1.gecerliMi());
    assert(!gecersiz2.gecerliMi());
    assert(gecerli1.gecerliMi());
    assert(gecerli1 == gecerli2);

    // 2. Degerlendirme polimorfizmi ve ortalama testi
    auto ders = std::make_shared<const DersTanimi>(DersTanimi{"BILB2001", "Yazilim Gelistirme I", 5});
    DersKaydi kayit(ders);
    kayit += std::make_unique<Sinav>("Ara Sinav", 40.0, 78.0);
    kayit += std::make_unique<Odev>("Lab Odevleri", 20.0, 90.0, 1);
    kayit += std::make_unique<Proje>("Donem Projesi", 40.0, 85.0, 90.0);
    assert(std::abs(kayit.ortalama() - 82.4) < 1e-6);
    assert(kayit.agirlikTamMi());
    assert(harfNotu(82.4) == "BB");
    assert(harfNotu(49.9) == "FF");

    // 3. Odev ceza siniri
    Odev gecikmeli("Gec Odev", 100.0, 30.0, 5);
    assert(std::abs(gecikmeli.puan() - 0.0) < 1e-6);

    // 4. Liste<T> ve aralik-tabanli for testi
    Liste<Ogrenci> liste;
    assert(liste.bosMu());
    liste.ekleSona(Ogrenci("202600001", "Can", "Demir"));
    liste.ekleSona(Ogrenci("202600002", "Ece", "Ak"));
    assert(liste.boyut() == 2);
    int sayac = 0;
    for (const auto& o : liste) {
        (void)o;
        ++sayac;
    }
    assert(sayac == 2);

    // 5. NotDefteri ornek veri, E1 (Obek), E2 (BST), E3 (Hash) ve E5 (Algoritmalar)
    NotDefteri defter;
    defter.ornekVeriEkle();

    // E3: O(1) arama
    assert(defter.ogrenciBul("202612345") != nullptr);
    assert(defter.ogrenciBul("999999999") == nullptr);

    // E1: Onur listesi (Ilk 2)
    const auto onur = defter.onurListesi(2);
    assert(onur.size() == 2);
    assert(onur[0].first >= onur[1].first);

    // E2: Alfabetik sinif listesi (Arslan -> Kaya -> Yilmaz)
    const auto alfabetik = defter.alfabetikSinifListesi();
    assert(alfabetik.size() == 3);
    assert(alfabetik[0].soyad() == "Arslan");
    assert(alfabetik[1].soyad() == "Kaya");
    assert(alfabetik[2].soyad() == "Yilmaz");

    // E5: Generic algoritmalar
    const auto kalanlar = defter.derstenKalanlar("BILB2001");
    assert(kalanlar.size() == 1);
    assert(kalanlar[0].no == "202612347");

    // E4: Istisna siniflari testi
    bool hataYakalandi = false;
    try {
        defter.notEkle("999999999", "BILB2001", std::make_unique<Sinav>("Test", 10.0, 50.0));
    } catch (const OgrenciBulunamadi&) {
        hataYakalandi = true;
    }
    assert(hataYakalandi);

    // E6: Dosyaya kaydetme ve geri yukleme testi
    const std::string testDosyasi = "test_notdefteri.txt";
    assert(defter.dosyayaKaydet(testDosyasi));
    NotDefteri yuklenenDefter;
    assert(yuklenenDefter.dosyadanYukle(testDosyasi));
    assert(yuklenenDefter.ogrenciler().boyut() == 3);
    assert(std::abs(yuklenenDefter.karneGetir("202612345")->gano() - 3.00) < 1e-6);
    std::remove(testDosyasi.c_str());

    std::cout << "Tum zorunlu ve ek puan testleri basariyla gecti!\n";
    return 0;
}