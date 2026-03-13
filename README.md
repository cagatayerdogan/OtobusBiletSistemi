# 🚌 Bus Ticket System

[![C++17](https://img.shields.io/badge/C%2B%2B-17-blue.svg)](https://isocpp.org/)
[![Qt6](https://img.shields.io/badge/Qt-6.x-41CD52.svg)](https://www.qt.io/)
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](LICENSE)
[![CI](https://github.com/cagatayerdogan/OtobusBiletSistemi/actions/workflows/ci.yml/badge.svg)](https://github.com/cagatayerdogan/OtobusBiletSistemi/actions)

A **professional desktop application** for managing bus routes, booking tickets, and tracking passengers — built with **Qt6 + C++17** following clean architecture principles.

---

## ✨ Features

| Category | Features |
|----------|----------|
| 📊 **Dashboard** | Live statistics, revenue tracking, passenger counts |
| 🚍 **Route Management** | CRUD operations, search & filter, status management |
| 🎫 **Ticket Booking** | Multi-step wizard (Route → Seat → Passenger → Confirm) |
| 💺 **Seat Selection** | Interactive 2+2 bus seat map with real-time availability |
| 👥 **Passengers** | Profile management, TC Kimlik validation, search |
| ⚙️ **Admin Panel** | Bus fleet management, view/cancel all bookings |
| 📄 **PDF Export** | Generate branded ticket PDFs via QPrinter |
| 🌙 **Theme Toggle** | Dark & Light themes with persistent preference |
| 🗄️ **SQLite Database** | Persistent storage with proper schema & indexes |
| 🧪 **Unit Tests** | 22+ tests via Qt Test framework |

---

## 🏗️ Architecture

```mermaid
graph TB
    subgraph UI["UI Layer"]
        MW[MainWindow] --> DP[DashboardPage]
        MW --> RP[RoutesPage]
        MW --> BW[BookingWizard]
        MW --> PP[PassengersPage]
        MW --> AP[AdminPage]
        BW --> SM[SeatMapWidget]
        MW --> TM[ThemeManager]
    end

    subgraph Services["Service Layer"]
        RS[RouteService]
        BS[BookingService]
        PS[PassengerService]
    end

    subgraph Data["Data Layer"]
        RR[RouteRepository]
        BR[BusRepository]
        PR[PassengerRepository]
        BkR[BookingRepository]
        DM[DatabaseManager]
    end

    UI --> Services
    Services --> Data
    Data --> DB[(SQLite)]
```

### Project Structure

```
src/
├── core/           # Domain models (Bus, Route, Passenger, Ticket) & enums
├── database/       # Repository pattern: DatabaseManager + 4 repositories
├── services/       # Business logic: RouteService, BookingService, PassengerService
├── ui/             # Qt widgets: MainWindow, 5 pages, SeatMapWidget, ThemeManager
├── utils/          # Validators (TC Kimlik, email) + PdfExporter
└── main.cpp
```

---

## 🎨 Design

- **Dark Theme**: Deep navy (`#0D1B2A`) + Electric blue (`#1E88E5`)
- **Light Theme**: Clean white with matching accents
- **Sidebar Navigation**: Icon-based navigation with Material Design-inspired styling
- **Custom Widgets**: QPainter-rendered 2+2 bus seat layout with color-coded states

---

## 🛠️ Tech Stack

| Component | Technology |
|-----------|-----------|
| Language | C++17 |
| Framework | Qt 6.x |
| Database | SQLite (via QSqlDatabase) |
| Build | CMake 3.16+ |
| Testing | Qt Test |
| CI/CD | GitHub Actions |

---

## 📦 Building

### Prerequisites
- Qt 6.x (Core, Widgets, Sql, PrintSupport)
- CMake 3.16+
- C++17 compiler (GCC 9+, MSVC 2019+, Clang 10+)

### Build Steps

```bash
# Clone
git clone https://github.com/cagatayerdogan/OtobusBiletSistemi.git
cd OtobusBiletSistemi

# Configure (set your Qt path)
cmake -S . -B build -DCMAKE_PREFIX_PATH="/path/to/Qt/6.x.x/gcc_64"

# Build
cmake --build build --parallel

# Run
./build/BusTicketSystem
```

### Windows (with Qt Creator)
1. Open `CMakeLists.txt` in Qt Creator
2. Select your Qt 6 kit
3. Build & Run

### Run Tests

```bash
ctest --test-dir build --output-on-failure
```

---

## 📋 Database Schema

The application uses SQLite with 4 tables:

- **buses** – Fleet management (plate, brand, model, capacity, status)
- **routes** – Trip scheduling (cities, times, price, status, bus FK)
- **passengers** – Traveler profiles (name, TC Kimlik, email, phone)
- **tickets** – Bookings (PNR, route FK, passenger FK, seat, price, status)

Schema auto-creates on first run. See [`sql/schema.sql`](sql/schema.sql) for details.

---

## 🧪 Testing

22+ unit tests across 3 test suites:

| Suite | Tests |
|-------|-------|
| `tst_Validators` | TC Kimlik algorithm, email validation, price checks |
| `tst_RouteRepository` | CRUD operations, search by city |
| `tst_BookingService` | Booking flow, seat conflicts, PNR generation, cancellation |

---

## 📜 License

This project is licensed under the MIT License — see [LICENSE](LICENSE).

---

## 👤 Author

**Cagatay Erdogan** — [@cagatayerdogan](https://github.com/cagatayerdogan)

---
---

# 🚌 Otobüs Bilet Sistemi

[![C++17](https://img.shields.io/badge/C%2B%2B-17-blue.svg)](https://isocpp.org/)
[![Qt6](https://img.shields.io/badge/Qt-6.x-41CD52.svg)](https://www.qt.io/)
[![Lisans: MIT](https://img.shields.io/badge/Lisans-MIT-yellow.svg)](LICENSE)
[![CI](https://github.com/cagatayerdogan/OtobusBiletSistemi/actions/workflows/ci.yml/badge.svg)](https://github.com/cagatayerdogan/OtobusBiletSistemi/actions)

Otobüs seferlerini yönetmek, bilet rezervasyonu yapmak ve yolcuları takip etmek için geliştirilmiş **profesyonel bir masaüstü uygulaması** — temiz mimari prensiplerine uygun olarak **Qt6 + C++17** ile geliştirilmiştir.

---

## ✨ Özellikler

| Kategori | Özellikler |
|----------|------------|
| 📊 **Kontrol Paneli** | Canlı istatistikler, gelir takibi, yolcu sayıları |
| 🚍 **Sefer Yönetimi** | CRUD işlemleri, arama & filtreleme, durum yönetimi |
| 🎫 **Bilet Rezervasyonu** | Çok adımlı sihirbaz (Sefer → Koltuk → Yolcu → Onay) |
| 💺 **Koltuk Seçimi** | Gerçek zamanlı uygunluklu interaktif 2+2 otobüs koltuk haritası |
| 👥 **Yolcular** | Profil yönetimi, TC Kimlik doğrulama, arama |
| ⚙️ **Yönetici Paneli** | Otobüs filosu yönetimi, tüm rezervasyonları görüntüleme/iptal etme |
| 📄 **PDF Dışa Aktarma** | QPrinter ile markalı bilet PDF'leri oluşturma |
| 🌙 **Tema Geçişi** | Kalıcı tercihli Koyu & Açık temalar |
| 🗄️ **SQLite Veritabanı** | Uygun şema & indekslerle kalıcı depolama |
| 🧪 **Birim Testleri** | Qt Test çerçevesi ile 22+ test |

---

## 🏗️ Mimari

```mermaid
graph TB
    subgraph UI["Arayüz Katmanı"]
        MW[AnaEkran] --> DP[KontrolPaneli]
        MW --> RP[SeferlerSayfası]
        MW --> BW[RezervasyonSihirbazı]
        MW --> PP[YolcularSayfası]
        MW --> AP[YöneticiSayfası]
        BW --> SM[KoltukHaritası]
        MW --> TM[TemaYöneticisi]
    end

    subgraph Services["Servis Katmanı"]
        RS[SeferServisi]
        BS[RezervasyonServisi]
        PS[YolcuServisi]
    end

    subgraph Data["Veri Katmanı"]
        RR[SeferDeposu]
        BR[OtobüsDeposu]
        PR[YolcuDeposu]
        BkR[BiletDeposu]
        DM[VeritabanıYöneticisi]
    end

    UI --> Services
    Services --> Data
    Data --> DB[(SQLite)]
```

### Proje Yapısı

```
src/
├── core/           # Alan modelleri (Otobüs, Sefer, Yolcu, Bilet) ve enum'lar
├── database/       # Depo deseni: VeritabanıYöneticisi + 4 depo
├── services/       # İş mantığı: SeferServisi, RezervasyonServisi, YolcuServisi
├── ui/             # Qt widget'ları: AnaEkran, 5 sayfa, KoltukHaritası, TemaYöneticisi
├── utils/          # Doğrulayıcılar (TC Kimlik, e-posta) + PdfDışaAktarıcı
└── main.cpp
```

---

## 🎨 Tasarım

- **Koyu Tema**: Derin lacivert (`#0D1B2A`) + Elektrik mavisi (`#1E88E5`)
- **Açık Tema**: Uyumlu vurgularla temiz beyaz
- **Kenar Çubuğu Navigasyonu**: Material Design ilhamlı stillerle simge tabanlı navigasyon
- **Özel Widget'lar**: QPainter ile çizilmiş, renk kodlu durumlara sahip 2+2 otobüs koltuk düzeni

---

## 🛠️ Teknoloji Yığını

| Bileşen | Teknoloji |
|---------|-----------|
| Dil | C++17 |
| Çerçeve | Qt 6.x |
| Veritabanı | SQLite (QSqlDatabase ile) |
| Derleme | CMake 3.16+ |
| Test | Qt Test |
| CI/CD | GitHub Actions |

---

## 📦 Derleme

### Gereksinimler
- Qt 6.x (Core, Widgets, Sql, PrintSupport)
- CMake 3.16+
- C++17 derleyicisi (GCC 9+, MSVC 2019+, Clang 10+)

### Derleme Adımları

```bash
# Klonla
git clone https://github.com/cagatayerdogan/OtobusBiletSistemi.git
cd OtobusBiletSistemi

# Yapılandır (Qt yolunuzu ayarlayın)
cmake -S . -B build -DCMAKE_PREFIX_PATH="/path/to/Qt/6.x.x/gcc_64"

# Derle
cmake --build build --parallel

# Çalıştır
./build/BusTicketSystem
```

### Windows (Qt Creator ile)
1. `CMakeLists.txt` dosyasını Qt Creator'da açın
2. Qt 6 kitinizi seçin
3. Derleyin & Çalıştırın

### Testleri Çalıştır

```bash
ctest --test-dir build --output-on-failure
```

---

## 📋 Veritabanı Şeması

Uygulama 4 tablodan oluşan SQLite kullanmaktadır:

- **buses** (otobüsler) – Filo yönetimi (plaka, marka, model, kapasite, durum)
- **routes** (seferler) – Sefer planlama (şehirler, zamanlar, fiyat, durum, otobüs FK)
- **passengers** (yolcular) – Yolcu profilleri (ad, TC Kimlik, e-posta, telefon)
- **tickets** (biletler) – Rezervasyonlar (PNR, sefer FK, yolcu FK, koltuk, fiyat, durum)

Şema ilk çalıştırmada otomatik oluşturulur. Ayrıntılar için [`sql/schema.sql`](sql/schema.sql) dosyasına bakın.

---

## 🧪 Testler

3 test paketine dağılmış 22+ birim testi:

| Paket | Testler |
|-------|---------|
| `tst_Validators` | TC Kimlik algoritması, e-posta doğrulama, fiyat kontrolleri |
| `tst_RouteRepository` | CRUD işlemleri, şehre göre arama |
| `tst_BookingService` | Rezervasyon akışı, koltuk çakışmaları, PNR üretimi, iptal |

---

## 📜 Lisans

Bu proje MIT Lisansı ile lisanslanmıştır — ayrıntılar için [LICENSE](LICENSE) dosyasına bakın.

---

## 👤 Yazar

**Cagatay Erdogan** — [@cagatayerdogan](https://github.com/cagatayerdogan)
