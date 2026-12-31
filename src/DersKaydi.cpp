#include "DersKaydi.h"
#include <cmath>
#include <utility>

namespace okul {

    DersKaydi& DersKaydi::operator+=(std::unique_ptr<Degerlendirme> d) {
        if (d) {
            bilesenler_.push_back(std::move(d));
        }
        return *this;
    }

    double DersKaydi::ortalama() const {
        double toplam = 0.0;
        for (const auto& d : bilesenler_) {
            toplam += d->puan() * d->agirlik() / 100.0;
        }
        return std::round(toplam * 100.0) / 100.0;
    }

    double DersKaydi::toplamAgirlik() const {
        double toplam = 0.0;
        for (const auto& d : bilesenler_) {
            toplam += d->agirlik();
        }
        return toplam;
    }

    bool DersKaydi::agirlikTamMi() const {
        return std::abs(toplamAgirlik() - 100.0) < 1e-6;
    }

    std::string harfNotu(double ortalama) {
        const double yuvarli = std::round(ortalama * 100.0) / 100.0;
        struct Esik {
            double alt;
            const char* harf;
        };
        static constexpr Esik tablo[] = {
            {90.0, "AA"}, {85.0, "BA"}, {80.0, "BB"}, {75.0, "CB"},
            {70.0, "CC"}, {65.0, "DC"}, {60.0, "DD"}, {50.0, "FD"}
        };
        for (const auto& e : tablo) {
            if (yuvarli >= e.alt) {
                return e.harf;
            }
        }
        return "FF";
    }

    double harfKatsayisi(const std::string& harf) {
        if (harf == "AA") return 4.00;
        if (harf == "BA") return 3.50;
        if (harf == "BB") return 3.00;
        if (harf == "CB") return 2.50;
        if (harf == "CC") return 2.00;
        if (harf == "DC") return 1.50;
        if (harf == "DD") return 1.00;
        if (harf == "FD") return 0.50;
        return 0.00;
    }

} // namespace okul
