#pragma once

#include <cstddef>
#include <memory>
#include <utility>

namespace okul {

template <typename T>
class Liste {
private:
    struct Dugum {
        T deger;
        std::unique_ptr<Dugum> sonraki;

        explicit Dugum(T d) : deger(std::move(d)), sonraki(nullptr) {}
    };

public:
    class Yineleyici {
    public:
        explicit Yineleyici(Dugum* dugum) : dugum_(dugum) {}
        T& operator*() const { return dugum_->deger; }
        T* operator->() const { return &(dugum_->deger); }
        Yineleyici& operator++() {
            dugum_ = dugum_->sonraki.get();
            return *this;
        }
        bool operator!=(const Yineleyici& diger) const { return dugum_ != diger.dugum_; }
        bool operator==(const Yineleyici& diger) const { return dugum_ == diger.dugum_; }

    private:
        Dugum* dugum_;
    };

    class SabitYineleyici {
    public:
        explicit SabitYineleyici(const Dugum* dugum) : dugum_(dugum) {}
        const T& operator*() const { return dugum_->deger; }
        const T* operator->() const { return &(dugum_->deger); }
        SabitYineleyici& operator++() {
            dugum_ = dugum_->sonraki.get();
            return *this;
        }
        bool operator!=(const SabitYineleyici& diger) const { return dugum_ != diger.dugum_; }
        bool operator==(const SabitYineleyici& diger) const { return dugum_ == diger.dugum_; }

    private:
        const Dugum* dugum_;
    };

    Liste() = default;
    Liste(const Liste&) = delete;
    Liste& operator=(const Liste&) = delete;
    Liste(Liste&&) noexcept = default;
    Liste& operator=(Liste&&) noexcept = default;
    ~Liste() = default;

    void ekleSona(T deger) {
        auto yeniDugum = std::unique_ptr<Dugum>(new Dugum(std::move(deger)));
        Dugum* ham = yeniDugum.get();
        if (!bas_) {
            bas_ = std::move(yeniDugum);
        } else {
            son_->sonraki = std::move(yeniDugum);
        }
        son_ = ham;
        ++boyut_;
    }

    [[nodiscard]] std::size_t boyut() const noexcept { return boyut_; }
    [[nodiscard]] bool bosMu() const noexcept { return boyut_ == 0; }

    Yineleyici begin() noexcept { return Yineleyici(bas_.get()); }
    Yineleyici end() noexcept { return Yineleyici(nullptr); }
    SabitYineleyici begin() const noexcept { return SabitYineleyici(bas_.get()); }
    SabitYineleyici end() const noexcept { return SabitYineleyici(nullptr); }

private:
    std::unique_ptr<Dugum> bas_ = nullptr;
    Dugum* son_ = nullptr;
    std::size_t boyut_ = 0;
};

} // namespace okul
