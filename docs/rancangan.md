#Rancangan Program

##1. Flowchart

[Flowchart](https://drive.google.com/file/d/1GO19d2cyd1cpAbNxRaLNwTU7DPmylLja/view?usp=drive_link)

##2. Rancangan Struct Data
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


## 3. Daftar Fugsi

Daftar fungsi dan prosedur utama yang dirancang untuk menjalankan alur sistem jadwal piket kos:

| Nama Fungsi / Prosedur | Parameter | Tipe Kembalian | Deskripsi Tugas |

| :--- | :--- | :--- | :--- |
| `inputDataAwal` | `Penghuni daftarPenghuni[], int *jmlPenghuni, TugasPiket daftarPiket[], int *jmlTugas` | `void` | Meminta input nama penghuni, nomor kamar, serta daftar jenis tugas piket ke dalam array. |
| `hitungRotasiJadwal` | `Penghuni daftarPenghuni[], int jmlPenghuni, TugasPiket daftarPiket[], int jmlTugas, int mingguKe` | `void` | Menentukan penanggung jawab setiap tugas secara otomatis berdasarkan minggu berjalan menggunakan operasi modulo. |
| `tampilkanJadwal` | `TugasPiket daftarPiket[], int jmlTugas, int mingguKe` | `void` | Menampilkan daftar tugas piket yang aktif beserta nama penghuni yang bertugas dan statusnya. |
| `catatStatusPiket` | `TugasPiket daftarPiket[], int jmlTugas, Penghuni daftarPenghuni[], int jmlPenghuni` | `void` | Mengubah status tugas menjadi "Selesai" atau "Terlewat", lalu memperbarui otomatis total rekap pada data penghuni terkait. |
| `tampilkanRekap` | `Penghuni daftarPenghuni[], int jmlPenghuni` | `void` | Menampilkan tabel rekapitulasi jumlah piket yang sudah dikerjakan dan total pelanggaran/terlewat per penghuni. |
| `urutkanRekapPiket` | `Penghuni daftarPenghuni[], int jmlPenghuni` | `void` | **(Sorting)** Mengurutkan daftar penghuni berdasarkan jumlah tugas piket terbanyak yang sudah diselesaikan menggunakan algoritma *Bubble Sort* agar transparan siapa yang paling rajin. |
| `cariRiwayatPenghuni` | `TugasPiket daftarPiket[], int jmlTugas, char namaCari[]` | `void` | **(Searching)** Mencari dan menampilkan riwayat daftar tugas piket (yang sudah maupun belum dikerjakan) berdasarkan nama penghuni tertentu menggunakan algoritma *Linear Search*. |
| `cariIndexPenghuni` | `Penghuni daftarPenghuni[], int jmlPenghuni, char namaCari[]` | `int` | Fungsi pembantu (*helper*) untuk mencari posisi indeks penghuni berdasarkan nama menggunakan *Linear Search* agar update rekap lebih akurat. |