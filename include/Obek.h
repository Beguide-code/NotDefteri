#pragma once

#include <cstddef>
#include <stdexcept>
#include <utility>
#include <vector>

namespace okul {

    template <typename T>
    class Obek {
    public:
        void ekle(T eleman) {
            veri_.push_back(std::move(eleman));
            yukariTasi(veri_.size() - 1);
        }

        T enUstCikar() {
            if (veri_.empty()) {
                throw std::out_of_range("Öbek boş.");
            }
            T enUst = std::move(veri_.front());
            if (veri_.size() > 1) {
                veri_.front() = std::move(veri_.back());
                veri_.pop_back();
                asagiTasi(0);
            } else {
                veri_.pop_back();
            }
            return enUst;
        }

        [[nodiscard]] const T& enUst() const {
            if (veri_.empty()) {
                throw std::out_of_range("Öbek boş.");
            }
            return veri_.front();
        }

        [[nodiscard]] bool bosMu() const noexcept { return veri_.empty(); }
        [[nodiscard]] std::size_t boyut() const noexcept { return veri_.size(); }

    private:
        std::vector<T> veri_;

        void yukariTasi(std::size_t idx) {
            while (idx > 0) {
                const std::size_t ebeveyn = (idx - 1) / 2;
                if (veri_[ebeveyn] < veri_[idx]) {
                    std::swap(veri_[ebeveyn], veri_[idx]);
                    idx = ebeveyn;
                } else {
                    break;
                }
            }
        }

        void asagiTasi(std::size_t idx) {
            const std::size_t n = veri_.size();
            while (true) {
                std::size_t enBuyuk = idx;
                const std::size_t sol = 2 * idx + 1;
                const std::size_t sag = 2 * idx + 2;

                if (sol < n && veri_[enBuyuk] < veri_[sol]) {
                    enBuyuk = sol;
                }
                if (sag < n && veri_[enBuyuk] < veri_[sag]) {
                    enBuyuk = sag;
                }
                if (enBuyuk != idx) {
                    std::swap(veri_[idx], veri_[enBuyuk]);
                    idx = enBuyuk;
                } else {
                    break;
                }
            }
        }
    };

} // namespace okul
