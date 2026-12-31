#pragma once

#include <functional>
#include <memory>
#include <utility>

namespace okul {

    template <typename T, typename Karsilastir = std::less<T>>
    class IkiliAramaAgaci {
    private:
        struct Dugum {
            T veri;
            std::unique_ptr<Dugum> sol;
            std::unique_ptr<Dugum> sag;

            explicit Dugum(T v) : veri(std::move(v)), sol(nullptr), sag(nullptr) {}
        };

    public:
        explicit IkiliAramaAgaci(Karsilastir karsilastir = Karsilastir{})
            : karsilastir_(std::move(karsilastir)) {}

        void ekle(T eleman) {
            ekleYardimci(kok_, std::move(eleman));
        }

        template <typename Ziyaretci>
        void icSiraGez(Ziyaretci&& ziyaretci) const {
            icSiraYardimci(kok_.get(), ziyaretci);
        }

        [[nodiscard]] bool bosMu() const noexcept { return kok_ == nullptr; }

    private:
        std::unique_ptr<Dugum> kok_ = nullptr;
        Karsilastir karsilastir_;

        void ekleYardimci(std::unique_ptr<Dugum>& dugum, T eleman) {
            if (!dugum) {
                dugum = std::unique_ptr<Dugum>(new Dugum(std::move(eleman)));
                return;
            }
            if (karsilastir_(eleman, dugum->veri)) {
                ekleYardimci(dugum->sol, std::move(eleman));
            } else {
                ekleYardimci(dugum->sag, std::move(eleman));
            }
        }

        template <typename Ziyaretci>
        void icSiraYardimci(const Dugum* dugum, Ziyaretci& ziyaretci) const {
            if (!dugum) {
                return;
            }
            icSiraYardimci(dugum->sol.get(), ziyaretci);
            ziyaretci(dugum->veri);
            icSiraYardimci(dugum->sag.get(), ziyaretci);
        }
    };

} // namespace okul
