#pragma once

#include <cstddef>
#include <functional>
#include <list>
#include <utility>
#include <vector>

namespace okul {

    template <typename Anahtar, typename Deger>
    class HashTablosu {
    public:
        explicit HashTablosu(std::size_t kovaSayisi = 64)
            : kovalar_(kovaSayisi == 0 ? 64 : kovaSayisi) {}

        void ekle(const Anahtar& anahtar, Deger deger) {
            const std::size_t idx = indeksBul(anahtar);
            for (auto& cift : kovalar_[idx]) {
                if (cift.first == anahtar) {
                    cift.second = std::move(deger);
                    return;
                }
            }
            kovalar_[idx].emplace_back(anahtar, std::move(deger));
            ++elemanSayisi_;
        }

        [[nodiscard]] const Deger* bul(const Anahtar& anahtar) const {
            const std::size_t idx = indeksBul(anahtar);
            for (const auto& cift : kovalar_[idx]) {
                if (cift.first == anahtar) {
                    return &cift.second;
                }
            }
            return nullptr;
        }

        void temizle() {
            for (auto& kova : kovalar_) {
                kova.clear();
            }
            elemanSayisi_ = 0;
        }

        [[nodiscard]] std::size_t boyut() const noexcept { return elemanSayisi_; }

    private:
        std::vector<std::list<std::pair<Anahtar, Deger>>> kovalar_;
        std::size_t elemanSayisi_ = 0;

        [[nodiscard]] std::size_t indeksBul(const Anahtar& anahtar) const {
            return std::hash<Anahtar>{}(anahtar) % kovalar_.size();
        }
    };

} // namespace okul
