#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_PENGHUNI 50
#define MAX_TUGAS 50

// Struktur Data untuk Penghuni
typedef struct
{
    char nama[50];
    char nomorKamar[10];
    int jumlahSelesai;
    int jumlahTerlewat;
} Penghuni;

// Struktur Data untuk Tugas Piket
typedef struct
{
    char namaTugas[50];
    char status[20]; // "Belum", "Selesai", "Terlewat"
} TugasPiket;

// Fungsi untuk membersihkan buffer input (mengatasi newline sisa scanf)
void clearBuffer()
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;
}

int main()
{
    Penghuni daftarPenghuni[MAX_PENGHUNI];
    TugasPiket daftarTugas[MAX_TUGAS];
    int jmlPenghuni = 0;
    int jmlTugas = 0;
    int pilihan;

    do
    {
        printf("\n=========================================\n");
        printf("  SYSTEM JADWAL PIKET KOSAN & PENCATATAN\n");
        printf("=========================================\n");
        printf("1. Input Data Awal (Penghuni & Tugas)\n");
        printf("2. Tampilkan Jadwal Piket & Rotasi\n");
        printf("3. Catat Status Piket\n");
        printf("4. Lihat Rekapitulasi & Sorting (Bubble Sort)\n");
        printf("5. Cari Riwayat Penghuni (Linear Search)\n");
        printf("6. Keluar\n");
        printf("Pilih menu (1-6): ");

        // Validasi input pilihan menu agar harus berupa angka
        if (scanf("%d", &pilihan) != 1)
        {
            printf("\n[Error] Input tidak valid! Harap masukkan angka.\n");
            clearBuffer();
            continue;
        }
        clearBuffer();

        switch (pilihan)
        {
        case 1:
        {
            printf("\n--- MENU 1: INPUT DATA AWAL ---\n");
            printf("Masukkan jumlah penghuni kos: ");
            scanf("%d", &jmlPenghuni);
            clearBuffer();

            for (int i = 0; i < jmlPenghuni; i++)
            {
                printf("\nData Penghuni ke-%d:\n", i + 1);
                printf("  Nama Lengkap  : ");
                scanf(" %[^\n]s", daftarPenghuni[i].nama);
                clearBuffer();
                printf("  Nomor Kamar   : ");
                scanf(" %[^\n]s", daftarPenghuni[i].nomorKamar);
                clearBuffer();

                // Inisialisasi awal rekap
                daftarPenghuni[i].jumlahSelesai = 0;
                daftarPenghuni[i].jumlahTerlewat = 0;
            }

            printf("\nMasukkan jumlah jenis tugas piket: ");
            scanf("%d", &jmlTugas);
            clearBuffer();

            for (int j = 0; j < jmlTugas; j++)
            {
                printf("Nama Tugas ke-%d (cth: Menyapu, Cuci Piring): ", j + 1);
                scanf(" %[^\n]s", daftarTugas[j].namaTugas);
                clearBuffer();
                strcpy(daftarTugas[j].status, "Belum");
            }

            printf("\n[Sukses] Data awal berhasil disimpan!\n");
            break;
        }
        case 2:
        {
            if (jmlPenghuni == 0 || jmlTugas == 0)
            {
                printf("\n[Peringatan] Belum ada data penghuni atau tugas! Silakan isi menu 1 terlebih dahulu.\n");
                break;
            }

            int mingguKe;
            printf("\n--- MENU 2: JADWAL PIKET & ROTASI OTOMATIS ---\n");
            printf("Masukkan minggu ke-berapa saat ini: ");
            scanf("%d", &mingguKe);
            clearBuffer();

            printf("\n=== JADWAL PIKET MINGGU KE-%d ===\n", mingguKe);
            printf("--------------------------------------------------\n");
            printf("No. \t Nama Tugas \t\t Penanggung Jawab\n");
            printf("--------------------------------------------------\n");

            for (int i = 0; i < jmlTugas; i++)
            {
                // Rumus Modulus untuk Rotasi Otomatis
                int indeksPenghuni = (i + mingguKe - 1) % jmlPenghuni;
                printf("%d. \t %-20s -> %s (Kmr %s)\n",
                       i + 1,
                       daftarTugas[i].namaTugas,
                       daftarPenghuni[indeksPenghuni].nama,
                       daftarPenghuni[indeksPenghuni].nomorKamar);
            }
            printf("--------------------------------------------------\n");
            break;
        }
        case 3:
        {
            if (jmlPenghuni == 0 || jmlTugas == 0)
            {
                printf("\n[Peringatan] Data belum tersedia!\n");
                break;
            }

            int mingguKe, pilihTugas, statusPilihan;
            printf("\n--- MENU 3: CATAT STATUS PIKET ---\n");
            printf("Masukkan minggu berjalan saat ini: ");
            scanf("%d", &mingguKe);
            clearBuffer();

            printf("\nDaftar Tugas & Penanggung Jawab:\n");
            for (int i = 0; i < jmlTugas; i++)
            {
                int idx = (i + mingguKe - 1) % jmlPenghuni;
                printf("%d. %s (Petugas: %s) [Status: %s]\n",
                       i + 1, daftarTugas[i].namaTugas, daftarPenghuni[idx].nama, daftarTugas[i].status);
            }

            printf("Pilih nomor tugas yang ingin diperbarui (1-%d): ", jmlTugas);
            scanf("%d", &pilihTugas);
            clearBuffer();

            if (pilihTugas < 1 || pilihTugas > jmlTugas)
            {
                printf("[Error] Pilihan nomor tugas tidak valid!\n");
                break;
            }

            int targetTugasIndex = pilihTugas - 1;
            int idxPenghuniTerkait = (targetTugasIndex + mingguKe - 1) % jmlPenghuni;

            printf("Pilih Status Baru:\n");
            printf("1. Selesai\n");
            printf("2. Terlewat\n");
            printf("Masukkan pilihan (1/2): ");
            scanf("%d", &statusPilihan);
            clearBuffer();

            if (statusPilihan == 1)
            {
                strcpy(daftarTugas[targetTugasIndex].status, "Selesai");
                daftarPenghuni[idxPenghuniTerkait].jumlahSelesai++;
                printf("[Sukses] Status diperbarui menjadi 'Selesai'. Rekap poin bertambah!\n");
            }
            else if (statusPilihan == 2)
            {
                strcpy(daftarTugas[targetTugasIndex].status, "Terlewat");
                daftarPenghuni[idxPenghuniTerkait].jumlahTerlewat++;
                printf("[Sukses] Status diperbarui menjadi 'Terlewat'.\n");
            }
            else
            {
                printf("[Error] Pilihan status tidak valid.\n");
            }
            break;
        }
        case 4:
        {
            if (jmlPenghuni == 0)
            {
                printf("\n[Peringatan] Belum ada data penghuni!\n");
                break;
            }

            // Proses Sorting menggunakan algoritma Bubble Sort (Descending berdasarkan jumlahSelesai)
            Penghuni temp;
            for (int i = 0; i < jmlPenghuni - 1; i++)
            {
                for (int j = 0; j < jmlPenghuni - i - 1; j++)
                {
                    if (daftarPenghuni[j].jumlahSelesai < daftarPenghuni[j + 1].jumlahSelesai)
                    {
                        temp = daftarPenghuni[j];
                        daftarPenghuni[j] = daftarPenghuni[j + 1];
                        daftarPenghuni[j + 1] = temp;
                    }
                }
            }

            printf("\n--- MENU 4: REKAPITULASI & SORTING (BUBBLE SORT) ---\n");
            printf("Daftar Penghuni Diurutkan dari yang Paling Rajin:\n");
            printf("------------------------------------------------------------\n");
            printf("No. \t Nama \t\t Kamar \t Selesai \t Terlewat\n");
            printf("------------------------------------------------------------\n");
            for (int i = 0; i < jmlPenghuni; i++)
            {
                printf("%d. \t %-12s \t %-6s \t %-8d \t %d\n",
                       i + 1,
                       daftarPenghuni[i].nama,
                       daftarPenghuni[i].nomorKamar,
                       daftarPenghuni[i].jumlahSelesai,
                       daftarPenghuni[i].jumlahTerlewat);
            }
            printf("------------------------------------------------------------\n");
            break;
        }
        case 5:
        {
            if (jmlPenghuni == 0)
            {
                printf("\n[Peringatan] Belum ada data penghuni!\n");
                break;
            }

            char cariNama[50];
            int ditemukan = -1;

            printf("\n--- MENU 5: CARI RIWAYAT PENGHUNI (LINEAR SEARCH) ---\n");
            printf("Masukkan nama penghuni yang ingin dicari: ");
            scanf(" %[^\n]s", cariNama);
            clearBuffer();

            // Proses Searching menggunakan Linear Search
            for (int i = 0; i < jmlPenghuni; i++)
            {
                if (strcasecmp(daftarPenghuni[i].nama, cariNama) == 0)
                {
                    ditemukan = i;
                    break;
                }
            }

            if (ditemukan != -1)
            {
                printf("\n[Ditemukan] Data Penghuni:\n");
                printf("  Nama          : %s\n", daftarPenghuni[ditemukan].nama);
                printf("  Nomor Kamar   : %s\n", daftarPenghuni[ditemukan].nomorKamar);
                printf("  Tugas Selesai : %d kali\n", daftarPenghuni[ditemukan].jumlahSelesai);
                printf("  Tugas Terlewat: %d kali\n", daftarPenghuni[ditemukan].jumlahTerlewat);
            }
            else
            {
                printf("\n[Hasil] Maaf, penghuni dengan nama '%s' tidak ditemukan.\n", cariNama);
            }
            break;
        }
        case 6:
            printf("\nTerima kasih telah menggunakan program ini. Keluar program...\n");
            break;
        default:
            printf("\n[Error] Pilihan menu tidak valid! Masukkan angka 1 sampai 6.\n");
        }
    } while (pilihan != 6);

    return 0;
}