 #pragma once

#include "Algoritmalar.h"
#include "DersTanimi.h"
#include "HashTablosu.h"
#include "Hatalar.h"
#include "IkiliAramaAgaci.h"
#include "Karne.h"
#include "Liste.h"
#include "Obek.h"
#include "Ogrenci.h"
#include <cstddef>
#include <map>
#include <memory>
#include <ostream>
#include <string>
#include <utility>
#include <vector>

namespace okul {

struct DersRaporu {
    bool bulundu = false;
    std::string dersAdi;
    int ogrenciSayisi = 0;
    double ortalama = 0.0;
    double enYuksek = 0.0;
    double enDusuk = 0.0;
};

struct OgrenciBasari {
    std::string no;
    std::string adSoyad;
    double ortalama = 0.0;
    std::string harf;
};

class NotDefteri {
public:
    bool ogrenciEkle(Ogrenci ogrenci);
    [[nodiscard]] const Ogrenci* ogrenciBul(const std::string& no) const;

    std::shared_ptr<const DersTanimi> dersEkle(const std::string& kod, const std::string& ad, int kredi);
    [[nodiscard]] std::shared_ptr<const DersTanimi> dersBul(const std::string& kod) const;

    DersKaydi* derseKaydet(const std::string& ogrenciNo, const std::shared_ptr<const DersTanimi>& ders);
    bool notEkle(const std::string& ogrenciNo, const std::string& dersKodu, std::unique_ptr<Degerlendirme> deg);

    [[nodiscard]] const Karne* karneGetir(const std::string& ogrenciNo) const;
    void karneYazdir(const std::string& ogrenciNo, std::ostream& os) const;

    [[nodiscard]] DersRaporu dersRaporuAl(const std::string& dersKodu) const;
    void ornekVeriEkle();

    // E1: Obek ile Onur Listesi
    [[nodiscard]] std::vector<std::pair<double, std::string>> onurListesi(std::size_t n) const;

    // E2: Ikili Arama Agaci ile Alfabetik Sinif Listesi
    [[nodiscard]] std::vector<Ogrenci> alfabetikSinifListesi() const;

    // E5: Generic algoritmalar ile ders bazli analizler
    [[nodiscard]] std::vector<OgrenciBasari> dersSiraliListe(const std::string& dersKodu) const;
    [[nodiscard]] std::vector<OgrenciBasari> derstenKalanlar(const std::string& dersKodu) const;
    [[nodiscard]] std::map<std::string, int> harfNotuHistogrami(const std::string& dersKodu) const;

    // E6: Dosya akislari ile kaydetme ve yukleme
    bool dosyayaKaydet(const std::string& dosyaYolu) const;
    bool dosyadanYukle(const std::string& dosyaYolu);

    [[nodiscard]] const Liste<Ogrenci>& ogrenciler() const noexcept { return ogrenciler_; }
    [[nodiscard]] const std::vector<std::shared_ptr<const DersTanimi>>& dersler() const noexcept {
        return dersler_;
    }

private:
    Liste<Ogrenci> ogrenciler_;
    HashTablosu<std::string, const Ogrenci*> ogrenciIndeksi_;
    std::vector<std::shared_ptr<const DersTanimi>> dersler_;
    std::vector<Karne> karneler_;

    [[nodiscard]] std::vector<OgrenciBasari> dersKayitlariniTopla(const std::string& dersKodu) const;
};

} // namespace okul
