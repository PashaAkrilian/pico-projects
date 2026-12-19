# HANDOFF

Dokumen ini untuk melanjutkan pekerjaan di proyek Pico tanpa perlu riwayat chat.

## Tujuan

Belajar embedded C++ dengan Raspberry Pi Pico (RP2040) lewat 10 proyek bertahap, lalu fokus ke robotika (motor, sensor, kontrol PID, odometri, dan IMU). Neovim di terminal sebagai editor utama.

## Lingkungan

- OS: Ubuntu/Linux, user `pasha`, hostname `dimas`
- Lokasi proyek: `/home/pasha/Documents/pico-projects/`
- Remote GitHub: `https://github.com/PashaAkrilian/pico-projects.git` (branch `main`)
- Pico SDK: `$HOME/pico/pico-sdk` (`PICO_SDK_PATH` diset di `~/.bashrc`)
- Toolchain: `arm-none-eabi-gcc`, CMake, Ninja
- Board target: `pico` (ganti ke `pico2` jika memakai Pico 2)
- Flash: mode BOOTSEL -> copy `.uf2` ke `/run/media/pasha/RPI-RP2/`
- Monitor USB serial (proyek 04–10): `/dev/ttyACM0` @ 115200 baud (`picocom -b 115200 /dev/ttyACM0` atau `screen /dev/ttyACM0 115200`)
- Editor: Neovim, dengan `clangd` untuk LSP

## Status saat ini

Seluruh 10 proyek dasar (`01`–`10`) sudah selesai ditulis, dirapikan, dan berhasil di-build menghasilkan `.uf2`:

- `01-blink-led`: selesai, blink LED GP25 tiap 500 ms.
- `02-pwm-fade`: selesai, fading LED via PWM hardware.
- `03-button-interrupt`: selesai di-build (`GP14` pull-up internal, debounce 200 ms) + simulasi host di `sim/sim_interrupt.cpp` (binary `sim_interrupt` di-untrack & masuk `.gitignore`).
- `04-temperature-logger`: selesai di-build, membaca ADC internal ch 4 ke USB serial tiap 2 detik.
- `05-usb-cli-control`: selesai di-build, CLI USB serial (`LED ON`, `LED OFF`, `TEMP`, `INFO`, `HELP`).
- `06-temp-alert-avg`: selesai di-build, moving average 32 sampel suhu ADC + LED alert >= 32.0 °C.
- `07-watchdog-logger`: selesai di-build, watchdog timer 4000 ms, deteksi `watchdog_caused_reboot()`, dan simulasi hang (`H` / auto-test di `tick=8`).
- `08-flash-storage`: selesai di-build, simpan `boot_count`, `seq`, `raw_adc`, dan `temp_c` secara rotasi di 4 sektor terakhir flash onboard.
- `09-pio-experiment`: selesai di-build, state machine PIO (`pio0`, `src/blink.pio`) mengendalikan kedip LED lewat TX FIFO.
- `10-multicore-tasks`: selesai di-build, Core 0 membaca suhu ADC & mengirim mode (`FAST`/`SLOW`) via multicore FIFO ke Core 1 untuk mengatur kecepatan kedip LED.

## Keputusan yang sudah dibuat

- Pakai Pico SDK + CMake + Ninja, bukan MicroPython atau Arduino, untuk latihan C++.
- Proyek `04`–`10` menggunakan USB CDC stdio (`pico_enable_stdio_usb(..., 1)`, UART dinonaktifkan) sehingga komunikasi log/CLI dilakukan lewat `/dev/ttyACM0`.
- Flashing tetap memakai alur manual BOOTSEL (`cp build/<target>.uf2 /run/media/pasha/RPI-RP2/`), bukan `picotool load`.
- Semua artefak build (`build/`, `*.uf2`, `*.elf`, `*.bin`, `*.hex`, `*.map`, `*.csv`, `*.dis`, `*.o`, `compile_commands.json`, `.cache/`) dan binary simulasi lokal (`03-button-interrupt/sim/sim_interrupt`) di-ignore di `.gitignore` agar repo hanya berisi source, CMake, PIO, dan dokumentasi.
- Fokus pengguna setelah fondasi 01–10 adalah robotika, bukan CV atau proyek lain.

## Masalah yang sudah ditemui

- `/media/$USER` tidak dipakai di sistem ini; drive BOOTSEL ter-mount di `/run/media/pasha/RPI-RP2/`.
- `picotool` yang dibangun otomatis oleh CMake (`build/_deps/picotool-build/picotool`, v2.3.1) terkompilasi **tanpa dukungan USB** (*This version of picotool was compiled without USB support*), sehingga tidak bisa dipakai untuk `load` atau `reboot` board lewat USB. Solusi: selalu masuk mode BOOTSEL secara manual lalu salin `.uf2`.
- Setelah flash proyek `04`–`10`, output serial muncul di `/dev/ttyACM0` setelah Pico reboot (tunggu 1–3 detik sebelum membuka `picocom`/`screen` jika perlu).
- Pico dengan MicroPython muncul sebagai `2e8a:0005`; mode BOOTSEL adalah `2e8a:0003`.

## Langkah berikutnya

1. Uji hardware langsung (flash via BOOTSEL + pantau `/dev/ttyACM0`) pada board Pico aktif untuk proyek yang belum diverifikasi di perangkat fisik (khususnya `03` dan `06`–`10`).
2. Mulai proyek robotika tahap awal (`11-...`): kontrol motor driver TB6612FNG atau L298N dengan PWM + GPIO arah, lalu differential drive.
3. Lanjutkan roadmap robotika: sensor ultrasonik, line follower PID, odometri encoder, sensor fusion IMU, dan robot seimbang.

## Permintaan kepada AI berikutnya

- Gunakan jawaban yang ringkas dan langsung.
- Sediakan langkah per langkah dengan perintah yang bisa dicopy, dan cek hasil setiap langkah.
- Jangan menjalankan program di PC sebagai pengganti flash ke Pico.
- Gunakan path absolut dan jangan membuat file di luar folder proyek tanpa diminta.
- Saat commit, jangan tambahkan baris `Co-Authored-By: Claude`.
