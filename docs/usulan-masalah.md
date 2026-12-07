# Usulan Masalah: Sistem Pengingat dan Pencatatan Piket Kos

## Konteks dan Pengguna
Calon pengguna adalah para penghuni kos atau kontrakan yang tinggal bersama dan sering menghadapi kendala pembagian tugas kebersihan yang tidak adil atau terlupa.

## Masalah dan Cara Saat Ini
Jadwal piket harian (seperti cuci piring, buang sampah, dan bersih-bersih) sering kali hanya disepakati secara lisan atau lewat grup chat, sehingga banyak yang lupa giliran, terjadi salah paham, dan tidak ada catatan transparan mengenai siapa yang sudah atau belum piket.

## Bukti Konteks
Berdasarkan pengamatan dan wawancara dengan anak kos, sering dijumpai tumpukan piring kotor atau sampah meluap yang dibiarkan karena masing-masing penghuni saling mengandalkan atau lupa giliran piket.

## Solusi
Program berbasis terminal menggunakan bahasa C yang mencatat data penghuni, mengatur giliran piket otomatis, mencatat status pengerjaan tugas, serta menampilkan rekapitulasi keadilan dan daftar pelanggaran.

## Rencana Data
Data disimpan dalam array of struct yang memuat informasi penghuni kos (nama, jumlah tugas selesai, jumlah tugas terlewat) serta data tugas piket (jenis pekerjaan, penanggung jawab, tanggal, dan status pengerjaan).

## Sorting dan Searching
- **Sorting:** Mengurutkan daftar penghuni berdasarkan jumlah tugas piket terbanyak yang sudah diselesaikan menggunakan algoritma Bubble Sort agar transparan siapa yang paling rajin.
- **Searching:** Mencari riwayat tugas piket berdasarkan nama penghuni menggunakan Linear Search untuk melihat daftar tugas yang sudah atau belum dikerjakan oleh individu tertentu.

## Batasan
- Data penghuni dan jadwal tugas dibatasi maksimal untuk satu rumah/unit kos (misal: hingga 15–20 orang penghuni).
- Tidak terhubung ke kalender eksternal, notifikasi otomatis sistem operasi, atau fitur pengingat pesan WhatsApp.
