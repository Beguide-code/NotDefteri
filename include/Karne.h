#pragma once

#include "DersKaydi.h"
#include <string>
#include <vector>

namespace okul {

    class Karne {
    public:
        explicit Karne(std::string ogrenciNo) : ogrenciNo_(std::move(ogrenciNo)) {}

        DersKaydi& dersEkle(std::shared_ptr<const DersTanimi> ders);
        [[nodiscard]] DersKaydi* dersBul(const std::string& dersKodu);
        [[nodiscard]] const DersKaydi* dersBul(const std::string& dersKodu) const;

        [[nodiscard]] double gano() const;
        [[nodiscard]] const std::string& ogrenciNo() const noexcept { return ogrenciNo_; }
        [[nodiscard]] const std::vector<DersKaydi>& kayitlar() const noexcept { return kayitlar_; }

    private:
        std::string ogrenciNo_;
        std::vector<DersKaydi> kayitlar_;
    };

} // namespace okul
