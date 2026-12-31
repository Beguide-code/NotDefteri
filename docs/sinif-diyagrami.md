```mermaid
classDiagram
    namespace okul {
        class Ogrenci {
            -string no_
            -string ad_
            -string soyad_
            +Ogrenci(no, ad, soyad)
            +gecerliMi() bool
            +operator==(Ogrenci) bool
            +operator<=>(Ogrenci)
        }

        class DersTanimi {
            +string kod
            +string ad
            +int kredi
        }

        class Degerlendirme {
            <<abstract>>
            -string ad_
            -double agirlik_
            +puan()* double
            +tur()* string
            +dosyaSatiri()* string
        }

        class Sinav {
            -double hamPuan_
            +puan() double
            +tur() string
            +dosyaSatiri() string
        }

        class Odev {
            -double hamPuan_
            -int gecikmeGun_
            +puan() double
            +tur() string
            +dosyaSatiri() string
        }

        class Proje {
            -double raporPuan_
            -double sunumPuan_
            +puan() double
            +tur() string
            +dosyaSatiri() string
        }

        class DersKaydi {
            -shared_ptr~const DersTanimi~ ders_
            -vector~unique_ptr~Degerlendirme~~ bilesenler_
            +operator+=(unique_ptr~Degerlendirme~) DersKaydi&
            +ortalama() double
        }

        class Karne {
            -string ogrenciNo_
            -vector~DersKaydi~ kayitlar_
            +dersEkle(shared_ptr~const DersTanimi~) DersKaydi&
            +gano() double
        }

        class Liste~T~ {
            -unique_ptr~Dugum~ bas_
            -Dugum* son_
            -size_t boyut_
            +ekleSona(T) void
            +begin() Yineleyici
            +end() Yineleyici
        }

        class Obek~T~ {
            -vector~T~ veri_
            +ekle(T) void
            +enUstCikar() T
        }

        class IkiliAramaAgaci~T~ {
            -unique_ptr~Dugum~ kok_
            +ekle(T) void
            +icSiraGez(Ziyaretci) void
        }

        class HashTablosu~K, V~ {
            -vector~list~pair~K, V~~~ kovalar_
            +ekle(K, V) void
            +bul(K) const V*
        }

        class NotDefteriHatasi {
            <<exception>>
        }

        class NotDefteri {
            -Liste~Ogrenci~ ogrenciler_
            -HashTablosu~string, const Ogrenci*~ ogrenciIndeksi_
            -vector~shared_ptr~const DersTanimi~~ dersler_
            -vector~Karne~ karneler_
            +ogrenciEkle(Ogrenci) bool
            +dersEkle(kod, ad, kredi) shared_ptr~const DersTanimi~
            +derseKaydet(no, ders) DersKaydi*
            +notEkle(no, kod, deg) bool
            +onurListesi(n) vector
            +alfabetikSinifListesi() vector~Ogrenci~
            +dosyayaKaydet(yol) bool
            +dosyadanYukle(yol) bool
        }
    }

    Degerlendirme <|-- Sinav
    Degerlendirme <|-- Odev
    Degerlendirme <|-- Proje
    DersKaydi *-- Degerlendirme : unique_ptr
    DersKaydi o-- DersTanimi : shared_ptr
    Karne *-- DersKaydi
    NotDefteri *-- Liste : ogrenciler_
    NotDefteri *-- Karne
    NotDefteri o-- DersTanimi : shared_ptr
    NotDefteri --> HashTablosu : O(1) arama
    NotDefteri ..> Obek : E1 Onur listesi
    NotDefteri ..> IkiliAramaAgaci : E2 BST
    NotDefteri ..> NotDefteriHatasi : E4 Istisnalar
```
