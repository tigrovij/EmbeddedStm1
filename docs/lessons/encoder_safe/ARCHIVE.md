# Архів сейфу STM32F411

Повний знімок застосунку перед очищенням main, початковий коміт a56533b.
Збережено App, Bsp, згенерований Core, конфігурацію CubeMX, CMake,
документацію, схему та host-тести. Старі сторонні вправи з Core винесені
окремо до ../legacy_exercises/. Цей архів не входить до кореневої збірки.

## Запуск перевірок

У терміналі з Arm GNU Toolchain, CMake, Ninja і native GCC у PATH:

```powershell
cd docs/lessons/encoder_safe
cmake --preset Debug
cmake --build --preset Debug
./tests/melody/run.ps1
./tests/buzzer/run.ps1
./tests/display/run.ps1
./tests/encoder_input/run.ps1
./tests/safe/run.ps1
./tests/safe_app/run.ps1
```

Архів використовує vendor-файли з кореневого Drivers/ через адаптовані
шляхи в cmake/stm32cubemx/CMakeLists.txt. Решта збережених файлів —
копії початкового стану. README.md містить оригінальний опис сейфу.
Початковий стан також доступний у Git за комітом a56533b.
