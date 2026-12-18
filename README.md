# Projekty Arduino

Edukacyjne projekty Arduino i Raspberry Pi Pico: kod, schematy połączeń i instrukcje uruchomienia. Każdy projekt ma własny folder, opis sprzętu i materiały.

## Katalog projektów

| Projekt | Płytka | Materiały |
| --- | --- | --- |
| [EMG — rejestracja sygnału mięśniowego](projekty/emg/README.md) | Nano / Uno, ATmega328P, 5 V | Kod Arduino, protokół transmisji, schematy i przykład syntetyczny |
| [EKG — rejestracja z nakładką Olimex](projekty/ekg/README.md) | UNO R3 + SHIELD-EKG-EMG, 5 V | Oryginalny kod, analiza, schematy i dostarczony wynik JPG |
| [System do obsługi i wyświetlania sygnalu](projekty/system_sygnalu/README.md) | Pico 2 W + źródło UART | Przycisk „zbieraj dane”, zapis następnych 5 s, wykres WWW, format 1–4 kanałów, nadajniki i schemat z EKG jako przykładem |
| [Miernik światła przechodzącego przez próbkę](projekty/miernik_od/README.md) | Nano / Uno, ATmega328P, 5 V + RGB i BH1750 | Edukacyjny fotometr RGB, pomiar ciemny i blank, względna transmisja oraz OD, zdjęcia układu, schematy i karta pracy |

## Układ repozytorium

```text
projekty/
├── emg/                # rejestracja sygnału mięśniowego
├── ekg/                # rejestracja EKG z nakładką Olimex
├── system_sygnalu/
│   ├── README.md
│   ├── PROTOKOL.md
│   ├── URZADZENIE_NADAWCZE.md
│   ├── pico_serwer/     # Arduino IDE: odbiornik UART, rejestrator i strona WWW
│   ├── przyklady/       # testowe źródło i odczyt analogowy dla UNO/Nano
│   └── schematy/        # montaż i połączenia z przykładowym urządzeniem EKG
└── miernik_od/
    ├── README.md
    ├── KARTA_PRACY.md
    ├── miernik_od/      # Arduino IDE: kalibracja D/I0 i pomiar względnej OD
    ├── spectrophotometer_copy_20261218135341/  # zachowany szkic źródłowy
    ├── schemat_montazowy.png
    ├── schemat_elektryczny.png
    ├── tor_optyczny.png
    └── spec1.jpg, spec2.jpg  # dostarczone zdjęcia układu
szablon_projektu/        # punkt wyjścia do następnego projektu
DODAWANIE_PROJEKTU.md
```

## Kolejny projekt

Skopiuj [szablon projektu](szablon_projektu/README.md) do nowego folderu w `projekty/`, uzupełnij jego materiały i dodaj wiersz do katalogu powyżej. Szczegóły: [dodawanie projektu krok po kroku](DODAWANIE_PROJEKTU.md).

Wybierz projekt z tabeli i zacznij od jego README. Są w nim informacje o płytce, napięciu zasilania, połączeniach i sposobie uruchomienia.

Nowy system wykresów jest uniwersalnym odbiornikiem **danych liczbowych UART**, nie tylko EKG. W [instrukcji urządzenia nadawczego](projekty/system_sygnalu/URZADZENIE_NADAWCZE.md) opisano, jak wysyłać do Pico ten sam strumień, który wcześniej trafiał do Serial Monitora, oraz kiedy potrzebny jest adapter lub dopasowanie napięć. Po kliknięciu „zbieraj dane” powstaje nowy zapis kolejnych **5 sekund**; wynik jest wyświetlany w przeglądarce przez lokalny serwer Pico 2 W.

Czwarty projekt pokazuje zasadę pomiaru światła przechodzącego przez próbkę. [Fotometr RGB z BH1750](projekty/miernik_od/README.md) porównuje blank i próbkę po korekcji ciemnego, wyznaczając względną transmisję i OD dla ręcznie wybranej barwy. Instrukcja rozróżnia elementy rozpoznane na zdjęciach i wariant wykonawczy, wskazuje parametry LED wymagające potwierdzenia oraz ograniczenia pomiaru fotometrycznego.

---

Przygotowanie warsztatów było możliwe dzięki środkom z Funduszu Granowego Stowarzyszenia Absolwentów Programu klasa finansowanego przez Fundację BNP Paribas

![Program Klasa i Fundacja BNP Paribas](assets/sponsor/logo.png)
