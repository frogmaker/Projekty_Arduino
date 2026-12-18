/*
  Edukacyjny fotometr RGB / wzgledny miernik OD — BH1750.
  Arduino Nano / Uno ATmega328P, 5 V, Wire: A4=SDA, A5=SCL.
  BH1750 po stronie 3,3 V dwukierunkowego konwertera I2C.
  Adres 0x23 (ADDR do GND); Wire + BH1750 Christophera Lawsa, 1.3.0.

  RGB i trzy potencjometry sa regulowane RECZNIE. r/g/b wybiera tylko
  etykiete pomiaru; Arduino nie zmienia koloru ani pradu LED.
  Serial 9600: r/g/b kolor, d ciemny, z blank, m probka, x skasuj, h pomoc.
  Pomiar: odrzuc pierwsza ramke, potem 8 swiezych odczytow co >=200 ms.
  Tryb H-resolution, MTreg=69.
  T=(I-D)/(I0-D), OD=-log10(T). To wzgledny pomiar fotometryczny RGB,
  nie pomiar przy jednej potwierdzonej dlugosci fali ani OD600.
  Kalibracja jest w RAM; zmiana LED/geometrii wymaga nowej kalibracji.
*/

#include <Arduino.h>
#include <Wire.h>
#include <BH1750.h>
#include <math.h>

const byte ADRES_BH1750 = 0x23, LICZBA_PROBEK = 8;
const unsigned long ODSTEP_MS = 200, PODGLAD_MS = 1000, PONOWIENIE_MS = 3000;
const float MIN_SYGNAL_LX = 1.0f; // praktyczny margines, nie zmierzona niepewnosc
const float NASYCENIE_LX = 54612.0f; // raw 65535 / 1.2 ~ 54612.5 lx przy MTreg69
const BH1750::Mode TRYB = BH1750::CONTINUOUS_HIGH_RES_MODE;

BH1750 lightMeter;
struct Kalibracja {
  bool maCiemny = false, maBlank = false;
  float ciemny = 0, blank = 0; // srednie surowych wskazan w lx
};
Kalibracja kalibracja[3];
enum Zadanie { BRAK, CIEMNY, BLANK, PROBKA };
// Jawna deklaracja chroni typ enum przed automatycznymi prototypami Arduino IDE.
void rozpocznij(Zadanie nowe);
Zadanie zadanie = BRAK;
byte kanal = 0, pobrano = 0;
float suma = 0;
bool czujnikOK = false, odrzucPierwsza = false;
unsigned long ostatniOdczytMs = 0, ostatniPodgladMs = 0, ostatniaProbaMs = 0;

void prefiks() {
  Serial.print('[');
  Serial.print(kanal == 0 ? 'R' : kanal == 1 ? 'G' : 'B');
  Serial.print(F("] "));
}

void kasujKalibracje(byte indeks) {
  kalibracja[indeks].maCiemny = kalibracja[indeks].maBlank = false;
  kalibracja[indeks].ciemny = kalibracja[indeks].blank = 0;
}

void pomoc() {
  Serial.println(F("FOTOMETR RGB / OD — Serial 9600"));
  Serial.println(F("r/g/b: etykieta koloru (ustaw LED recznie), d: ciemny D,"));
  Serial.println(F("z: blank I0, m: probka I, x: skasuj kanal/anuluj, h: pomoc."));
  Serial.println(F("Kolejnosc dla kazdego koloru: d -> z -> m. Kalibracja tylko w RAM."));
  Serial.println(F("d: zaslon detektor; z: wloz blank; m: wloz probke. Potem wyslij litere."));
  Serial.println(F("Nie zmieniaj LED, geometrii ani probki podczas zbierania 8 odczytow."));
}

void bladCzujnika() {
  czujnikOK = false;
  zadanie = BRAK;
  odrzucPierwsza = false;
  for (byte i = 0; i < 3; i++) kasujKalibracje(i);
  ostatniaProbaMs = millis();
  Serial.println(F("BLAD BH1750/I2C. Kalibracje skasowane; proba polaczenia za 3 s."));
}

bool inicjalizujCzujnik() {
  Wire.begin();
  Wire.setClock(100000UL);
#if defined(ARDUINO_ARCH_AVR)
  Wire.setWireTimeout(25000UL, true); // rdzen Arduino AVR Boards 1.8.8
  Wire.clearWireTimeoutFlag();
#endif
  bool ok = lightMeter.begin(TRYB, ADRES_BH1750);
#if defined(ARDUINO_ARCH_AVR)
  ok = ok && !Wire.getWireTimeoutFlag();
#endif
  ostatniOdczytMs = millis();
  ostatniaProbaMs = ostatniOdczytMs;
  czujnikOK = ok;
  Serial.println(ok ? F("BH1750 gotowy: H-resolution, MTreg=69, 0x23.")
                    : F("Nie znaleziono BH1750. Sprawdz zasilanie i I2C; ponawiam co 3 s."));
  return ok;
}

void rozpocznij(Zadanie nowe) {
  if (!czujnikOK) {
    Serial.println(F("Brak czujnika — najpierw przywroc komunikacje."));
    return;
  }
  Kalibracja& k = kalibracja[kanal];
  if (nowe != CIEMNY && !k.maCiemny) {
    prefiks(); Serial.println(F("Najpierw wykonaj d: ciemny D."));
    return;
  }
  if (nowe == PROBKA && !k.maBlank) {
    prefiks(); Serial.println(F("Najpierw wykonaj z: blank I0."));
    return;
  }
  if (nowe == CIEMNY) kasujKalibracje(kanal);
  if (nowe == BLANK) k.maBlank = false;
#if defined(ARDUINO_ARCH_AVR)
  Wire.clearWireTimeoutFlag();
#endif
  // Nowa integracja po komendzie: nie przyjmuj ramki sprzed zmiany probki.
  bool ok = lightMeter.configure(TRYB);
#if defined(ARDUINO_ARCH_AVR)
  ok = ok && !Wire.getWireTimeoutFlag();
#endif
  if (!ok) { bladCzujnika(); return; }
  ostatniOdczytMs = millis();
  pobrano = 0;
  suma = 0;
  odrzucPierwsza = true;
  zadanie = nowe;
  prefiks();
  Serial.print(nowe == CIEMNY ? F("CIEMNY") : nowe == BLANK ? F("BLANK") : F("PROBKA"));
  Serial.println(F(": pomijam ramke przejsciowa, zbieram 8 odczytow. x anuluje."));
}

void zakonczPartie() {
  Zadanie zakonczone = zadanie;
  zadanie = BRAK;
  float srednia = suma / LICZBA_PROBEK;
  Kalibracja& k = kalibracja[kanal];
  prefiks(); Serial.print(F("Srednia (8): ")); Serial.print(srednia, 3); Serial.println(F(" lx"));
  if (zakonczone == CIEMNY) {
    k.ciemny = srednia;
    k.maCiemny = true;
    k.maBlank = false;
    Serial.println(F("D zapisane. Odslon detektor, wloz blank i wykonaj z."));
    return;
  }
  float sygnal = srednia - k.ciemny;
  if (zakonczone == BLANK) {
    if (sygnal <= MIN_SYGNAL_LX) {
      Serial.println(F("BLANK niewazny: I0-D <= 1 lx. Sprawdz tor i powtorz kalibracje."));
      return;
    }
    k.blank = srednia;
    k.maBlank = true;
    Serial.print(F("I0-D: ")); Serial.print(sygnal, 3); Serial.println(F(" lx. Blank zapisany; m mierzy probke."));
    return;
  }
  float odniesienie = k.blank - k.ciemny;
  Serial.print(F("I-D: ")); Serial.print(sygnal, 3);
  Serial.print(F(" lx; I0-D: ")); Serial.print(odniesienie, 3); Serial.println(F(" lx"));
  if (sygnal <= MIN_SYGNAL_LX || odniesienie <= MIN_SYGNAL_LX) {
    Serial.println(F("OD niewyznaczona: skorygowany sygnal <= 1 lx. Nie podstawiamy zera."));
    return;
  }
  float transmisja = sygnal / odniesienie;
  float od = -log10(transmisja);
  if (!isfinite(transmisja) || !isfinite(od)) {
    Serial.println(F("OD niewyznaczona: niepoprawne obliczenie."));
    return;
  }
  Serial.print(F("T: ")); Serial.print(100.0f * transmisja, 3);
  Serial.print(F(" %; OD_wzgledna: ")); Serial.println(od, 4);
  if (transmisja > 1.0f) {
    Serial.println(F("UWAGA T>100%, OD<0: sprawdz dryft, blank i geometrie; wynik zachowany."));
  }
}

void obsluzSerial() {
  if (!Serial.available()) return;
  char c = Serial.read();
  if (c == '\r' || c == '\n' || c == ' ' || c == '\t') return;
  if (c == 'x' || c == 'X') {
    zadanie = BRAK;
    odrzucPierwsza = false;
    kasujKalibracje(kanal);
    prefiks(); Serial.println(F("Partia anulowana; kalibracja kanalu skasowana."));
    return;
  }
  if (zadanie != BRAK) {
    Serial.println(F("Trwa partia. Poczekaj na wynik albo wyslij x."));
    return;
  }
  if (c >= 'A' && c <= 'Z') c += 'a' - 'A';
  if (c == 'r' || c == 'g' || c == 'b') {
    kanal = c == 'r' ? 0 : c == 'g' ? 1 : 2;
    prefiks(); Serial.println(F("Etykieta wybrana. Ustaw kolor LED recznie; po zmianie warunkow skasuj kalibracje x."));
  } else if (c == 'd') rozpocznij(CIEMNY);
  else if (c == 'z') rozpocznij(BLANK);
  else if (c == 'm') rozpocznij(PROBKA);
  else if (c == 'h' || c == '?') pomoc();
  else Serial.println(F("Nieznana komenda. h = pomoc."));
}

void setup() {
  Serial.begin(9600);
  pomoc();
  inicjalizujCzujnik();
}

void loop() {
  obsluzSerial();
  unsigned long teraz = millis();
  if (!czujnikOK) {
    if (teraz - ostatniaProbaMs >= PONOWIENIE_MS) inicjalizujCzujnik();
    return;
  }
  if (teraz - ostatniOdczytMs < ODSTEP_MS || !lightMeter.measurementReady(true)) return;
#if defined(ARDUINO_ARCH_AVR)
  Wire.clearWireTimeoutFlag();
#endif
  float lux = lightMeter.readLightLevel();
  ostatniOdczytMs = millis();
  bool blad = !isfinite(lux) || lux < 0;
#if defined(ARDUINO_ARCH_AVR)
  blad = blad || Wire.getWireTimeoutFlag();
#endif
  if (blad) { bladCzujnika(); return; }
  if (zadanie != BRAK && odrzucPierwsza) {
    odrzucPierwsza = false;
    prefiks(); Serial.println(F("Ramka przejsciowa pominieta. Zaczynam srednia z 8."));
    return;
  }
  if (lux >= NASYCENIE_LX) {
    if (zadanie != BRAK || teraz - ostatniPodgladMs >= PODGLAD_MS) {
      prefiks(); Serial.println(F("NASYCENIE: pomiar niewazny. Zmniejsz swiatlo i skalibruj ponownie."));
      ostatniPodgladMs = millis();
    }
    zadanie = BRAK;
    return;
  }
  if (zadanie != BRAK) {
    suma += lux;
    ++pobrano;
    prefiks(); Serial.print(F("Odczyt ")); Serial.print(pobrano); Serial.println(F("/8"));
    if (pobrano == LICZBA_PROBEK) zakonczPartie();
  } else if (teraz - ostatniPodgladMs >= PODGLAD_MS) {
    ostatniPodgladMs = millis();
    prefiks(); Serial.print(F("Swiatlo: ")); Serial.print(lux, 3); Serial.println(F(" lx"));
  }
}
