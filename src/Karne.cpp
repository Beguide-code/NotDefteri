#include "Karne.h"
#include <cmath>
#include <utility>

namespace okul {

    DersKaydi& Karne::dersEkle(std::shared_ptr<const DersTanimi> ders) {
        if (auto* mevcut = dersBul(ders->kod)) {
            return *mevcut;
        }
        kayitlar_.emplace_back(std::move(ders));
        return kayitlar_.back();
    }

    DersKaydi* Karne::dersBul(const std::string& dersKodu) {
        for (auto& k : kayitlar_) {
            if (k.ders()->kod == dersKodu) {
                return &k;
            }
        }
        return nullptr;
    }

    const DersKaydi* Karne::dersBul(const std::string& dersKodu) const {
        for (const auto& k : kayitlar_) {
            if (k.ders()->kod == dersKodu) {
                return &k;
            }
        }
        return nullptr;
    }

    double Karne::gano() const {
        double agirlikliToplam = 0.0;
        int toplamKredi = 0;
        for (const auto& k : kayitlar_) {
            const int kredi = k.ders()->kredi;
            const std::string harf = harfNotu(k.ortalama());
            agirlikliToplam += harfKatsayisi(harf) * static_cast<double>(kredi);
            toplamKredi += kredi;
        }
        if (toplamKredi == 0) {
            return 0.0;
        }
        return std::round((agirlikliToplam / static_cast<double>(toplamKredi)) * 100.0) / 100.0;
    }

} // namespace okul
