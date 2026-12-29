# Zugzwang: Schach-Engine in C++20

## Befehle
- Konfigurieren: cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
- Bauen: cmake --build build
- Testen: ctest --test-dir build --output-on-failure
- Sanitizer: cmake -S . -B build-debug -G Ninja -DCMAKE_BUILD_TYPE=Debug -DSANITIZE=ON

## Struktur
- src/   Engine
- tests/ Perft- und Unit-Tests

## Regeln
- Nach Änderungen am Zuggenerator müssen alle Perft-Tests bestehen.
- Optimierungen nur mit Messung vorher und nachher.
- Änderungen an Suche oder Bewertung per SPRT testen.