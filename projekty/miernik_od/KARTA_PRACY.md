# Karta pracy — Miernik światła przechodzącego przez próbkę

Imię / grupa: ....................................  Data: ........................

[Instrukcja i schematy](README.md) · [Program](miernik_od/miernik_od.ino)

## 1. Sprawdź układ

Zidentyfikuj wspólną elektrodę RGB, sprawdź zasilanie, połączenia I²C i ustawienie jednej zworki. Przygotuj osłonięty tor LED → kuweta → BH1750. Zapisz, które elementy rozpoznano na zdjęciach, a które dodano w wariancie wykonawczym.

...........................................................................................................

Dlaczego ustawienie potencjometru na dużą rezystancję nie jest pewnym wyłączeniem kanału?

...........................................................................................................

## 2. Wykonaj D, blank i próbkę

Użyj np. wody jako blanku i wody z barwnikiem spożywczym jako próbki. Wysyłaj jedną komendę naraz przez Serial9600. Dla wybranej barwy: zasłonięty detektor + d; blank w torze + z; próbka + m. Czekaj na ukończenie każdej partii.

Tabele są puste — wpisz rzeczywiste dane ze swojego układu.

| Kanał | D [lx] | I0 blanku [lx] | I próbki [lx] | T [%] | OD względna |
|---|---:|---:|---:|---:|---:|
| R | | | | | |
| G | | | | | |
| B | | | | | |

Po zmianie barwy ustaw właściwą zworkę, etykietę r/g/b i osobną kalibrację. Nie zmieniaj jasności między blankiem i próbką.

Która barwa jest najsilniej osłabiana przez próbkę? Czy jest to zgodne z jej wyglądem? Uwzględnij szerokie pasma LED i charakterystykę detektora.

...........................................................................................................

## 3. Sprawdź rachunek

Dane wyłącznie do obliczeń, nie pomiar z układu: D=2 lx, I0=102 lx, I=12 lx.

I0−D = ................ lx; I−D = ................ lx; T = ................ .

T[%] = ................ %; OD=−log10(T) = ................ .

Dlaczego nie liczymy `−log10(10)`, gdy transmisja wynosi 10%?

...........................................................................................................

## 4. Powtórz i rozcieńcz

Wykonaj trzy pomiary tej samej próbki bez zmiany ustawień. Następnie przygotuj rozcieńczenia o znanych proporcjach. Zachowaj tę samą drogę optyczną, barwę i blank.

| Próbka / rozcieńczenie | Próba | T [%] | OD względna | Obserwacje |
|---|---:|---:|---:|---|
| Próbka wyjściowa | 1 | | | |
| Próbka wyjściowa | 2 | | | |
| Próbka wyjściowa | 3 | | | |
| Rozcieńczenie: ........ | 1 | | | |
| Rozcieńczenie: ........ | 1 | | | |

Porównaj powtarzalność i zależność OD od rozcieńczenia. Nie zakładaj z góry idealnej liniowości — zapisz, co rzeczywiście zaobserwowano.

...........................................................................................................

## 5. Oceń ograniczenia

Wyjaśnij: po co zasłaniać tor przed światłem otoczenia? Jak wpływają pęcherzyki, brudna kuweta i zmiana potencjometru? Dlaczego nie można nazwać wyniku OD600 tylko dlatego, że użyto czerwonej albo zielonej LED?

...........................................................................................................

Co oznacza OD niewyznaczona przy sygnale poniżej progu? Dlaczego program zachowuje ujemną OD z uwagą, zamiast wpisywać zero?

...........................................................................................................
