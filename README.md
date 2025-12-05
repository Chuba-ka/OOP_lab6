# OOP_lab6

# Balagur Fate 3 — Редактор подземелий

## Сборка и запуск программы

```bash
cd build
rm -rf *
cmake ..
cmake --build .
./bin/BalagurFate3_Editor

cd build
rm -rf *
cmake .. -DENABLE_TESTS=ON
cmake --build .
ctest --output-on-failure