# Miernik światła przechodzącego przez próbkę

**Edukacyjny fotometr RGB / względny miernik OD** · **Płytka:** klasyczne Nano, ATmega328P, 5 V · **Detektor:** BH1750.

Projekt pokazuje zasadę działania prostego spektrofotometru: źródło oświetla próbkę, detektor mierzy światło po przejściu przez nią, a program porównuje wynik z próbką odniesienia. Dioda RGB daje trzy ręcznie wybierane barwy. BH1750 odczytuje natężenie oświetlenia w luksach; z pomiaru ciemnego, blanku i próbki obliczamy względną transmisję oraz **OD dla wybranego kanału**.

To fotometr z trzema szerokimi pasmami. Nie wyznacza pełnego widma ani OD600: model i długości fal diody ze zdjęć nie są znane, a BH1750 ma charakterystykę zbliżoną do czułości oka. Wyniki służą do porównań przy zachowaniu tego samego źródła i geometrii.

[Program miernika OD](miernik_od/miernik_od.ino) · [Karta pracy](KARTA_PRACY.md) · [Schemat montażowy](schemat_montazowy.png) · [Schemat elektryczny](schemat_elektryczny.png) · [Tor optyczny](tor_optyczny.png)

## Materiały źródłowe i odtworzenie układu

![Dostarczone zdjęcie układu — Nano, BH1750, RGB i potencjometry](spec2.jpg)

[Drugie ujęcie układu](spec1.jpg) · [Oryginalny szkic z folderu OB](spectrophotometer_copy_20261218135341/spectrophotometer_copy_20261218135341.ino)

Na zdjęciach rozpoznano płytkę w formacie Nano z USB mini, moduł z nadrukiem BH1750, czteronóżkową LED RGB, trzy potencjometry montażowe i zasilacz płytki stykowej w stylu MB102. Nie da się odczytać oznaczenia mikrokontrolera, modelu LED, wartości potencjometrów ani wszystkich końców przewodów. Nie ma widocznego uchwytu próbki ani osłoniętego toru optycznego.

Schemat przedstawia **odtworzenie funkcjonalne i opisany wariant do montażu**. Wspólna katoda LED jest założeniem wymagającym sprawdzenia miernikiem. Konwerter I²C, trzy stałe rezystory 1 kΩ oraz rozłączane zworki są dodatkami do tego wariantu; nie uznano ich za elementy potwierdzone na fotografii. Tor optyczny jest propozycją konstrukcji.

Oryginalny szkic zachowano bez zmian: uruchamia Wire, odczytuje BH1750 i co sekundę wypisuje `Light: ... lx` przez Serial 9600. Nie ma w nim kalibracji, obliczeń OD ani sprawdzania błędów. Nowy szkic dodaje te funkcje, pozostawiając ręczną regulację RGB.

## Potrzebne elementy

| Element | Ilość | Uwagi |
|---|---:|---|
| Klasyczne Nano / klon, ATmega328P 16 MHz, 5 V | 1 | Wariant programu; sprawdź oznaczenie swojej płytki. Kod skompilowano także dla Uno R3. |
| Moduł BH1750 przystosowany do zasilania 3,3 V | 1 | Sprawdź wymagania modułu, jego regulator i nadruki wyprowadzeń. |
| LED RGB, cztery wyprowadzenia | 1 | Wariant schematu: wspólna katoda; identyfikacja opisana poniżej. |
| Potencjometry montażowe | 3 | Regulacja prądu R/G/B jako reostaty; wartości ze zdjęć nie są znane. |
| Rezystory stałe 1 kΩ, co najmniej 0,125 W | 3 | Dodane ograniczenie prądu przy dowolnej nastawie potencjometru. |
| Dwukierunkowy konwerter poziomów I²C, np. moduł BSS138 | 1 | Co najmniej dwa kanały, strona 5 V i strona 3,3 V, z rezystorami podciągającymi. |
| Rozłączane zworki / przewody albo przełączniki | 3 | Wybór pojedynczej barwy przez fizyczne rozłączenie pozostałych torów. |
| Płytka stykowa, przewody i kabel USB | 1 komplet | Zasilanie i programowanie Nano. |
| Kuweta lub przezroczysty pojemnik i stały uchwyt | 1 komplet | Powtarzalna droga światła przez próbkę. |
| Ciemna obudowa toru, przesłony, nieprzezroczysta osłona detektora | 1 komplet | Ograniczenie światła otoczenia i światła omijającego próbkę. |
| Rozpuszczalnik / blank oraz badane próbki | Według ćwiczenia | Np. woda i jej rozcieńczenia z barwnikiem spożywczym. |

Zasilacz breadboardowy widoczny na zdjęciach nie jest potrzebny w opisanym wariancie USB. Używamy szyn **5 V dla Nano i RGB** oraz **3,3 V dla strony czujnika i konwertera**. Przed podłączeniem sprawdź napięcia klona Nano; jeśli potrzebne jest osobne źródło 3,3 V, zastępuje ono to wyjście, ze wspólną masą. Nie łącz równolegle niezależnych wyjść zasilaczy.

## Schemat i połączenia

![Schemat montażowy — wariant wykonawczy Nano, RGB i BH1750](schemat_montazowy.png)

[Powiększ schemat montażowy](schemat_montazowy.png) · [Schemat elektryczny](schemat_elektryczny.png)

Nazwy węzłów oznaczają wspólne połączenie. Kropki łączą przewody, a przecięcia bez kropek go nie tworzą. Rysunki używają **logicznych nazw** pinów LED, modułu i konwertera; ich położenie na konkretnych elementach sprawdź po nadrukach i pomiarem. Dobierz otwory breadboardu według jego grup styków. Montuj i przepinaj przewody przy odłączonym zasilaniu.

### BH1750 i I²C

| Połączenie | Dokąd |
|---|---|
| Nano A4 / SDA | HV1 konwertera |
| Nano A5 / SCL | HV2 konwertera |
| Konwerter HV | 5 V |
| Konwerter LV | 3,3 V |
| Konwerter LV1 | SDA modułu BH1750 |
| Konwerter LV2 | SCL modułu BH1750 |
| VCC modułu w wariancie 3,3 V | 3,3 V |
| ADDR modułu | GND — adres 0x23 |
| Wszystkie GND | Wspólna masa |

Sam układ BH1750FVI wymaga **VCC 2,4–3,6 V**, a jego interfejs odnosi się do DVI. Moduły mogą mieć dodatkowy regulator i różne wymagania wejściowe. Nie ustalono wersji płytki ze zdjęć: przed jej użyciem potwierdź dopuszczalne VCC i napięcie na samym czujniku. Schemat zakłada moduł działający poprawnie przy zasilaniu 3,3 V; konwerter dopasowuje obie linie do Nano 5 V. Wybierz konwerter do dwukierunkowego I²C z pull-upami po obu stronach.

### RGB i regulacja jasności

Dla wspólnej katody wykonaj trzy osobne tory:

```text
5 V → rezystor 1 kΩ → potencjometr jako reostat → zworka J_R → anoda R
5 V → rezystor 1 kΩ → potencjometr jako reostat → zworka J_G → anoda G
5 V → rezystor 1 kΩ → potencjometr jako reostat → zworka J_B → anoda B
wspólna katoda K → GND
```

Suwak potencjometru połącz z jednym jego końcem, a pozostały koniec stanowi drugie wyprowadzenie reostatu, jak na rysunku. Stałe 1 kΩ ograniczają prąd gałęzi do mniej niż 5 mA przy 5 V także przy nastawie potencjometru bliskiej zeru.

**Podczas osobnego pomiaru R/G/B zamknij tylko jedną zworkę.** Maksymalna rezystancja potencjometru nie zapewnia pełnego wyłączenia pozostałych barw. Zworką może być rozpinany przewód; ustaw ją przed kalibracją i nie ruszaj toru podczas zbierania danych.

### Jak sprawdzić nieoznaczoną LED

Odłącz LED od układu. Użyj testu diody w mierniku i sprawdź, który wspólny styk tworzy trzy złącza świecące różnymi kolorami. Przy wspólnej katodzie czarny przewód miernika jest na COM, a czerwonym sprawdzasz kolejno anody; przy wspólnej anodzie polaryzacja jest odwrotna. Napięcie testowe niektórych mierników może nie wystarczyć do zaświecenia niebieskiej lub zielonej struktury. Alternatywą jest sprawdzanie pojedynczych złączy z ograniczeniem prądu, np. 3,3 V przez 1 kΩ, zgodnie z dokumentacją elementu. Nie wyprowadzaj numeracji tylko z długości nóżek.

Jeśli potwierdzisz **wspólną anodę**, COM łączy się z 5 V, a każdą katodę przez reostat, stałe 1 kΩ i rozłączaną zworkę z GND. Kod działa tak samo, bo nie steruje LED przez GPIO. Główny rysunek przedstawia wyłącznie wariant wspólnej katody.

Przykładowe karty producenta: [Kingbright RGB ze wspólną katodą](https://www.kingbrightusa.com/images/catalog/SPEC/WP154A4SUREQBFZGW.pdf) oraz [RGB ze wspólną anodą](https://www.kingbrightusa.com/images/catalog/SPEC/WP154A4SEJ3VBDZGW-CA.pdf). Pokazują budowę takich diod; nie identyfikują elementu użytkownika. Nie przypisujemy mu ich numeracji, napięć przewodzenia ani długości fal.

## Tor optyczny i zasada pomiaru

![Tor optyczny, pomiar ciemny, blank i próbka](tor_optyczny.png)

Zamocuj LED, kuwetę i BH1750 w stałych pozycjach w ciemnej obudowie. Światło powinno przechodzić przez próbkę, a nie obok niej. Zadbaj o tę samą kuwetę, jej orientację, objętość płynu, czyste ścianki i brak pęcherzyków w torze. Nie zalewaj elektroniki.

Dla każdego kanału wykonujemy trzy pomiary:

- **D — odczyt ciemny:** detektor całkowicie zasłonięty nieprzezroczystą osłoną.
- **I0 — blank:** odsłonięty detektor i kuweta z tym samym rozpuszczalnikiem bez badanej substancji/barwnika.
- **I — próbka:** badany roztwór w tym samym torze i przy tych samych ustawieniach LED.

Każda wartość jest średnią z ośmiu świeżych wskazań. Program pomija pierwszą ramkę po komendzie, a kolejne odczyty dzieli co najmniej 200 ms; partia trwa nominalnie co najmniej 1,8 s i może wydłużyć się o komunikację.

```text
I0_skorygowane = I0 − D
I_skorygowane  = I − D
T              = (I − D) / (I0 − D)
T[%]           = 100 × T
OD_względna    = −log10(T)
```

OD jest bezwymiarowa. Przykład wyłącznie rachunkowy: dla T=0,1, czyli 10%, OD=1. Logarytmujemy ułamek transmisji, a nie samą liczbę procentów. Definicję absorbancji jako logarytmu stosunku mocy opisuje [IUPAC](https://goldbook.iupac.org/terms/view/A00028); tutaj stosujemy analogiczne obliczenie do względnych wskazań fotometrycznych.

## Uruchomienie i obsługa

1. Zmontuj zweryfikowany wariant, ustaw jeden kanał LED i zbuduj osłonięty tor optyczny. Ustaw początkowo dużą rezystancję potencjometru, potem dobierz jasność i pozostaw ją stałą.
2. W Menedżerze bibliotek Arduino IDE zainstaluj **BH1750**, autor **Christopher Laws**. Sprawdzona wersja: **1.3.0**. Wire pochodzi z pakietu **Arduino AVR Boards**; sprawdzono 1.8.8.
3. Otwórz [miernik_od.ino](miernik_od/miernik_od.ino), pozostawiając go w folderze `miernik_od`. Wybierz Nano / ATmega328P i właściwy bootloader albo Uno R3, port, następnie wgraj.
4. Otwórz Monitor portu szeregowego, **9600 baud**. Wysyłaj po jednej literze; CR/LF są ignorowane.
5. Dla fizycznie włączonej czerwieni wyślij `r`. Zasłoń detektor, wyślij `d` i zaczekaj na zapis D.
6. Odsłoń detektor, włóż blank, zamknij obudowę, wyślij `z` i poczekaj na zapis I0.
7. Włóż próbkę, zachowaj ustawienia i geometrię, wyślij `m`. Po zebraniu danych odczytaj T oraz względną OD.
8. Dla zieleni i niebieskiego ręcznie przełącz zworki, wybierz `g` albo `b` i wykonaj właściwe D oraz I0. Powtórz pomiar próbki.

| Komenda | Działanie |
|---|---|
| r / g / b | Wybór rekordu R/G/B w RAM — **nie przełącza fizycznego koloru LED**. |
| d | Pomiar D; usuwa dotychczasową kalibrację aktywnego kanału. |
| z | Pomiar blanku I0; wymaga wcześniej D. |
| m | Pomiar próbki i obliczenie T/OD; wymaga D oraz ważnego I0. |
| x | Anulowanie partii i skasowanie kalibracji aktywnego kanału. |
| h / ? | Pomoc. |

Wielkie litery również działają. Podczas partii nowe zadania i zmiana kanału są blokowane; `x` pozwala anulować. Kalibracja jest osobna dla R/G/B i istnieje tylko w RAM. Restart ją usuwa. Po zmianie jasności, położenia LED/detektora, kuwety lub innych warunków wykonaj `x`, następnie nowe `d` i `z`. Program nie wykrywa ręcznych zmian potencjometrów.

W spoczynku Serial pokazuje podgląd lux nominalnie raz na sekundę. Komunikaty zawierają etykiety, jednostki i stan — nie są wejściem liczbowym dla odbiornika Pico ani Kreślarza portu szeregowego. Do odczytu podstawowych luksów można również użyć zachowanego szkicu oryginalnego.

## Ograniczenia i błędy

- BH1750 jest czujnikiem oświetlenia o charakterystyce zbliżonej do oka. Ratio dla tej samej barwy i ustawień jest użyteczne edukacyjnie, ale nie jest pomiarem przy jednej znanej długości fali. Światło rozproszone, widmo LED i charakterystyka detektora wpływają na wynik.
- Tryb H-resolution, domyślny MTreg=69, ma czas konwersji do 180 ms. Biblioteka 1.3.0 przelicza surowy wynik przez współczynnik 1,2. Program odrzuca wartości bliskie pełnej skali, od **54 612 lx**. Ten próg dotyczy właśnie tych ustawień.
- Dla `I0−D ≤1 lx` blank jest nieważny; dla `I−D ≤1 lx` OD jest niewyznaczona. To jawny praktyczny margines programu, a nie zmierzona niepewność ani laboratoryjna granica wykrywalności. Sygnał w doświadczeniu powinien być wyraźnie większy.
- T powyżej 100% i ujemna OD są pokazywane z uwagą o sprawdzeniu blanku, dryftu i geometrii. Program nie zastępuje ich zerem ani nie ogranicza sztucznie do 100%.
- Brak czujnika, błąd odczytu lub timeout I²C kasuje wszystkie kalibracje i powoduje ponawianie połączenia co 3 s. Nasycenie przerywa bieżącą partię. Po zmniejszeniu jasności wykonaj nową kalibrację.
- Światło omijające próbkę może zawyżyć transmisję, zwłaszcza dla ciemnych próbek. Samo odjęcie D nie usuwa światła otoczenia wpadającego podczas odsłoniętego pomiaru — potrzebna jest osłona.
- Trzy lub cztery miejsca po przecinku w komunikacie nie oznaczają takiej dokładności. Pomiar obejmuje osłabienie światła, również przez rozpraszanie; nie wyznacza automatycznie stężenia bez osobnej krzywej wzorcowej i sprawdzenia metody.

| Objaw | Co sprawdzić |
|---|---|
| Nie znaleziono BH1750 | VCC/GND, właściwe napięcie modułu, A4/A5, strony HV/LV konwertera i ADDR=GND. |
| Zmieniono ADDR na 3,3 V | Adres to 0x5C; dostosuj `ADRES_BH1750` albo przywróć połączenie GND. |
| RGB świeci jednocześnie kilkoma barwami | Odłącz pozostałe tory zworkami; sam potencjometr nie gwarantuje wyłączenia. |
| LED nie świeci | Sprawdź wspólną elektrodę i mapę kolorów, zamknięcie zworki, reostat i zasilanie. |
| Blank za słaby | Sprawdź tor, zwiększ sygnał w zakresie bez nasycenia, potem wykonaj nową kalibrację. |
| Wyniki niestabilne | Osłoń tor, ustabilizuj mocowania i jasność, sprawdź czystość kuwet, pęcherzyki oraz powtarzalność blanku. |

## Sprawdzenie programowe

Nowy program i zachowany szkic oryginalny skompilowano oraz zlinkowano dla **Nano i Uno, ATmega328P 16 MHz**, z **Arduino AVR Boards 1.8.8** i **BH1750 1.3.0**. Program OD zajmuje **10 912 B Flash i 482 B statycznego RAM**, oryginał **6990 B Flash i 442 B RAM**; bez ostrzeżeń szkiców i biblioteki. Osiem grup testów logiki sprawdziło kalibrację, świeżość danych, rachunek OD, błędy, nasycenie, niezależność kanałów i zawinięcie czasu.

Nie wykonano pomiarów fizycznej próbki ani kalibracji laboratoryjnej. Zdjęcia pochodzą z materiałów użytkownika. Schemat toru pokazuje procedurę, a karta pracy ma puste tabele na rzeczywiste wyniki.

## Źródła

- [ROHM — karta BH1750FVI, dokument producenta udostępniony przez Velleman](https://cdn.velleman.eu/downloads/29/infosheets/bh1750fvi-e_datasheet.pdf).
- [BH1750 1.3.0 — biblioteka Christophera Lawsa](https://github.com/claws/BH1750/tree/1.3.0).
- [Nexperia AN10441 — dwukierunkowe dopasowanie poziomów I²C](https://assets.nexperia.com/documents/application-note/AN10441.pdf).
- [Arduino Nano — dokumentacja](https://docs.arduino.cc/hardware/nano/) i [pinout](https://docs.arduino.cc/resources/pinouts/A000005-full-pinout.pdf).
- Przykładowe RGB Kingbright: [wspólna katoda](https://www.kingbrightusa.com/images/catalog/SPEC/WP154A4SUREQBFZGW.pdf), [wspólna anoda](https://www.kingbrightusa.com/images/catalog/SPEC/WP154A4SEJ3VBDZGW-CA.pdf).
- [IUPAC — absorbancja](https://goldbook.iupac.org/terms/view/A00028).

[← Katalog Projekty_Arduino](https://github.com/frogmaker/Projekty_Arduino#katalog-projektów)
