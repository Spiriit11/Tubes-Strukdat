#include "header.h"

printf("Bagus Was Here");

int main()
{
    ListParent L;
    addressParent P, T;
    DataParent dataParent;
    DataChild dataChild;
    int nip, nipTujuan;
    int menu, pilih, noProperti, jenis;

    inisialisasi(&L);

    do{
        system("CLS");
        printf("========< SISTEM PENJUALAN PROPERTI RealEstateXYZ >========");
        printf("\n[1]. Menu Sales");
        printf("\n[2]. Menu Properti");
        printf("\n[3]. Laporan Owner");
        printf("\n[4]. Show All");
        printf("\n[0]. Exit");
        printf("\n\nMasukkan Pilihan : ");
        scanf("%d", &menu);

        switch(menu)
        {
            case 1:
                printf("\n=== Menu Sales ===");
                printf("\n[1]. Kontrak Sales Baru");
                printf("\n[2]. Sales Mengundurkan Diri");
                printf("\n[3]. Cari Sales");
                printf("\n[4]. Show All Sales");
                printf("\nMasukkan Pilihan : ");
                scanf("%d", &pilih);

                switch(pilih)
                {
                    case 1:
                        printf("\n\t\t--- Kontrak Sales Baru ---\n");
                        printf("Masukkan NIP            : ");fflush(stdin);gets(dataParent.nip);
                        if(findParent(L, dataParent.nip) != NULL)
                        {
                            printf("\n\t\t[!] NIP sudah terdaftar [!]");
                            break;
                        }
                        printf("Masukkan nama           : ");fflush(stdin);gets(dataParent.nama);
                        printf("Masukkan nomor telepon  : ");fflush(stdin)lgets(dataParent.noTelp);
                        dataParent.totalPenjualan = 0;
                        insertLastParent(&L, dataParent);
                    break;

                    case 2:
                        printf("\n\t\t--- Sales Mengundurkan Diri ---\n");
                        printf("Masukkan NIP sales yang mengundurkan diri : ");scanf("%d", nip);
                        P = findParent(L, nip);
                        if(P == NULL)
                        {
                            printf("\n\t\t[!] Sales tidak ditemukan [!]");
                            break;
                        }

                        if(haveChild(P))
                        {
                            //Masih memegang properti -> wajib dialihkan ke sales lain
                            if(L.first->nextParent == NULL)
                            {
                                printf("\n\t\t[!] Tidak ada sales lain untuk menerima properti [!]");
                                break;
                            }
                            printf("Masukkan NIP sales penerima properti      : ");scanf("%d", nipTujuan);
                            T = findParent(L, nipTujuan);
                            if(T == NULL)
                            {
                                printf("\n\t\t[!] Sales penerima tidak ditemukan [!]");
                                break;
                            }
                            if(T == P)
                            {
                                printf("\n\t\t[!] Sales penerima tidak boleh sama [!]");
                                break;
                            }
                            pindahChild(P, T);
                            printf("\n\t\t[!] Properti dialihkan ke %s [!]", T->dataParent.nama);
                        }
                        deleteAtParent(&L, nip);
                    break;

                    case 3:
                        printf("\n\t\t--- Find Data ---\n");
                        printf("Masukkan NIP : ");scanf("%d", nip);
                        P = findParent(L, nip);
                        if(P == NULL)
                        {
                            printf("\n\t\t[!] Sales Tidak Ditemukan [!]");
                            break;
                        }
                        printParent(P);
                    break;

                    case 4:
                        printf("\n\t\t--- Show All Sales ---\n");
                        printAllParent(L);
                    break;

                    default:
                        printf("\n\t\t[!] Menu tidak ditemukan [!]");
                }
            break;

            case 2:
                printf("\n=== Menu Properti ===");
                printf("\n[1]. Terima Properti Baru");
                printf("\n[2]. Properti Terjual");
                printf("\n[3]. Show All Properti Milik Sales");
                printf("\nMasukkan Pilihan : ");
                scanf("%d", &pilih);

                switch(pilih)
                {
                    case 1:
                        printf("\n\t\t--- Terima Properti Baru ---\n");
                        printf("Masukkan NIP sales yang memasarkan : ");fflush(stdin);gets(nip);
                        if(findParent(L, nip) == NULL)
                        {
                            printf("\n\t\t[!] Sales tidak ditemukan [!]");
                            break;
                        }
                        printf("Masukkan nomor properti            : ");scanf("%d", &dataChild.noProperti);
                        if(findChild(L, dataChild.noProperti) != NULL)
                        {
                            printf("\n\t\t[!] Nomor properti sudah ada [!]");
                            break;
                        }
                        do{
                            printf("Jenis properti [1. Tanah | 2. Rumah] : ");scanf("%d", &jenis);
                        }while(jenis != 1 && jenis != 2);
                        if(jenis == 1)
                            strcpy(dataChild.jenisProperti, "Tanah");
                        else
                            strcpy(dataChild.jenisProperti, "Rumah");

                        printf("Masukkan alamat properti           : ");fflush(stdin);gets(dataChild.alamat);
                        printf("Masukkan harga properti (Rp)       : ");scanf("%lf", &dataChild.harga);
                        insertLastChild(&L, nip, dataChild);
                    break;

                    case 2:
                        printf("\n\t\t--- Properti Terjual ---\n");
                        printf("Masukkan nomor properti yang terjual : ");scanf("%d", &noProperti);
                        jualProperti(&L, noProperti);
                    break;

                    case 3:
                        printf("\n\t\t--- Show All Properti ---\n");
                        printf("Masukkan NIP sales : ");scanf("%s", nip);
                        P = findParent(L, nip);
                        if(P == NULL)
                        {
                            printf("\n\t\t[!] Sales Tidak Ditemukan [!]");
                            break;
                        }
                        printAllChild(P);
                    break;

                    default:
                        printf("\n\t\t[!] Menu tidak ditemukan [!]");
                }
            break;

            case 3:
                printf("\n=== Laporan Owner ===");
                printf("\n[1]. Daftar Nama Sales");
                printf("\n[2]. Properti Belum Terjual Berdasarkan Jenis (per Sales)");
                printf("\n[3]. Jumlah Properti Berdasarkan Jenis");
                printf("\nMasukkan Pilihan : ");
                scanf("%d", &pilih);

                switch(pilih)
                {
                    case 1:
                        printf("\n\t\t--- Daftar Nama Sales ---\n");
                        laporanDaftarSales(L);
                    break;

                    case 2:
                        printf("\n\t\t--- Properti Belum Terjual per Jenis ---\n");
                        printf("Masukkan NIP sales : ");scanf("%d", nip);
                        laporanPropertiBelumTerjual(L, nip);
                    break;

                    case 3:
                        printf("\n\t\t--- Jumlah Properti per Jenis ---\n");
                        laporanJumlahProperti(L);
                    break;

                    default:
                        printf("\n\t\t[!] Menu tidak ditemukan [!]");
                }
            break;

            case 4:
                printf("\n\t\t--- Show All ---\n");
                printAll(L);
            break;

            case 0:
                printf("\n\t\tTerima kasih. Sampai jumpa!");
            break;

            default:
                printf("\n\t\t[!] Menu tidak ditemukan [!]");
        }
        getch();
    }while(menu != 0);

    deleteAllParent(&L);    //bebaskan semua memori sebelum program selesai
    return 0;
}
