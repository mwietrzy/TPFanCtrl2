TPFanCtrl2 v2.5.1-fix.7 / Code::Blocks 20.03

Otworz TPFanCtrl2.cbp, wybierz Debug lub Release i uruchom Build -> Rebuild.
Konfiguracja uzywa -std=gnu++14 zamiast -std=gnu++17, usuwajac
konflikt std::byte z Windows RPC (rpcndr.h).

Nie zmieniaj zrodel ani INI w celu naprawy tego konfliktu.
Wyniki kompilacji: Debug/TPFanControl.exe lub Release/TPFanControl.exe.

Kompilacja na Windows musi zostac potwierdzona w GitHub Actions.
Nie zastępuj uruchomionego programu przed sprawdzeniem kompilacji.

W fix.6 poprawiono niezgodna deklaracje OnTrayNotification dla Win64 w trzech kopiach SystemTraySDK.cpp.

fix.6: Poprawione 64-bitowe przekazywanie wskaznika this do watku Windows.
