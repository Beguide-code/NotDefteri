#pragma once

#include "Degerlendirme.h"
#include "DersTanimi.h"
#include <memory>
#include <string>
#include <utility>
#include <vector>

namespace okul {

    class DersKaydi {
    public:
        explicit DersKaydi(std::shared_ptr<const DersTanimi> ders)
            : ders_(std::move(ders)) {}

        DersKaydi& operator+=(std::unique_ptr<Degerlendirme> d);

        [[nodiscard]] double ortalama() const;
        [[nodiscard]] double toplamAgirlik() const;
        [[nodiscard]] bool agirlikTamMi() const;
        [[nodiscard]] const std::shared_ptr<const DersTanimi>& ders() const noexcept { return ders_; }
        [[nodiscard]] const std::vector<std::unique_ptr<Degerlendirme>>& bilesenler() const noexcept {
            return bilesenler_;
        }

    private:
        std::shared_ptr<const DersTanimi> ders_;
        std::vector<std::unique_ptr<Degerlendirme>> bilesenler_;
    };

    [[nodiscard]] std::string harfNotu(double ortalama);
    [[nodiscard]] double harfKatsayisi(const std::string& harf);

} // namespace okul
