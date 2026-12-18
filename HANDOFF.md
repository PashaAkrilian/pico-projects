# HANDOFF

Dokumen ini untuk melanjutkan pekerjaan di proyek Pico tanpa perlu riwayat chat.

## Tujuan

Belajar embedded C++ dengan Raspberry Pi Pico (RP2040) lewat proyek bertahap, lalu fokus ke robotika (motor, sensor, kontrol PID, odometri, dan IMU). Neovim di terminal sebagai editor utama.

## Lingkungan

- OS: Ubuntu/Linux, user `pasha`, hostname `dimas`
- Lokasi proyek: `/home/pasha/Documents/pico-projects/`
- Pico SDK: `$HOME/pico/pico-sdk` (`PICO_SDK_PATH` diset di `~/.bashrc`)
- Toolchain: `arm-none-eabi-gcc`, CMake, Ninja
- Board target: `pico` (ganti ke `pico2` jika memakai Pico 2)
- Flash: copy `.uf2` ke `/run/media/pasha/RPI-RP2/`
- Editor: Neovim, dengan `clangd` untuk LSP

## Status saat ini

- `01-blink-led`: selesai, LED berkedip setiap 500 ms.
- `02-pwm-fade`: selesai, LED meredup dan menyala bertahap. Dikonfirmasi pengguna.
- `03-button-interrupt`: build dan flash berhasil. Program mengubah state LED setiap tombol ditekan (GP14 disentuhkan ke GND). Pengguna belum mengkonfirmasi hasil uji tombol, dan sempat mengalami LED tidak berubah.
- Hardware: Pico dilaporkan rusak. Belum diputuskan apakah diganti.

## Keputusan yang sudah dibuat

- Pakai Pico SDK + CMake, bukan MicroPython atau Arduino, untuk latihan C++.
- Tombol memakai kabel jumper dulu (tidak punya push button). Pull-up internal diaktifkan di kode.
- Debounce software 200 ms dengan timestamp `to_ms_since_boot`.
- LED awal harus mati di proyek 03.
- Fokus pengguna sekarang adalah robotika, bukan CV atau proyek lain.

## Masalah yang sudah ditemui

- `/media/$USER` tidak dipakai di sistem ini. Drive terpasang di `/run/media/pasha/`.
- Pico default dengan MicroPython muncul sebagai `2e8a:0005`. Mode BOOTSEL adalah `2e8a:0003`.
- Program tidak terlihat berjalan di terminal, karena memang tidak ada output USB. Verifikasi dilakukan dengan LED atau lewat `lsblk`.

## Langkah berikutnya

1. Konfirmasi hardware: apakah Pico bisa diganti, dan board apa yang dipakai.
2. Uji ulang `03-button-interrupt` setelah hardware siap.
3. Lanjut ke `04-temperature-logger` (ADC internal, USB serial, plot Python) bila dibutuhkan.
4. Mulai roadmap robotika: motor driver TB6612 atau L298N, lalu differential drive.

## Permintaan kepada AI berikutnya

- Gunakan jawaban yang ringkas dan langsung.
- Sediakan langkah per langkah dengan perintah yang bisa dicopy, dan cek hasil setiap langkah.
- Jangan menjalankan program di PC sebagai pengganti flash ke Pico.
- Gunakan path absolut dan jangan membuat file di luar folder proyek tanpa diminta.
- Saat commit, jangan tambahkan baris `Co-Authored-By: Claude`.
