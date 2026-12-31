
#include "NotDefteri.h"
#include <iomanip>
#include <iostream>
#include <limits>
#include <memory>
#include <string>

namespace {

void girisTamponunuTemizle() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int tamsayiOku(const std::string& istem) {
    int deger = 0;
    std::cout << istem;
    while (!(std::cin >> deger)) {
        girisTamponunuTemizle();
        std::cout << "Gecersiz giris. Lutfen bir sayi girin: ";
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return deger;
}

double ondalikOku(const std::string& istem) {
    double deger = 0.0;
    std::cout << istem;
    while (!(std::cin >> deger)) {
        girisTamponunuTemizle();
        std::cout << "Gecersiz giris. Lutfen sayisal bir deger girin: ";
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return deger;
}

std::string satirOku(const std::string& istem) {
    std::cout << istem;
    std::string satir;
    std::getline(std::cin, satir);
    return satir;
}

void menuyuGoster() {
    std::cout << "\n****NotDefteri****\n"
              << "1) Ogrenci ekle          2) Ders tanimla           3) Derse kaydet\n"
              << "4) Not gir               5) Karne goster           6) Ders raporu\n"
              << "7) Ornek veri yukle      8) Ogrencileri listele    9) Onur listesi (E1)\n"
              << "10) Alfabetik liste (E2) 11) Gelismis rapor (E5)   12) Dosyaya kaydet (E6)\n"
              << "13) Dosyadan yukle (E6)  0) Cikis\n";
}

} // namespace

int main() {
    okul::NotDefteri defter;
    bool calisiyor = true;

    while (calisiyor) {
        menuyuGoster();
        const int secim = tamsayiOku("Seciminiz: ");

        try {
            switch (secim) {
                case 1: {
                    const std::string no = satirOku("Ogrenci no (9 haneli): ");
                    const std::string ad = satirOku("Ad: ");
                    const std::string soyad = satirOku("Soyad: ");
                    if (defter.ogrenciEkle(okul::Ogrenci(no, ad, soyad))) {
                        std::cout << "Ogrenci basariyla eklendi.\n";
                    } else {
                        std::cout << "Hata: Gecersiz ogrenci bilgisi veya numara zaten kayitli.\n";
                    }
                    break;
                }
                case 2: {
                    const std::string kod = satirOku("Ders kodu: ");
                    const std::string ad = satirOku("Ders adi: ");
                    const int kredi = tamsayiOku("Kredi: ");
                    if (defter.dersEkle(kod, ad, kredi)) {
                        std::cout << "Ders tanimlandi.\n";
                    } else {
                        std::cout << "Hata: Gecersiz ders bilgisi.\n";
                    }
                    break;
                }
                case 3: {
                    const std::string no = satirOku("Ogrenci no: ");
                    const std::string kod = satirOku("Ders kodu: ");
                    auto ders = defter.dersBul(kod);
                    if (defter.derseKaydet(no, ders) != nullptr) {
                        std::cout << "Ogrenci derse kaydedildi.\n";
                    } else {
                        std::cout << "Hata: Ders bulunamadi.\n";
                    }
                    break;
                }
                case 4: {
                    const std::string no = satirOku("Ogrenci no: ");
                    const std::string kod = satirOku("Ders kodu: ");
                    const int tur = tamsayiOku("Degerlendirme turu (1: Sinav, 2: Odev, 3: Proje): ");
                    const std::string ad = satirOku("Degerlendirme adi: ");
                    const double agirlik = ondalikOku("Agirlik (%): ");

                    std::unique_ptr<okul::Degerlendirme> deg;
                    if (tur == 1) {
                        const double ham = ondalikOku("Ham puan: ");
                        if (ham < 0.0 || ham > 100.0) throw okul::GecersizNot("Ham puan 0-100 araliginda olmalidir.");
                        deg = std::make_unique<okul::Sinav>(ad, agirlik, ham);
                    } else if (tur == 2) {
                        const double ham = ondalikOku("Ham puan: ");
                        if (ham < 0.0 || ham > 100.0) throw okul::GecersizNot("Ham puan 0-100 araliginda olmalidir.");
                        const int gecikme = tamsayiOku("Gecikme gunu: ");
                        deg = std::make_unique<okul::Odev>(ad, agirlik, ham, gecikme);
                    } else if (tur == 3) {
                        const double rapor = ondalikOku("Rapor puani (%40): ");
                        const double sunum = ondalikOku("Sunum puani (%60): ");
                        if (rapor < 0.0 || rapor > 100.0 || sunum < 0.0 || sunum > 100.0) {
                            throw okul::GecersizNot("Proje notlari 0-100 araliginda olmalidir.");
                        }
                        deg = std::make_unique<okul::Proje>(ad, agirlik, rapor, sunum);
                    } else {
                        std::cout << "Gecersiz degerlendirme turu.\n";
                        break;
                    }

                    if (defter.notEkle(no, kod, std::move(deg))) {
                        std::cout << "Not kaydedildi.\n";
                    } else {
                        std::cout << "Hata: Ogrenci bu derse kayitli degil.\n";
                    }
                    break;
                }
                case 5: {
                    const std::string no = satirOku("Ogrenci no: ");
                    defter.karneYazdir(no, std::cout);
                    break;
                }
                case 6: {
                    const std::string kod = satirOku("Ders kodu: ");
                    const auto rapor = defter.dersRaporuAl(kod);
                    if (!rapor.bulundu) {
                        std::cout << "Ders bulunamadi.\n";
                    } else if (rapor.ogrenciSayisi == 0) {
                        std::cout << rapor.dersAdi << " dersine kayitli ogrenci yok.\n";
                    } else {
                        std::cout << std::fixed << std::setprecision(2)
                                  << "--- " << rapor.dersAdi << " Raporu ---\n"
                                  << "Kayitli ogrenci: " << rapor.ogrenciSayisi << '\n'
                                  << "Sinif ortalamasi: " << rapor.ortalama << '\n'
                                  << "En yuksek ortalama: " << rapor.enYuksek << '\n'
                                  << "En dusuk ortalama: " << rapor.enDusuk << '\n';
                    }
                    break;
                }
                case 7: {
                    defter.ornekVeriEkle();
                    std::cout << "Ornek veriler yuklendi.\n";
                    break;
                }
                case 8: {
                    std::cout << "--- Kayitli Ogrenciler ---\n";
                    for (const auto& o : defter.ogrenciler()) {
                        std::cout << "  " << o << '\n';
                    }
                    break;
                }
                case 9: {
                    const int n = tamsayiOku("Ilk kac ogrenci listelensin (N): ");
                    if (n <= 0) break;
                    const auto liste = defter.onurListesi(static_cast<std::size_t>(n));
                    std::cout << "--- Onur Listesi (Ilk " << liste.size() << ") ---\n"
                              << std::fixed << std::setprecision(2);
                    for (std::size_t i = 0; i < liste.size(); ++i) {
                        std::cout << (i + 1) << ". " << liste[i].second << " -> GANO: " << liste[i].first << '\n';
                    }
                    break;
                }
                case 10: {
                    std::cout << "--- Alfabetik Sinif Listesi (Soyada Gore BST) ---\n";
                    for (const auto& o : defter.alfabetikSinifListesi()) {
                        std::cout << "  " << o.soyad() << ", " << o.ad() << " (" << o.no() << ")\n";
                    }
                    break;
                }
                case 11: {
                    const std::string kod = satirOku("Ders kodu: ");
                    const auto sirali = defter.dersSiraliListe(kod);
                    const auto kalanlar = defter.derstenKalanlar(kod);
                    const auto hist = defter.harfNotuHistogrami(kod);

                    std::cout << std::fixed << std::setprecision(2) << "--- Ortalamaya Gore Sirali ---\n";
                    for (const auto& b : sirali) {
                        std::cout << "  " << b.adSoyad << ": " << b.ortalama << " (" << b.harf << ")\n";
                    }
                    std::cout << "--- Kalanlar (FD/FF) ---\n";
                    for (const auto& b : kalanlar) {
                        std::cout << "  " << b.adSoyad << ": " << b.ortalama << " (" << b.harf << ")\n";
                    }
                    std::cout << "--- Harf Notu Histogrami ---\n";
                    for (const auto& [harf, adet] : hist) {
                        std::cout << "  " << harf << ": " << std::string(static_cast<std::size_t>(adet), '#')
                                  << " (" << adet << ")\n";
                    }
                    break;
                }
                case 12: {
                    const std::string yol = satirOku("Kaydedilecek dosya adi (or. veri.txt): ");
                    if (defter.dosyayaKaydet(yol)) {
                        std::cout << "Veriler kaydedildi.\n";
                    } else {
                        std::cout << "Hata: Dosya yazilamadi.\n";
                    }
                    break;
                }
                case 13: {
                    const std::string yol = satirOku("Yuklenecek dosya adi (or. veri.txt): ");
                    if (defter.dosyadanYukle(yol)) {
std::cout << "Veriler basariyla yuklendi.\n";
} else {
std::cout << "Hata: Dosya okunamadi.\n";
}
break;
}
case 0:
calisiyor = false;
break;
default:
std::cout << "Gecersiz secim.\n";
break;
}
} catch (const okul::NotDefteriHatasi& e) {
std::cout << "[Islem Hatasi] " << e.what() << '\n';
}
}
return 0;
}



