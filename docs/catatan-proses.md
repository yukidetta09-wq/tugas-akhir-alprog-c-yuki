# Catatan Proses

## 1. Kode Non-Final
```c
#include <stdio.h>
#include <string.h>

typedef struct
{
    char nama[50];
    char nomorKamar[10];
    int jumlahSelesai;
    int jumlahTerlewat;
} Penghuni;

int main()
{
    Penghuni p[50];
    char tugas[50][50];
    int jmlPenghuni = 0, jmlTugas = 0;
    int pilihan = 0;

    do
    {
        printf("\n=== JADWAL PIKET KOSAN ===\n");
        printf("1. Input Data\n");
        printf("2. Tampilkan Jadwal\n");
        printf("3. Catat Status\n");
        printf("4. Rekapitulasi\n");
        printf("5. Cari Penghuni\n");
        printf("6. Keluar\n");
        printf("Pilih menu: ");
        scanf("%d", &pilihan); // belum ada validasi input

        if (pilihan == 1)
        {
            printf("Jumlah penghuni: ");
            scanf("%d", &jmlPenghuni);
            for (int i = 0; i < jmlPenghuni; i++)
            {
                printf("Nama  : ");
                scanf("%s", p[i].nama); // belum bisa membaca spasi
                printf("Kamar : ");
                scanf("%s", p[i].nomorKamar);
                p[i].jumlahSelesai = 0;
                p[i].jumlahTerlewat = 0;
            }

            printf("Jumlah tugas: ");
            scanf("%d", &jmlTugas);
            for (int i = 0; i < jmlTugas; i++)
            {
                printf("Nama tugas ke-%d: ", i + 1);
                scanf("%s", tugas[i]);
            }
        }
        else if (pilihan == 2)
        {
            int minggu;
            printf("Minggu ke: ");
            scanf("%d", &minggu);
            for (int i = 0; i < jmlTugas; i++)
            {
                // rotasi belum tepat: minggu 1 mulai dari orang kedua
                int idx = (i + minggu) % jmlPenghuni;
                printf("%d. %s -> %s\n", i + 1, tugas[i], p[idx].nama);
            }
        }
        else if (pilihan == 3)
        {
            int minggu, no, status;
            printf("Minggu ke: ");
            scanf("%d", &minggu);
            printf("Nomor tugas: ");
            scanf("%d", &no); // belum dicek rentangnya
            printf("1. Selesai  2. Terlewat: ");
            scanf("%d", &status);

            int idx = (no - 1 + minggu) % jmlPenghuni;
            if (status == 1)
                p[idx].jumlahSelesai++;
            else
                p[idx].jumlahTerlewat++;
        }
        else if (pilihan == 4)
        {
            // belum diurutkan
            for (int i = 0; i < jmlPenghuni; i++)
            {
                printf("%s | Selesai: %d | Terlewat: %d\n",
                       p[i].nama, p[i].jumlahSelesai, p[i].jumlahTerlewat);
            }
        }
        else if (pilihan == 5)
        {
            char cari[50];
            printf("Nama dicari: ");
            scanf("%s", cari);
            for (int i = 0; i < jmlPenghuni; i++)
            {
                // masih membedakan huruf besar dan kecil
                if (strcmp(p[i].nama, cari) == 0)
                    printf("Ditemukan, kamar %s\n", p[i].nomorKamar);
            }
        }
    } while (pilihan != 6);

    return 0;
}
```
## 2. Satu Kendala yang Dialami 
Ketika memasukkan data awal, nama yang terdiri dari dua kata tidak terbaca dengan benar. Misalnya pengguna mengetik "Budi Santoso", yang tersimpan sebagai nama hanya "Budi", sedangkan "Santoso" masuk ke nomor kamar. Hal ini terjadi karena scanf("%s") berhenti membaca saat menemukan spasi.

### 3. Upaya Perbaikan
Mengganti scanf("%s") dengan scanf(" %[^\n]") agar program membaca seluruh teks sampai pengguna menekan Enter, termasuk spasinya. Selain itu, ditambahkan fungsi clearBuffer() untuk membersihkan sisa karakter di buffer input. Dengan cara ini, pengguna bisa memasukkan nama lengkap maupun nama tugas seperti "Cuci Piring" tanpa terpotong.