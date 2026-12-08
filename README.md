# Sistem Pengingat dan Pencatatan Piket Kos

**Tugas Akhir Mata Kuliah Algoritma dan Pemrograman Dasar**

- **Nama:** Yuki Detta Sabina
- **Kelas:** MKB 1A
- **Program Studi:** Mekatronika dan Kecerdasan Buatan

## Ringkasan Masalah, Calon Pengguna, Solusi, dan Batasan
Aplikasi ini ditujukan bagi anak kos atau penghuni kontrakan bersama serta ketua kamar/koordinator kos yang berbagi fasilitas umum, yang selama ini menghadapi masalah pembagian tugas piket (cuci piring, buang sampah, membersihkan kamar mandi, mengepel) hanya disepakati secara lisan atau di chat grup tanpa jadwal rotasi jelas dan catatan transparansi, sehingga memicu lupa giliran, rasa tidak adil karena merasa selalu bekerja sendiri, penumpukan cucian/sampah, serta hubungan antarpenghuni yang merenggang. Sebagai solusinya, dibuat program berbasis teks di terminal menggunakan bahasa C yang menyimpan data penghuni (nama, nomorKamar, jumlahSelesai, jumlahTerlewat) dan data tugas piket (namaTugas, status) ke dalam array of struct berkapasitas maksimal 50 data per jenisnya, lalu mengolahnya untuk menampilkan jadwal dengan rotasi otomatis berbasis modulus (i + mingguKe - 1) % jmlPenghuni, mencatat status piket (Selesai atau Terlewat) sekaligus memperbarui rekap penghuni, mengurutkan daftar penghuni secara menurun berdasarkan jumlah selesai menggunakan Bubble Sort, serta mencari riwayat penghuni berdasarkan nama menggunakan Linear Search. Program ini memiliki batasan berupa antarmuka berbasis teks di terminal tanpa notifikasi otomatis atau aplikasi mobile, penyimpanan data bersifat sementara di memori selama program berjalan tanpa penyimpanan file eksternal/database maupun fitur multi-pengguna daring, serta kapasitas data yang dibatasi maksimal 50 penghuni dan 50 tugas sesuai cakupan mata kuliah Algoritma dan Pemrograman.

## Daftar Fitur dan Pemetaan Konsep

### 1. Daftar Fungsi
1. **Input Data Awal Penghuni dan Tugas Piket:** Memasukkan jumlah penghuni, nama lengkap, nomor kamar, serta jumlah dan nama jenis tugas piket dengan inisialisasi awal jumlah selesai 0, jumlah terlewat 0, dan status tugas "Belum"
2. **Penjadwalan dan Rotasi Piket Otomatis:** Menampilkan jadwal tugas piket pada minggu tertentu beserta penanggung jawabnya secara bergantian menggunakan operasi modulus.
3. **Pencatatan Status Piket dan Rekap Poin:** Memperbarui status tugas pada minggu berjalan menjadi "Selesai" atau "Terlewat" dan otomatis menambah jumlah selesai atau terlewat penghuni terkait.
4. **Rekapitulasi dan Pengurutan Penghuni (Bubble Sort):** Menampilkan rekap jumlah tugas selesai dan terlewat seluruh penghuni yang diurutkan secara menurun (descending) berdasarkan jumlah tugas selesai.
5. **Pencarian Riwayat Penghuni (Linear Search):** Mencari data dan rekapitulasi piket berdasarkan nama penghuni tanpa membedakan huruf kapital dan huruf kecil.


### 2. Pemetaan Konsep

**Struktur Folder Repositori**

```
├── docs/
│   ├── image/
│   │   └── image.png
│   ├── catatan-proses.md
│   ├── laporan.md
│   ├── penggunaan-ai.md
│   ├── pengujian.md
│   ├── rancangan.md
│   └── usulan-masalah.md
├── src/
│   └── main.c
└── README.md
```
#### Pemetaan Lokasi

Seluruh kode program berada pada berkas `src/main.c` dengan pembagian blok/fungsi sebagai berikut:

| Konsep | Komponen / Fungsi | Lokasi di `src/main.c` | Keterangan |
| :--- | :--- | :--- | :--- |
| ***Array of Struct*** | `typedef struct { ... } Penghuni;`, `typedef struct { ... } TugasPiket;`, `Penghuni daftarPenghuni[MAX_PENGHUNI];`, dan `TugasPiket daftarTugas[MAX_TUGAS];` | Baris 10–23 (`struct`), Baris 45–46 (`main()`) | Menyimpan data penghuni (nama, kamar, jumlah selesai/terlewat) dan jenis tugas piket beserta statusnya |
| **Fungsi** | `clearBuffer()`, `samaCaseInsensitive()`, dan `main()` | Baris 26–42 (fungsi bantu), Baris 44–291 (`main()`) | Memisahkan pembersihan *buffer* input dan perbandingan string *case-insensitive* dari alur menu utama |
| ***Rotasi Modulus*** | Rumus `(i + mingguKe - 1) % jmlPenghuni` di dalam `switch (2)` dan `switch (3)` | Baris 133–139 (Menu 2), Baris 158–178 (Menu 3) | Menentukan penanggung jawab tiap tugas secara bergantian berdasarkan minggu ke-berapa |
| ***Sorting*** | *Bubble Sort* pada array `salinanPenghuni` di dalam `switch (4)` | Baris 204–245 (Menu 4) | Mengurutkan penghuni secara menurun (*descending*) berdasarkan `jumlahSelesai` tanpa mengubah urutan asli rotasi |
| ***Searching*** | `samaCaseInsensitive()` dan *Linear Search* pada `daftarPenghuni` di dalam `switch (5)` | Baris 31–42 (`samaCaseInsensitive()`), Baris 247–281 (Menu 5) | Mencari data dan riwayat tugas penghuni berdasarkan nama secara berurutan tanpa membedakan huruf besar/kecil |

## Compiler/Lingkungan Pengujian, Perintah Kompilasi, Cara Menjalankan, dan Contoh Penggunaan

### Compiler/Lingkungan Pengujian
Program dikembangkan dan diuji pada lingkungan terminal berbasis bahasa C (menggunakan *compiler* GCC / MinGW, misalnya di Visual Studio Code).

### Perintah Kompilasi dan Cara Mnejalankan
1. Buka terminal dan arahkan ke direktori utama repositori (`tugas-akhir-alprog-c-yuki`).
2. Kompilasi kode sumber menggunakan *compiler* GCC:

```bash
gcc -Wall -Wextra src/main.c -o main
```

### Contoh Penggunaan
=========================================
  SYSTEM JADWAL PIKET KOSAN & PENCATATAN
=========================================
1. Input Data Awal (Penghuni & Tugas)
2. Tampilkan Jadwal Piket & Rotasi
3. Catat Status Piket
4. Lihat Rekapitulasi & Sorting (Bubble Sort)
5. Cari Riwayat Penghuni (Linear Search)
6. Keluar
Pilih menu (1-6): 
1

--- MENU 1: INPUT DATA AWAL ---
Masukkan jumlah penghuni kos: 4

Data Penghuni ke-1:
  Nama Lengkap  : yuki
  Nomor Kamar   : 1

Data Penghuni ke-2:
  Nama Lengkap  : citra
  Nomor Kamar   : 2

Data Penghuni ke-3:
  Nama Lengkap  : zauja
  Nomor Kamar   : 3

Data Penghuni ke-4:
  Nama Lengkap  : indah
  Nomor Kamar   : 5

Masukkan jumlah jenis tugas piket: 4
Nama Tugas ke-1 (cth: Menyapu, Cuci Piring): membuang sampah
Nama Tugas ke-2 (cth: Menyapu, Cuci Piring): mengembok paar
Nama Tugas ke-3 (cth: Menyapu, Cuci Piring): membersihkan rak sepatu
Nama Tugas ke-4 (cth: Menyapu, Cuci Piring): mencuci piring

[Sukses] Data awal berhasil disimpan!

=========================================
  SYSTEM JADWAL PIKET KOSAN & PENCATATAN
=========================================
1. Input Data Awal (Penghuni & Tugas)
2. Tampilkan Jadwal Piket & Rotasi
3. Catat Status Piket
4. Lihat Rekapitulasi & Sorting (Bubble Sort)
5. Cari Riwayat Penghuni (Linear Search)
6. Keluar
Pilih menu (1-6): 2


--- MENU 2: JADWAL PIKET & ROTASI OTOMATIS ---
Masukkan minggu ke-berapa saat ini: 1

=== JADWAL PIKET MINGGU KE-1 ===
--------------------------------------------------
No.      Nama Tugas              Penanggung Jawab
--------------------------------------------------
1.       membuang sampah      -> yuki (Kmr 1)
2.       mengembok paar       -> citra (Kmr 2)
3.       membersihkan rak sepatu -> zauja (Kmr 3)
4.       mencuci piring       -> indah (Kmr 5)
--------------------------------------------------

=========================================
  SYSTEM JADWAL PIKET KOSAN & PENCATATAN
=========================================
1. Input Data Awal (Penghuni & Tugas)
2. Tampilkan Jadwal Piket & Rotasi
3. Catat Status Piket
4. Lihat Rekapitulasi & Sorting (Bubble Sort)
5. Cari Riwayat Penghuni (Linear Search)
6. Keluar
Pilih menu (1-6): 3


--- MENU 3: CATAT STATUS PIKET ---
Masukkan minggu berjalan saat ini: 1

Daftar Tugas & Penanggung Jawab:
1. membuang sampah (Petugas: yuki) [Status: Belum]
2. mengembok paar (Petugas: citra) [Status: Belum]
3. membersihkan rak sepatu (Petugas: zauja) [Status: Belum]
4. mencuci piring (Petugas: indah) [Status: Belum]
Pilih nomor tugas yang ingin diperbarui (1-4): 4
Pilih Status Baru:
1. Selesai
2. Terlewat
Masukkan pilihan (1/2): 1
[Sukses] Status diperbarui menjadi 'Selesai'. Rekap poin bertambah!

=========================================
  SYSTEM JADWAL PIKET KOSAN & PENCATATAN
=========================================
1. Input Data Awal (Penghuni & Tugas)
2. Tampilkan Jadwal Piket & Rotasi
3. Catat Status Piket
4. Lihat Rekapitulasi & Sorting (Bubble Sort)
5. Cari Riwayat Penghuni (Linear Search)
6. Keluar
Pilih menu (1-6): 4

--- MENU 4: REKAPITULASI & SORTING (BUBBLE SORT) ---
Daftar Penghuni Diurutkan dari yang Paling Rajin:
------------------------------------------------------------
No.      Nama            Kamar   Selesai         Terlewat
------------------------------------------------------------
1.       yuki            1               0               0
2.       citra           2               0               0
3.       zauja           3               0               0
4.       indah           4               0               0
------------------------------------------------------------

=========================================
  SYSTEM JADWAL PIKET KOSAN & PENCATATAN
=========================================
1. Input Data Awal (Penghuni & Tugas)
2. Tampilkan Jadwal Piket & Rotasi
3. Catat Status Piket
4. Lihat Rekapitulasi & Sorting (Bubble Sort)
5. Cari Riwayat Penghuni (Linear Search)
6. Keluar
Pilih menu (1-6): 5

--- MENU 5: CARI RIWAYAT PENGHUNI (LINEAR SEARCH) ---
Masukkan nama penghuni yang ingin dicari: yuki

[Ditemukan] Data Penghuni:
  Nama          : yuki
  Nomor Kamar   : 1
  Tugas Selesai : 0 kali
  Tugas Terlewat: 0 kali

=========================================
  SYSTEM JADWAL PIKET KOSAN & PENCATATAN
=========================================
1. Input Data Awal (Penghuni & Tugas)
2. Tampilkan Jadwal Piket & Rotasi
3. Catat Status Piket
4. Lihat Rekapitulasi & Sorting (Bubble Sort)
5. Cari Riwayat Penghuni (Linear Search)
6. Keluar
Pilih menu (1-6): 6

Terima kasih telah menggunakan program ini. Keluar program...
'''
## Link Vidio
link youtube: (https://youtu.be/_NDBYAz4kRg?si=zOrVpq4JN0gY_JPA)

## Keterbatasan Program
- **Penyimpanan Data Sementara (Volatile Memory):** Seluruh data penghuni, daftar tugas, dan riwayat piket hanya disimpan di dalam array pada memori (RAM) selama program berjalan, sehingga data akan hilang saat program ditutup karena belum menggunakan penyimpanan file eksternal (.txt/.csv) maupun basis data (database).
- **Tidak Ada Notifikasi Otomatis:** Program belum terintegrasi dengan sistem pengingat atau notifikasi otomatis (seperti pesan WhatsApp, kalender, atau alarm) untuk mengingatkan penghuni saat giliran piketnya tiba.
- **Kapasitas Array Tetap:** Jumlah maksimal data yang dapat ditampung dibatasi secara statis hingga 50 penghuni (MAX_PENGHUNI) dan 50 jenis tugas (MAX_TUGAS).
- **Pencarian Nama Harus Persis (Exact Match):** Fitur pencarian (Linear Search) mencocokkan keseluruhan nama penghuni secara utuh (meski sudah mengabaikan huruf besar/kecil), sehingga belum mendukung pencarian berdasarkan potongan nama (substring) maupun nomor kamar.

## Sumber Pustaka
- *Tipe Data Struct Pada C:* Petani Kode - Belajar Bahasa C: Fungsi (https://www.petanikode.com/c-struct/)
- *Cara Membaca dan Menulis File di C:* Petani Kode - Belajar Membaca dan Menulis File di C: (https://www.petanikode.com/c-file/)
- *Memahami Perulangan di C:* Petani Kode - Beljar Bahasa C: Looping (https://www.petanikode.com/c-perulangan/#)
- *Deklarasi Function Prototype:* Coddy Tech - Prototipe Fungsi (https://coddy.tech/learn/id/c/fundamentals/function_prototypes)
- *String dan Array di C:* Coddy Tech - String dan Array(https://coddy.tech/landing/id/courses/strings_and_arrays_in_c)

