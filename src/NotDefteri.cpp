#include "NotDefteri.h"
#include <algorithm>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <utility>

namespace okul {

namespace {
std::vector<std::string> satirBol(const std::string& satir, char ayrac) {
    std::vector<std::string> parcalar;
    std::stringstream ss(satir);
    std::string parca;
    while (std::getline(ss, parca, ayrac)) {
        parcalar.push_back(parca);
    }
    return parcalar;
}
} // namespace

bool NotDefteri::ogrenciEkle(Ogrenci ogrenci) {
    if (!ogrenci.gecerliMi()) {
        return false;
    }
    if (ogrenciBul(ogrenci.no()) != nullptr) {
        return false;
    }
    const std::string no = ogrenci.no();
    ogrenciler_.ekleSona(std::move(ogrenci));

    const Ogrenci* eklenenAdres = nullptr;
    for (const auto& o : ogrenciler_) {
        if (o.no() == no) {
            eklenenAdres = &o;
        }
    }
    if (eklenenAdres != nullptr) {
        ogrenciIndeksi_.ekle(no, eklenenAdres);
    }
    karneler_.emplace_back(no);
    return true;
}

const Ogrenci* NotDefteri::ogrenciBul(const std::string& no) const {
    if (const auto* ptr = ogrenciIndeksi_.bul(no)) {
        return *ptr;
    }
    return nullptr;
}

std::shared_ptr<const DersTanimi> NotDefteri::dersEkle(const std::string& kod, const std::string& ad, int kredi) {
    if (kod.empty() || ad.empty() || kredi <= 0) {
        return nullptr;
    }
    if (auto mevcut = dersBul(kod)) {
        return mevcut;
    }
    auto yeniDers = std::make_shared<const DersTanimi>(DersTanimi{kod, ad, kredi});
    dersler_.push_back(yeniDers);
    return yeniDers;
}

std::shared_ptr<const DersTanimi> NotDefteri::dersBul(const std::string& kod) const {
    for (const auto& d : dersler_) {
        if (d->kod == kod) {
            return d;
        }
    }
    return nullptr;
}

DersKaydi* NotDefteri::derseKaydet(const std::string& ogrenciNo, const std::shared_ptr<const DersTanimi>& ders) {
    if (!ders) {
        return nullptr;
    }
    if (ogrenciBul(ogrenciNo) == nullptr) {
        throw OgrenciBulunamadi(ogrenciNo);
    }
    for (auto& karne : karneler_) {
        if (karne.ogrenciNo() == ogrenciNo) {
            return &karne.dersEkle(ders);
        }
    }
    return nullptr;
}

bool NotDefteri::notEkle(const std::string& ogrenciNo, const std::string& dersKodu, std::unique_ptr<Degerlendirme> deg) {
    if (!deg) {
        return false;
    }
    if (deg->agirlik() <= 0.0 || deg->agirlik() > 100.0) {
        throw AgirlikHatasi("Agirlik 0 ile 100 arasinda olmalidir.");
    }
    if (deg->puan() < 0.0 || deg->puan() > 100.0) {
        throw GecersizNot("Puan 0 ile 100 arasinda olmalidir.");
    }
    if (ogrenciBul(ogrenciNo) == nullptr) {
        throw OgrenciBulunamadi(ogrenciNo);
    }

    for (auto& karne : karneler_) {
        if (karne.ogrenciNo() == ogrenciNo) {
            if (auto* kayit = karne.dersBul(dersKodu)) {
                if (kayit->toplamAgirlik() + deg->agirlik() > 100.0001) {
                    throw AgirlikHatasi("Toplam ders agirligi %100'u asamaz.");
                }
                *kayit += std::move(deg);
                return true;
            }
        }
    }
    return false;
}

const Karne* NotDefteri::karneGetir(const std::string& ogrenciNo) const {
    for (const auto& k : karneler_) {
        if (k.ogrenciNo() == ogrenciNo) {
            return &k;
        }
    }
    return nullptr;
}

void NotDefteri::karneYazdir(const std::string& ogrenciNo, std::ostream& os) const {
    const Ogrenci* ogr = ogrenciBul(ogrenciNo);
    const Karne* karne = karneGetir(ogrenciNo);
    if (!ogr || !karne) {
        throw OgrenciBulunamadi(ogrenciNo);
    }

    os << "--- Karne: " << *ogr << " ---\n";
    os << std::fixed << std::setprecision(1);

    for (const auto& kayit : karne->kayitlar()) {
        os << kayit.ders()->kod << ' ' << kayit.ders()->ad
           << " (" << kayit.ders()->kredi << " kredi)\n";
        for (const auto& b : kayit.bilesenler()) {
            os << "  " << std::left << std::setw(8) << b->tur()
               << std::setw(18) << b->ad()
               << '%' << static_cast<int>(b->agirlik()) << "   "
               << std::right << std::setw(5) << b->puan();
            const std::string ek = b->detay();
            if (!ek.empty()) {
                os << ' ' << ek;
            }
            os << '\n';
        }
        const double ort = kayit.ortalama();
        os << "  Ortalama: " << ort << "   Harf: " << harfNotu(ort) << '\n';
        if (!kayit.agirlikTamMi()) {
            os << "  [Uyari: Degerlendirme agirliklari toplami %"
               << static_cast<int>(kayit.toplamAgirlik()) << " (100 degil)]\n";
        }
    }

    os << std::setprecision(2) << "GANO: " << karne->gano() << '\n';
}

DersRaporu NotDefteri::dersRaporuAl(const std::string& dersKodu) const {
    DersRaporu rapor;
    auto ders = dersBul(dersKodu);
    if (!ders) {
        return rapor;
    }
    rapor.bulundu = true;
    rapor.dersAdi = ders->ad;

    double toplam = 0.0;
    bool ilk = true;

    for (const auto& karne : karneler_) {
        if (const auto* kayit = karne.dersBul(dersKodu)) {
            const double ort = kayit->ortalama();
            toplam += ort;
            ++rapor.ogrenciSayisi;
            if (ilk) {
                rapor.enYuksek = ort;
                rapor.enDusuk = ort;
                ilk = false;
            } else {
                rapor.enYuksek = std::max(rapor.enYuksek, ort);
                rapor.enDusuk = std::min(rapor.enDusuk, ort);
            }
        }
    }

    if (rapor.ogrenciSayisi > 0) {
        rapor.ortalama = std::round((toplam / static_cast<double>(rapor.ogrenciSayisi)) * 100.0) / 100.0;
    }
    return rapor;
}

void NotDefteri::ornekVeriEkle() {
    auto yg = dersEkle("BILB2001", "Yazilim Gelistirme I", 5);
    auto vt = dersEkle("BILB2003", "Veritabani Sistemleri", 4);

    ogrenciEkle(Ogrenci("202612345", "Ayse", "Yilmaz"));
    ogrenciEkle(Ogrenci("202612346", "Mehmet", "Kaya"));
    ogrenciEkle(Ogrenci("202612347", "Zeynep", "Arslan"));

    if (auto* k1 = derseKaydet("202612345", yg)) {
        *k1 += std::make_unique<Sinav>("Ara Sinav", 40.0, 78.0);
        *k1 += std::make_unique<Odev>("Lab Odevleri", 20.0, 90.0, 1);
        *k1 += std::make_unique<Proje>("Donem Projesi", 40.0, 85.0, 90.0);
    }

    if (auto* k2 = derseKaydet("202612346", yg)) {
        *k2 += std::make_unique<Sinav>("Ara Sinav", 40.0, 92.0);
        *k2 += std::make_unique<Odev>("Lab Odevleri", 20.0, 95.0, 0);
        *k2 += std::make_unique<Proje>("Donem Projesi", 40.0, 90.0, 95.0);
    }

    if (auto* k3 = derseKaydet("202612347", yg)) {
        *k3 += std::make_unique<Sinav>("Ara Sinav", 40.0, 40.0);
        *k3 += std::make_unique<Odev>("Lab Odevleri", 20.0, 50.0, 2);
        *k3 += std::make_unique<Proje>("Donem Projesi", 40.0, 45.0, 45.0);
    }

    if (auto* k4 = derseKaydet("202612346", vt)) {
        *k4 += std::make_unique<Sinav>("Vize", 50.0, 80.0);
        *k4 += std::make_unique<Sinav>("Final", 50.0, 70.0);
    }
}

std::vector<std::pair<double, std::string>> NotDefteri::onurListesi(std::size_t n) const {
    Obek<std::pair<double, std::string>> obek;
    for (const auto& o : ogrenciler_) {
        if (const auto* karne = karneGetir(o.no())) {
            obek.ekle({karne->gano(), o.ad() + " " + o.soyad() + " (" + o.no() + ")"});
        }
    }

    std::vector<std::pair<double, std::string>> sonuc;
    while (!obek.bosMu() && sonuc.size() < n) {
        sonuc.push_back(obek.enUstCikar());
    }
    return sonuc;
}

std::vector<Ogrenci> NotDefteri::alfabetikSinifListesi() const {
    IkiliAramaAgaci<Ogrenci> agac;
    for (const auto& o : ogrenciler_) {
        agac.ekle(o);
    }

    std::vector<Ogrenci> sirali;
    agac.icSiraGez([&sirali](const Ogrenci& o) {
        sirali.push_back(o);
    });
    return sirali;
}

std::vector<OgrenciBasari> NotDefteri::dersKayitlariniTopla(const std::string& dersKodu) const {
    std::vector<OgrenciBasari> liste;
    for (const auto& karne : karneler_) {
        if (const auto* kayit = karne.dersBul(dersKodu)) {
            const Ogrenci* ogr = ogrenciBul(karne.ogrenciNo());
            const std::string isim = ogr ? (ogr->ad() + " " + ogr->soyad()) : karne.ogrenciNo();
            const double ort = kayit->ortalama();
            liste.push_back({karne.ogrenciNo(), isim, ort, harfNotu(ort)});
        }
    }
    return liste;
}

std::vector<OgrenciBasari> NotDefteri::dersSiraliListe(const std::string& dersKodu) const {
    auto ham = dersKayitlariniTopla(dersKodu);
    return sirala(std::move(ham), [](const OgrenciBasari& a, const OgrenciBasari& b) {
        return a.ortalama > b.ortalama;
    });
}

std::vector<OgrenciBasari> NotDefteri::derstenKalanlar(const std::string& dersKodu) const {
    const auto ham = dersKayitlariniTopla(dersKodu);
    return filtrele(ham, [](const OgrenciBasari& b) {
        return b.harf == "FF" || b.harf == "FD";
    });
}

std::map<std::string, int> NotDefteri::harfNotuHistogrami(const std::string& dersKodu) const {
    std::map<std::string, int> hist;
    for (const auto& b : dersKayitlariniTopla(dersKodu)) {
        ++hist[b.harf];
    }
    return hist;
}

bool NotDefteri::dosyayaKaydet(const std::string& dosyaYolu) const {
    std::ofstream dosya(dosyaYolu);
    if (!dosya.is_open()) {
        return false;
    }

    for (const auto& o : ogrenciler_) {
        dosya << "OGRENCI;" << o.no() << ';' << o.ad() << ';' << o.soyad() << '\n';
    }
    for (const auto& d : dersler_) {
        dosya << "DERS;" << d->kod << ';' << d->ad << ';' << d->kredi << '\n';
    }
    for (const auto& karne : karneler_) {
        for (const auto& kayit : karne.kayitlar()) {
            dosya << "KAYIT;" << karne.ogrenciNo() << ';' << kayit.ders()->kod << '\n';
            for (const auto& deg : kayit.bilesenler()) {
                dosya << "NOT;" << karne.ogrenciNo() << ';' << kayit.ders()->kod << ';'

<< deg->dosyaSatiri() << '\n';
}
}
}
return true;
}
    bool NotDefteri::dosyadanYukle(const std::string& dosyaYolu) {
    std::ifstream dosya(dosyaYolu);
    if (!dosya.is_open()) {
        return false;
    }

    ogrenciler_ = Liste<Ogrenci>{};
    ogrenciIndeksi_.temizle();
    dersler_.clear();
    karneler_.clear();

    std::string satir;
    while (std::getline(dosya, satir)) {
        if (satir.empty()) {
            continue;
        }
        const auto p = satirBol(satir, ';');
        if (p.empty()) {
            continue;
        }

        if (p[0] == "OGRENCI" && p.size() >= 4) {
            ogrenciEkle(Ogrenci(p[1], p[2], p[3]));
        } else if (p[0] == "DERS" && p.size() >= 4) {
            dersEkle(p[1], p[2], std::stoi(p[3]));
        } else if (p[0] == "KAYIT" && p.size() >= 3) {
            if (auto d = dersBul(p[2])) {
                derseKaydet(p[1], d);
            }
        } else if (p[0] == "NOT" && p.size() >= 7) {
            const std::string& ogrNo = p[1];
            const std::string& dersKodu = p[2];
            const std::string& tur = p[3];
            const std::string& ad = p[4];
            const double agirlik = std::stod(p[5]);

            if (tur == "SINAV" && p.size() >= 7) {
                notEkle(ogrNo, dersKodu, std::make_unique<Sinav>(ad, agirlik, std::stod(p[6])));
            } else if (tur == "ODEV" && p.size() >= 8) {
                notEkle(ogrNo, dersKodu, std::make_unique<Odev>(ad, agirlik, std::stod(p[6]), std::stoi(p[7])));
            } else if (tur == "PROJE" && p.size() >= 8) {
                notEkle(ogrNo, dersKodu, std::make_unique<Proje>(ad, agirlik, std::stod(p[6]), std::stod(p[7])));
            }
        }
    }
    return true;
}
} // namespace okul