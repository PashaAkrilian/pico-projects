# Pico Projects

Kumpulan 10 proyek latihan untuk Raspberry Pi Pico (RP2040), menggunakan Pico SDK dan C++. Tujuannya belajar embedded C++ bertahap sebelum masuk ke tahap robotika.

## Prasyarat

- Ubuntu/Linux
- `git`, `cmake` (>= 3.13), `ninja-build`, `build-essential`
- `gcc-arm-none-eabi`, `libnewlib-arm-none-eabi`, `libstdc++-arm-none-eabi-newlib`
- `picocom` atau `screen` untuk monitor USB serial (`/dev/ttyACM0`)
- Pico SDK di `~/pico/pico-sdk` dengan submodule, dan `PICO_SDK_PATH` diset di `~/.bashrc`

```bash
export PICO_SDK_PATH=$HOME/pico/pico-sdk
```

## Daftar proyek

| No | Folder | Target UF2 | Isi | Status |
|----|--------|------------|-----|--------|
| 01 | `01-blink-led` | `blink_led.uf2` | Blink LED onboard (GP25) tiap 500 ms | Selesai, UF2 ter-build |
| 02 | `02-pwm-fade` | `pwm_fade.uf2` | Fading LED dengan PWM hardware | Selesai, UF2 ter-build |
| 03 | `03-button-interrupt` | `button_interrupt.uf2` | Toggle LED via GPIO interrupt GP14 + debounce 200 ms (+ simulasi host `sim/sim_interrupt.cpp`) | Selesai, UF2 ter-build |
| 04 | `04-temperature-logger` | `temperature_logger.uf2` | Pembacaan suhu ADC internal (ch 4) ke USB serial tiap 2 detik | Selesai, UF2 ter-build |
| 05 | `05-usb-cli-control` | `usb_cli_control.uf2` | CLI interaktif via USB serial (`LED ON/OFF`, `TEMP`, `INFO`, `HELP`) | Selesai, UF2 ter-build |
| 06 | `06-temp-alert-avg` | `temp_alert_avg.uf2` | Moving average 32 sampel suhu ADC + alert LED >= 32 °C | Selesai, UF2 ter-build |
| 07 | `07-watchdog-logger` | `watchdog_logger.uf2` | Watchdog timer 4000 ms, deteksi reboot watchdog, simulasi hang (`H` / auto tick 8) | Selesai, UF2 ter-build |
| 08 | `08-flash-storage` | `flash_storage.uf2` | Penyimpanan log `boot_count`, `seq`, dan suhu ke flash onboard (4 sektor terakhir) | Selesai, UF2 ter-build |
| 09 | `09-pio-experiment` | `pio_experiment.uf2` | Blink LED via state machine PIO (`pio0`, `src/blink.pio`) dengan delay dari TX FIFO | Selesai, UF2 ter-build |
| 10 | `10-multicore-tasks` | `multicore_tasks.uf2` | Dual-core RP2040: Core 0 baca suhu & kirim perintah FIFO, Core 1 atur pola kedip LED | Selesai, UF2 ter-build |

## Cara build

Struktur standar tiap proyek:

```
NN-nama-proyek/
├── CMakeLists.txt
├── pico_sdk_import.cmake
└── src/main.cpp
```

Catatan tambahan struktur:
- `03-button-interrupt/sim/sim_interrupt.cpp`: simulasi logika interrupt & debounce di PC (kompilasi opsional dengan `g++ -std=c++17 sim/sim_interrupt.cpp -o sim/sim_interrupt`, binary lokal di-ignore oleh Git).
- `09-pio-experiment/src/blink.pio`: program assembly PIO yang otomatis di-generate header-nya oleh CMake (`pico_generate_pio_header`).

Build dengan CMake + Ninja:

```bash
cd NN-nama-proyek
cmake -B build -G Ninja -DPICO_BOARD=pico -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
cmake --build build -j$(nproc)
```

Board default adalah `pico`. Untuk Pico 2 gunakan `-DPICO_BOARD=pico2`.

## Cara flash (Mode BOOTSEL)

> **Catatan `picotool`:** `picotool` bawaan hasil build CMake (`build/_deps/picotool-build/picotool`, v2.3.1) terkompilasi **tanpa dukungan USB** (*compiled without USB support*), sehingga perintah seperti `picotool load` / `picotool reboot` via USB tidak tersedia. Gunakan alur BOOTSEL manual di bawah ini.

1. Masuk mode BOOTSEL: tahan tombol `BOOTSEL` saat mencolokkan kabel USB Pico ke PC (perangkat muncul sebagai `2e8a:0003`).
2. Pastikan drive `RPI-RP2` ter-mount di `/run/media/pasha/RPI-RP2` (cek dengan `lsblk`).
3. Salin file `.uf2`:

```bash
cp build/<nama_target>.uf2 /run/media/pasha/RPI-RP2/
```

Setelah disalin, drive `RPI-RP2` otomatis unmount, Pico reboot, dan langsung menjalankan firmware.

## Monitoring USB Serial (`/dev/ttyACM0`)

Proyek `04` sampai `10` mengaktifkan `pico_enable_stdio_usb(..., 1)` (UART dimatikan). Setelah flash dan reboot dari mode BOOTSEL, Pico akan muncul sebagai perangkat USB CDC di `/dev/ttyACM0`.

Cek perangkat dan buka monitor serial:

```bash
ls -l /dev/ttyACM*
picocom -b 115200 /dev/ttyACM0
```

Alternatif dengan `screen`:

```bash
screen /dev/ttyACM0 115200
```

- Keluar dari `picocom`: `Ctrl+A` lalu `Ctrl+X`.
- Keluar dari `screen`: `Ctrl+A` lalu `K`, kemudian `Y`.
- Pada proyek `05-usb-cli-control`, ketik perintah seperti `HELP`, `LED ON`, `LED OFF`, `TEMP`, `INFO` lalu Enter.
- Pada proyek `07-watchdog-logger`, tekan `H` untuk memicu hang manual atau tunggu auto-test pada `tick=8`.

## Catatan

- Firmware berjalan langsung di RP2040, bukan di terminal PC.
- Jalur lanjutan robotika: motor driver (TB6612/L298N), differential drive, sensor ultrasonik, line follower PID, odometri encoder, sensor fusion IMU, dan robot seimbang.
