# Laporan - Sistem Pengingat dan Pencatatan Piket Kos

## 1. Analisis Masalah, Bukti Empathize, Solusi, dan Batasan

### Analisis Masalah
Jadwal piket harian (seperti cuci piring, buang sampah, dan bersih-bersih) sering kali hanya disepakati secara lisan atau lewat grup chat, sehingga banyak yang lupa giliran, terjadi salah paham, dan tidak ada catatan transparan mengenai siapa yang sudah atau belum piket.

### Bukti Empathize
Berdasarkan pengamatan dan wawancara dengan anak kos, sering dijumpai tumpukan piring kotor atau sampah meluap yang dibiarkan karena masing-masing penghuni saling mengandalkan atau lupa giliran piket.

### Solusi
Program berbasis terminal menggunakan bahasa C yang mencatat data penghuni, mengatur giliran piket otomatis, mencatat status pengerjaan tugas, serta menampilkan rekapitulasi keadilan dan daftar pelanggaran

### Batasan
- Data penghuni dan jadwal tugas dibatasi maksimal untuk satu rumah/unit kos (misal: hingga 15–20 orang penghuni).
- Tidak terhubung ke kalender eksternal, notifikasi otomatis sistem operasi, atau fitur pengingat pesan WhatsApp.

## 2. Algoritma, Rancangan Data dan Pembagian Fungsi

### Algoritma
Program dimulai dengan meminta input jumlah penghuni dan jumlah jenis tugas piket, lalu menyimpan data tersebut ke dalam array struktur data masing-masing sebelum masuk ke perulangan menu utama. Di dalam menu utama, pengguna diminta memasukkan pilihan menu; apabila input bukan berupa angka, program menampilkan pesan "input tidak valid" lalu kembali ke menu, sedangkan jika berupa angka program akan memprosesnya sesuai pilihan yang dipilih.
Jika memilih menu 1 (Input Data Awal), program meminta pengguna memasukkan nama penghuni beserta nomor kamar, lalu memasukkan jenis tugas piket secara berurutan. 
Jika memilih menu 2 (Tampilkan Jadwal Piket & Rotasi), program meminta input minggu berjalan, lalu menghitung penanggung jawab setiap tugas secara otomatis menggunakan operasi modulus dan menampilkan daftar tugas beserta nama penghuni yang bertugas. 
Jika memilih menu 3 (Catat Status Piket), program menampilkan daftar tugas, meminta pengguna memilih tugas yang ingin diperbarui, lalu mengubah statusnya menjadi "Selesai" atau "Terlewat" sekaligus memperbarui total rekapitulasi pada data penghuni terkait. 
Jika memilih menu 4 (Lihat Rekapitulasi & Sorting), program mengurutkan daftar penghuni dari yang paling rajin berdasarkan jumlah tugas selesai terbanyak menggunakan algoritma Bubble Sort, lalu menampilkan tabel rekapitulasi keaktifan penghuni. 
Terakhir, jika memilih menu 5 (Cari Riwayat Penghuni & Searching), program meminta input nama penghuni yang dicari, melakukan pencarian menggunakan algoritma Linear Search, lalu menampilkan data lengkap beserta riwayat piket penghuni tersebut jika ditemukan, atau menampilkan pesan jika nama tidak terdaftar.


### Rancangan Data

Struktur `TugasPiket` merepresentasikan satu data tugas piket di dalam sistem beserta informasi nama tugas, penanggung jawab, minggu ke berapa, dan status pengerjaan. Kumpulan data ini disimpan dalam array `TugasPiket daftarPiket[MAX_TUGAS]` dengan kapasitas maksimal `MAX_TUGAS` (20).

Sedangkan data penghuni kos direpresentasikan melalui struktur `Penghuni` yang berisi nama penghuni, nomor kamar, rekap tugas selesai, dan jumlah jadwal terlewat. Kumpulan data penghuni ini disimpan dalam array `Penghuni daftarPenghuni[MAX_PENGHUNI]` dengan kapasitas maksimal `MAX_PENGHUNI` (20).

```c
#define MAX_PENGHUNI 20
#define MAX_TUGAS 20
#define MAX_TEKS 80
#define MAX_STATUS 16

typedef struct {
    char namaPenghuni[MAX_TEKS];
    char nomorKamar[MAX_TEKS];
    int jumlahPiketSelesai;     // Rekap total tugas yang dikerjakan 
    int jumlahTerlewat;         // Rekap total jadwal yang terlewat 
} Penghuni;

typedef struct {
    char namaTugas[MAX_TEKS];       // Contoh: Cuci Piring, Buang Sampah 
    char penanggungJawab[MAX_TEKS]; // Nama penghuni yang bertugas 
    int mingguKe;                   // Untuk perhitungan rotasi otomatis 
    char status[MAX_STATUS];        // "Selesai", "Belum", atau "Terlewat" 
} TugasPiket;
```

### Pembagian Fungsi

| Nama Fungsi / Prosedur | Parameter | Tipe Kembalian | Deskripsi Tugas |
| :--- | :--- | :--- | :--- |
| `inputDataAwal` | `Penghuni daftarPenghuni[], int *jmlPenghuni, TugasPiket daftarPiket[], int *jmlTugas` | `void` | Meminta input nama penghuni, nomor kamar, serta daftar jenis tugas piket ke dalam array. |
| `hitungRotasiJadwal` | `Penghuni daftarPenghuni[], int jmlPenghuni, TugasPiket daftarPiket[], int jmlTugas, int mingguKe` | `void` | Menentukan penanggung jawab setiap tugas secara otomatis berdasarkan minggu berjalan menggunakan operasi modulo. |
| `tampilkanJadwal` | `TugasPiket daftarPiket[], int jmlTugas, int mingguKe` | `void` | Menampilkan daftar tugas piket yang aktif beserta nama penghuni yang bertugas dan statusnya. |
| `catatStatusPiket` | `TugasPiket daftarPiket[], int jmlTugas, Penghuni daftarPenghuni[], int jmlPenghuni` | `void` | Mengubah status tugas menjadi "Selesai" atau "Terlewat", lalu memperbarui otomatis total rekap pada data penghuni terkait. |
| `tampilkanRekap` | `Penghuni daftarPenghuni[], int jmlPenghuni` | `void` | Menampilkan tabel rekapitulasi jumlah piket yang sudah dikerjakan dan total pelanggaran/terlewat per penghuni. |
| `urutkanRekapPiket` | `Penghuni daftarPenghuni[], int jmlPenghuni` | `void` | **(Sorting)** Mengurutkan daftar penghuni berdasarkan jumlah tugas piket terbanyak yang sudah diselesaikan menggunakan algoritma *Bubble Sort*. |
| `cariRiwayatPenghuni` | `Penghuni daftarPenghuni[], int jmlPenghuni, char namaCari[]` | `void` | **(Searching)** Mencari dan menampilkan riwayat daftar tugas piket berdasarkan nama penghuni tertentu menggunakan algoritma *Linear Search*. |
| `cariIndexPenghuni` | `Penghuni daftarPenghuni[], int jmlPenghuni, char namaCari[]` | `int` | Fungsi pembantu (*helper*) untuk mencari posisi indeks penghuni berdasarkan nama menggunakan *Linear Search* agar update rekap lebih akurat. Mengembalikan -1 jika nama tidak ditemukan. |

