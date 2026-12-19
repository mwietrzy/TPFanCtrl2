# TPFanControl X395 — 2.5.1-fix.7 (2.5.1.7)
Wersja własnego forka mwietrzy/TPFanCtrl2. Nie składać nowego PR do autora.

## Poprawka
Po otwarciu klapy odtwarzany jest wybrany tryb, a BIOS fizycznie steruje
wentylatorem do uzyskania dwóch poprawnych odczytów po filtracji.
Brak prawidłowych danych nie odznacza Smart i nie zatrzymuje aktualizacji
okna. Wyczyść historię filtra po wznowieniu; ponów otwarcie backendu EC
po utrzymujących się błędach. Nie zmieniono krzywej ani stabilizacji RPM.
Poziom 7: około 3900 RPM na X395.

## Kompilacja i UniLauncher
- Repo: mwietrzy/TPFanCtrl2
- Workflow: windows-build.yml
- Artefakt: TPFanControl-windows
- VERSION.txt: 2.5.1.7
- Artefakt musi być z udanego przebiegu Actions. W środku dokładnie jeden
  EXE, moduł LpcACPIEC.bin, TPFanControl.ini z aktualną konfiguracją X395,
  licencje oraz SHA256.txt (sam skrót 64 znaki).
- MSVC Release Win32, statyczny CRT; PawnIO działa także z procesem 32-bit.
  Lokalny projekt Code::Blocks pozostaje dostępny.
- W UniLauncher wybierz instalację z GitHub, podaj repo. Zaznacz uruchamianie
  jako administrator, jeżeli program działa jako samodzielny silnik.
- Przy przejściu ze starszej instalacji zamknij stary silnik i wyłącz jego
  zadanie TPFanControl-X395 przed uruchomieniem nowego. Jeżeli używasz usługi
  TPFanControl, nie uruchamiaj jej starszej wersji obok nowego programu.
  Zachowaj kopię aktualnej konfiguracji. Nie usuwaj działającej wersji
  przed potwierdzeniem nowej; w czasie testów kontroluj temperaturę.
- Artefakt zawiera konfigurację przekazaną 19.12.2026 (Log2File=1,
  IgnoreSensors=no5,pwr, dokładnie ta sama krzywa). UniLauncher instaluje
  nowy katalog dla każdego builda: jeśli zmienisz później INI, skopiuj
  zmodyfikowany plik do katalogu aktualnej wersji przed uruchomieniem, jeśli używasz UniLaunchera starszego niż 3.24. UniLauncher 3.24 zachowuje INI przy aktualizacji instalacji.
- Test sprzętowy: Smart, zamknij i otwórz klapę; po ustabilizowaniu
  czujników Smart musi ponownie regulować wentylator. Sprawdź log, stan
  0x80 i temperatury. Przetestuj także ręczny wybór Smart oraz BIOS.
  Dodatkowy rejestr czujnika nie jest automatycznie ignorowany.
