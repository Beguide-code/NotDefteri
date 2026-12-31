#include "Ogrenci.h"
#include <algorithm>
#include <cctype>
#include <utility>

namespace okul {

    Ogrenci::Ogrenci(std::string no, std::string ad, std::string soyad)
        : no_(std::move(no)), ad_(std::move(ad)), soyad_(std::move(soyad)) {}

    bool Ogrenci::gecerliMi() const noexcept {
        if (no_.size() != 9) {
            return false;
        }
        const bool tumuRakam = std::all_of(no_.begin(), no_.end(), [](unsigned char c) {
            return std::isdigit(c) != 0;
        });
        if (!tumuRakam) {
            return false;
        }
        auto boslukDegil = [](unsigned char c) { return std::isspace(c) == 0; };
        const bool adGecerli = std::any_of(ad_.begin(), ad_.end(), boslukDegil);
        const bool soyadGecerli = std::any_of(soyad_.begin(), soyad_.end(), boslukDegil);
        return adGecerli && soyadGecerli;
    }

    std::ostream& operator<<(std::ostream& os, const Ogrenci& o) {
        os << o.ad_ << ' ' << o.soyad_ << " (" << o.no_ << ')';
        return os;
    }

} // namespace okul

