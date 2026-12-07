## Pengujian

### 1. Tabel Kasus Uji

| No. | Skenario / Input | Hasil Diharapkan | Hasil Aktual | Status | Catatan |
| :--- | :--- | :--- | :--- | :--- | :--- |
| 1 | *Alur normal dengan masukan valid*: Pilih menu 1 (Input data), masukkan nama penghuni: "Budi", jenis tugas: "Cuci Piring". | Data penghuni dan jenis tugas berhasil tersimpan ke dalam sistem. | Menampilkan Data penghuni berhasil ditambahkan! [Nama: Budi \| Tugas: Cuci Piring]. | Berhasil | Data berhasil masuk ke dalam array/struktur data program. |
| 2 | *Kondisi belum ada data*: Atur jumlah data penghuni = 0, lalu pilih menu 2 (Tampilkan Jadwal Piket). | Program tidak error dan menampilkan pesan bahwa belum ada data piket yang tersimpan. | Menampilkan Belum ada data penghuni atau jadwal piket yang tersedia. | Berhasil | Mencegah program *crash* atau *segmentation fault* saat data kosong. |
| 3 | *Fitur rotasi/penjadwalan otomatis*: Pilih menu 3 (Jadwal Giliran Otomatis) untuk menguji rotasi penghuni berdasarkan urutan. | Sistem menampilkan giliran piket secara berurutan dan bergantian sesuai daftar penghuni. | Menampilkan Jadwal Piket Hari Ini: Budi (Cuci Piring) - Giliran berikutnya: Ani. | Berhasil | Logika perulangan atau modulus berjalan sesuai perhitungan rotasi. |
| 4 | *Pencatatan status tugas*: Pilih menu 4 (Ubah Status), masukkan nomor urut piket, lalu ubah status menjadi "Sudah Dikerjakan". | Status tugas berhasil diperbarui dan terekam dalam sistem rekap. | Menampilkan Status tugas berhasil diperbarui menjadi: Sudah Dikerjakan! | Berhasil | Status berubah dari belum menjadi sudah dikerjakan. |
| 5 | *Rekap keadilan piket*: Pilih menu 5 (Rekapitulasi), menghitung total piket yang sudah dikerjakan per penghuni. | Menampilkan jumlah total piket yang telah diselesaikan oleh masing-masing penghuni secara adil. | Menampilkan Rekap Piket: Budi = 3 tugas selesai, Ani = 2 tugas selesai. | Berhasil | Perhitungan akumulasi menggunakan fungsi atau perulangan terakumulasi. |