# NotDefteri — Öğrenci Not Yönetim Sistemi (BILB2001)

**Karadeniz Teknik Üniversitesi — Bilgisayar Bilimleri Bölümü**  
**Ders:** BILB2001 Yazılım Geliştirme I (2026–2027 Güz)  
**Dil ve Standart:** C++20 | **Derleme Sistemi:** CMake 3.20+

## 1. Proje Tanımı
`NotDefteri`, öğrencileri, paylaşılan ders tanımlarını ve çokbiçimli değerlendirme türlerini (**Sınav**, **Ödev**, **Proje**) bellekte yöneten konsol tabanlı bir not yönetim sistemidir. Her değerlendirme türü kendi puanlama kuralını uygular; sistem ders bazlı ağırlıklı ortalama, harf notu, GANO ve istatistiksel raporlar üretir.

## 2. Ekip Üyeleri
* **[Üye 1 Ad Soyad]** — Öğrenci No: `[Numara]`
* **[Üye 2 Ad Soyad]** — Öğrenci No: `[Numara]`

## 3. Dizin Yapısı
```text
NotDefteri/
├── CMakeLists.txt
├── README.md
├── .gitignore
├── include/          # .hpp başlık dosyaları ve şablon veri yapıları (okul ad uzayı)
├── src/              # .cpp kaynak dosyaları ve main.cpp
├── tests/            # ctest birim testleri (testler.cpp)
└── docs/             # Proje raporu ve UML sınıf diyagramı
```

## 4. Derleme, Çalıştırma ve Test Komutları

### Linux / macOS (Terminal)
```bash
cmake -S . -B build
cmake --build build
./build/uygulama
ctest --test-dir build --output-on-failure
```

### Windows (PowerShell / CLion / MSVC veya MinGW)
```powershell
cmake -S . -B build
cmake --build build
.\build\uygulama.exe
ctest --test-dir build --output-on-failure
```

### AddressSanitizer ve UndefinedBehaviorSanitizer ile Kontrol (Linux/macOS/WSL)
```bash
cmake -S . -B build-asan -DCMAKE_BUILD_TYPE=Debug -DCMAKE_CXX_FLAGS="-fsanitize=address,undefined -fno-omit-frame-pointer"
cmake --build build-asan
./build-asan/testler
```

## 5. Tamamlanan Zorunlu ve Ek Puan Maddeleri
* **Zorunlu Gereksinimler (Z1–Z8):** Doğrulayan `Ogrenci` sınıfı (`<=>`, `==`, `<<`), `std::shared_ptr<const DersTanimi>` paylaşımı, soyut `Degerlendirme` hiyerarşisi (`Sinav`, `Odev`, `Proje`), `std::unique_ptr` koleksiyonu, harf notu ve GANO hesabı, özel `Liste<T>` tek bağlı liste şablonu ve yineleyicisi.
* **E1 (+3) — Onur Listesi (`Obek<T>`):** Max-heap şablonu ile GANO'ya göre ilk *N* öğrenci listeleme.
* **E2 (+3) — Alfabetik Sınıf Listesi (`IkiliAramaAgaci<T>`):** Soyada göre ikili arama ağacı ve iç sıra (in-order) gezinme.
* **E3 (+3) — O(1) Öğrenci Arama (`HashTablosu<K, V>`):** Öğrenci numarasına göre O(1) ortalama karmaşıklıkta arama.
* **E4 (+3) — İstisna Hiyerarşisi (`NotDefteriHatasi`):** `GecersizNot`, `OgrenciBulunamadi`, `AgirlikHatasi` sınıfları ve menüde hata yakalama.
* **E5 (+3) — Generic Algoritmalar (`sirala`, `filtrele`):** Ortalamaya göre sıralı liste, kalanlar listesi ve harf notu histogramı.
* **E6 (+3) — Dosya Kaydetme ve Yükleme:** Tür etiketli (`SINAV`, `ODEV`, `PROJE`) metin dosyasına kaydetme ve geri yükleme.

## 6. Örnek Veri ve Demo Videosu
* Uygulama menüsünde **7) Ornek veri yukle** seçeneği ile hazır öğrenciler, dersler ve notlar yüklenebilir.
* **Demo Videosu Bağlantısı:** `[YouTube / Drive Bağlantısını Buraya Ekleyin]`
