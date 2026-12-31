#pragma once

#include <string>
#include <utility>

namespace okul {

class Degerlendirme {
public:
    Degerlendirme(std::string ad, double agirlik)
        : ad_(std::move(ad)), agirlik_(agirlik) {}
    virtual ~Degerlendirme() = default;

    [[nodiscard]] virtual double puan() const = 0;
    [[nodiscard]] virtual std::string tur() const = 0;
    [[nodiscard]] virtual std::string detay() const { return ""; }
    [[nodiscard]] virtual std::string dosyaSatiri() const = 0;

    [[nodiscard]] const std::string& ad() const noexcept { return ad_; }
    [[nodiscard]] double agirlik() const noexcept { return agirlik_; }

private:
    std::string ad_;
    double agirlik_;
};

class Sinav : public Degerlendirme {
public:
    Sinav(std::string ad, double agirlik, double hamPuan)
        : Degerlendirme(std::move(ad), agirlik), hamPuan_(hamPuan) {}

    [[nodiscard]] double puan() const override;
    [[nodiscard]] std::string tur() const override { return "Sinav"; }
    [[nodiscard]] std::string dosyaSatiri() const override;

private:
    double hamPuan_;
};

class Odev : public Degerlendirme {
public:
    Odev(std::string ad, double agirlik, double hamPuan, int gecikmeGun)
        : Degerlendirme(std::move(ad), agirlik), hamPuan_(hamPuan), gecikmeGun_(gecikmeGun) {}

    [[nodiscard]] double puan() const override;
    [[nodiscard]] std::string tur() const override { return "Odev"; }
    [[nodiscard]] std::string detay() const override;
    [[nodiscard]] std::string dosyaSatiri() const override;

private:
    double hamPuan_;
    int gecikmeGun_;
};

class Proje : public Degerlendirme {
public:
    Proje(std::string ad, double agirlik, double raporPuan, double sunumPuan)
        : Degerlendirme(std::move(ad), agirlik), raporPuan_(raporPuan), sunumPuan_(sunumPuan) {}

    [[nodiscard]] double puan() const override;
    [[nodiscard]] std::string tur() const override { return "Proje"; }
    [[nodiscard]] std::string dosyaSatiri() const override;

private:
    double raporPuan_;
    double sunumPuan_;
};

} // namespace okul
