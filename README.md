# Встраиваемые системы — illuxao

Учебные проекты курса ant-lab. Плата для практики: Raspberry Pi Pico W (RP2040).

## Первое занятие

`112-blink` включает светодиод на 250 мс и выключает на 1000 мс. По умолчанию собирается вариант обычной Pico из задания. Для Pico W передайте CMake `-DPICO_BOARD=pico_w`: используется светодиод контроллера CYW43.

Файлы `.github/workflows` подключают официальные проверки 1.1.1–1.1.5. Для передачи результатов в кабинет требуется секрет репозитория `ES_ACCOUNT_SECRET`.

Локально собраны прошивки для Pico и Pico W; tools.log содержит фактические версии инструментов. Запуск на физической плате и зачёт в кабинете пока не подтверждены.

[![3.1.1 Измерение напряжения](https://github.com/illuxao/es-student/actions/workflows/check-3-1-1.yml/badge.svg)](https://github.com/illuxao/es-student/actions/workflows/check-3-1-1.yml)
[![3.1.2 Измерение температуры](https://github.com/illuxao/es-student/actions/workflows/check-3-1-2.yml/badge.svg)](https://github.com/illuxao/es-student/actions/workflows/check-3-1-2.yml)
[![3.1.3 Телеметрия измерений](https://github.com/illuxao/es-student/actions/workflows/check-3-1-3.yml/badge.svg)](https://github.com/illuxao/es-student/actions/workflows/check-3-1-3.yml)
[![3.1.4 Сбор телеметрии](https://github.com/illuxao/es-student/actions/workflows/check-3-1-4.yml/badge.svg)](https://github.com/illuxao/es-student/actions/workflows/check-3-1-4.yml)
[![3.1.5 Исследование RC-цепи](https://github.com/illuxao/es-student/actions/workflows/check-3-1-5.yml/badge.svg)](https://github.com/illuxao/es-student/actions/workflows/check-3-1-5.yml)
[![3.2.1 Индикатор записи](https://github.com/illuxao/es-student/actions/workflows/check-3-2-1.yml/badge.svg)](https://github.com/illuxao/es-student/actions/workflows/check-3-2-1.yml)
[![3.2.2 Захват по таймеру](https://github.com/illuxao/es-student/actions/workflows/check-3-2-2.yml/badge.svg)](https://github.com/illuxao/es-student/actions/workflows/check-3-2-2.yml)
[![3.2.3 Захват блока через DMA](https://github.com/illuxao/es-student/actions/workflows/check-3-2-3.yml/badge.svg)](https://github.com/illuxao/es-student/actions/workflows/check-3-2-3.yml)
[![3.2.4 Поток с двойной буферизацией](https://github.com/illuxao/es-student/actions/workflows/check-3-2-4.yml/badge.svg)](https://github.com/illuxao/es-student/actions/workflows/check-3-2-4.yml)
[![3.2.5 Запись испытательного сигнала](https://github.com/illuxao/es-student/actions/workflows/check-3-2-5.yml/badge.svg)](https://github.com/illuxao/es-student/actions/workflows/check-3-2-5.yml)
[![3.2.6 Сторожевой таймер](https://github.com/illuxao/es-student/actions/workflows/check-3-2-6.yml/badge.svg)](https://github.com/illuxao/es-student/actions/workflows/check-3-2-6.yml)
[![3.2.7 Запись звука](https://github.com/illuxao/es-student/actions/workflows/check-3-2-7.yml/badge.svg)](https://github.com/illuxao/es-student/actions/workflows/check-3-2-7.yml)
[![3.2.7д Запись в 8 бит](https://github.com/illuxao/es-student/actions/workflows/check-3-2-7d.yml/badge.svg)](https://github.com/illuxao/es-student/actions/workflows/check-3-2-7d.yml)
