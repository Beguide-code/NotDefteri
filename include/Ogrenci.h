#pragma once

#include <compare>
#include <ostream>
#include <string>

namespace okul {

    class Ogrenci {
    public:
        Ogrenci(std::string no, std::string ad, std::string soyad);

        [[nodiscard]] const std::string& no() const noexcept { return no_; }
        [[nodiscard]] const std::string& ad() const noexcept { return ad_; }
        [[nodiscard]] const std::string& soyad() const noexcept { return soyad_; }
        [[nodiscard]] bool gecerliMi() const noexcept;

        bool operator==(const Ogrenci& diger) const noexcept { return no_ == diger.no_; }
        auto operator<=>(const Ogrenci& diger) const noexcept { return no_ <=> diger.no_; }

        friend std::ostream& operator<<(std::ostream& os, const Ogrenci& o);

    private:
        std::string no_;
        std::string ad_;
        std::string soyad_;
    };

    // E2: Ogrenci'ye dokunmayan serbest operator<
    inline bool operator<(const Ogrenci& a, const Ogrenci& b) noexcept {
        if (a.soyad() != b.soyad()) return a.soyad() < b.soyad();
        if (a.ad() != b.ad()) return a.ad() < b.ad();
        return a.no() < b.no();
    }

} // namespace okul

