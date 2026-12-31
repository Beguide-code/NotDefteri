#pragma once

#include <utility>
#include <vector>

namespace okul {

    template <typename T, typename Karsilastir>
    std::vector<T> sirala(std::vector<T> veri, Karsilastir karsilastir) {
        for (std::size_t i = 0; i < veri.size(); ++i) {
            std::size_t secilen = i;
            for (std::size_t j = i + 1; j < veri.size(); ++j) {
                if (karsilastir(veri[j], veri[secilen])) {
                    secilen = j;
                }
            }
            if (secilen != i) {
                std::swap(veri[i], veri[secilen]);
            }
        }
        return veri;
    }

    template <typename T, typename Kosul>
    std::vector<T> filtrele(const std::vector<T>& veri, Kosul kosul) {
        std::vector<T> sonuc;
        for (const auto& eleman : veri) {
            if (kosul(eleman)) {
                sonuc.push_back(eleman);
            }
        }
        return sonuc;
    }

} // namespace okul
