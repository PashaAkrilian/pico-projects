# Pico Projects

Kumpulan proyek latihan untuk Raspberry Pi Pico (RP2040), menggunakan Pico SDK dan C++. Tujuannya belajar embedded C++ bertahap, lalu mengarah ke robotika.

## Prasyarat

- Ubuntu/Linux
- `git`, `cmake` (>= 3.13), `ninja-build`, `build-essential`
- `gcc-arm-none-eabi`, `libnewlib-arm-none-eabi`, `libstdc++-arm-none-eabi-newlib`
- Pico SDK di `~/pico/pico-sdk` dengan submodule, dan `PICO_SDK_PATH` diset di `~/.bashrc`

```bash
export PICO_SDK_PATH=$HOME/pico/pico-sdk
```

## Daftar proyek

| No | Folder | Isi | Status |
|----|--------|-----|--------|
| 01 | `01-blink-led` | Blink LED onboard | Selesai |
| 02 | `02-pwm-fade` | Fading LED dengan PWM hardware | Selesai |
| 03 | `03-button-interrupt` | Tombol dengan interrupt dan debounce, pakai kabel jumper GP14 ke GND | Build dan flash sukses, hasil uji belum dikonfirmasi |

## Cara build

Setiap proyek punya struktur yang sama:

```
NN-nama-proyek/
├── CMakeLists.txt
├── pico_sdk_import.cmake
└── src/main.cpp
```

```bash
cd NN-nama-proyek
cmake -B build -DPICO_BOARD=pico -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
cmake --build build -j$(nproc)
```

Board default adalah `pico`. Untuk Pico 2 gunakan `-DPICO_BOARD=pico2`.

## Cara flash

1. Masuk mode BOOTSEL. Bisa dengan menahan tombol BOOTSEL saat memasang USB, atau dari firmware MicroPython dengan `mpremote bootloader`.
2. Pastikan drive `RPI-RP2` muncul di `/run/media/pasha/RPI-RP2` (cek dengan `lsblk`).
3. Salin file UF2:

```bash
cp build/NAMA_PROYEK.uf2 /run/media/pasha/RPI-RP2/
```

Setelah disalin, Pico reboot otomatis dan langsung menjalankan program.

## Catatan

- Program tidak berjalan dari terminal PC. Kode berjalan di Pico.
- Board dalam kondisi rusak per laporan terakhir. Ganti dengan Pico 2 atau XIAO RP2040 bila perlu, lalu sesuaikan `PICO_BOARD` dan wiring.
- Jalur robotika yang direncanakan: motor driver, differential drive, ultrasonik, line follower PID, odometri encoder, sensor fusion IMU, dan robot seimbang.
