#include "Degerlendirme.h"
#include <algorithm>
#include <sstream>

namespace okul {

    namespace {
        double sinirla(double deger) {
            return std::clamp(deger, 0.0, 100.0);
        }
    } // namespace

    double Sinav::puan() const {
        return sinirla(hamPuan_);
    }

    std::string Sinav::dosyaSatiri() const {
        std::ostringstream oss;
        oss << "SINAV;" << ad() << ';' << agirlik() << ';' << hamPuan_;
        return oss.str();
    }

    double Odev::puan() const {
        const int gun = gecikmeGun_ > 0 ? gecikmeGun_ : 0;
        return sinirla(hamPuan_ - 10.0 * static_cast<double>(gun));
    }

    std::string Odev::detay() const {
        if (gecikmeGun_ > 0) {
            return "(ham " + std::to_string(static_cast<int>(hamPuan_)) + ", " +
                   std::to_string(gecikmeGun_) + " gun gecikme)";
        }
        return "";
    }

    std::string Odev::dosyaSatiri() const {
        std::ostringstream oss;
        oss << "ODEV;" << ad() << ';' << agirlik() << ';' << hamPuan_ << ';' << gecikmeGun_;
        return oss.str();
    }

    double Proje::puan() const {
        return sinirla(raporPuan_ * 0.40 + sunumPuan_ * 0.60);
    }

    std::string Proje::dosyaSatiri() const {
        std::ostringstream oss;
        oss << "PROJE;" << ad() << ';' << agirlik() << ';' << raporPuan_ << ';' << sunumPuan_;
        return oss.str();
    }

} // namespace okul

