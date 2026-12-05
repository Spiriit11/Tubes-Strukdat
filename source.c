#include "header.h"

void inisialisasi (ListParent *L){
    (*L).first = NULL;
}

bool isEmpty (ListParent L){
    return (L.first == NULL);
}

///////////////////////////////////PARENT (SALES)///////////////////////////////////

bool haveChild (addressParent P){
    return (P->firstChild != NULL);
}

addressParent alokasiParent (DataParent dataParent){
    addressParent P;
    P = (addressParent) malloc(sizeof(NodeParent));
    P->dataParent = dataParent;
    P->nextParent = NULL;
    P->firstChild = NULL;
    return P;
}

addressParent findParent (ListParent L, int nip){
    addressParent bantu = L.first;
    while(bantu != NULL && bantu->dataParent.nip != nip){
        bantu = bantu->nextParent;
    }
    return bantu;
}

void insertFirstParent (ListParent *L, DataParent databaru){
    addressParent P;
    P = alokasiParent(databaru);
    P->nextParent = L->first;
    L->first = P;

    printf("\n\t\t[!] Insert First Parent Berhasil [!] ");
}

void insertLastParent (ListParent *L, DataParent databaru)
{
    addressParent P, last;
    if(isEmpty(*L))
        insertFirstParent(&(*L), databaru);
    else
    {
        P = alokasiParent(databaru);
        last = (*L).first;
        while(last->nextParent != NULL)
        {
            last = last->nextParent;
        }
        last->nextParent = P;

        printf("\n\t\t[!] Berhasil Insert Last [!] ");
    }
}

void deleteFirstParent (ListParent *L)
{
    addressParent hapus;
    if(isEmpty(*L))
        printf("\n\t\t [!] List Kosong... [!]");
    else
    {
        hapus = (*L).first;
        deleteAllChild(hapus);
        L->first = L->first->nextParent;
        free(hapus);

        printf("\n\t\t [!] Delete Parent Berhasil [!] ");
    }
}

void deleteAtParent (ListParent *L, int nip)
{
    addressParent temp = L->first;
    addressParent hapus;
    if(isEmpty(*L))
    {
        printf("\n\t\t [!] List Kosong... [!]");
    }
    else
    {
        if(temp->dataParent.nip == nip);
        {
            deleteFirstParent(&(*L));
        }
        else
        {
            while(temp->nextParent != NULL)
            {
                if(temp->nextParent->dataParent.nip == nip);
                {
                    hapus = temp->nextParent;
                    temp->nextParent = temp->nextParent->nextParent;

                    deleteAllChild(hapus);
                    free(hapus);
                    hapus = NULL;

                    printf("\n\t\t [!] Delete Parent Berhasil [!] ");
                    break;
                }
                temp = temp->nextParent;
            }
        }
    }
}

void deleteAllParent (ListParent *L)
{
    addressParent hapus;
    while(!isEmpty(*L))
    {
        hapus = (*L).first;
        deleteAllChild(hapus);
        L->first = L->first->nextParent;
        free(hapus);
    }
}

void printParent (addressParent parent)
{
    printf("\n\t === Sales ===");
    printf("\n\t[-] NIP             : %s", parent->dataParent.nip);
    printf("\n\t[-] Nama            : %s", parent->dataParent.nama);
    printf("\n\t[-] No. Telepon     : %s", parent->dataParent.noTelp);
    printf("\n\t[-] Total Penjualan : Rp %.0f", parent->dataParent.totalPenjualan);
}

void printAllParent (ListParent L)
{
    addressParent temp = L.first;
    if(isEmpty(L))
        printf("\n\t\t [!] Belum ada data sales [!]");
    while(temp != NULL)
    {
        printParent(temp);
        printf("\n");
        temp = temp->nextParent;
    }
}

//Memindahkan seluruh Child milik "asal" ke belakang list Child milik "tujuan"
void pindahChild (addressParent asal, addressParent tujuan)
{
    addressChild bantu;
    if(haveChild(asal))
    {
        if(!haveChild(tujuan))
        {
            tujuan->firstChild = asal->firstChild;
        }
        else
        {
            bantu = tujuan->firstChild;
            while(bantu->nextChild != NULL)
            {
                bantu = bantu->nextChild;
            }
            bantu->nextChild = asal->firstChild;
        }
        //Putuskan dari asal supaya deleteAllChild(asal) tidak ikut menghapus Child yang sudah pindah
        asal->firstChild = NULL;
    }
}

///////////////////////////////////CHILD (PROPERTI)///////////////////////////////////

addressChild alokasiChild (DataChild dataChild)
{
    addressChild C;
    C = (addressChild) malloc(sizeof(NodeChild));
    C->dataChild = dataChild;
    C->nextChild = NULL;
    return C;
}

//Mencari properti di semua sales (nomor properti harus unik satu perusahaan)
addressChild findChild (ListParent L, int noProperti)
{
    addressParent P = L.first;
    addressChild C;
    while(P != NULL)
    {
        C = P->firstChild;
        while(C != NULL)
        {
            if(C->dataChild.noProperti == noProperti)
                return C;
            C = C->nextChild;
        }
        P = P->nextParent;
    }
    return NULL;
}

void insertFirstChild (ListParent *L, int nip, DataChild data)
{
    addressChild C;
    addressParent P;

    P = findParent((*L), nip);
    if(P == NULL)
        printf("\n\t\t [!] Parent tidak ada [!]");
    else
    {
        C = alokasiChild(data);
        C->nextChild = P->firstChild;
        P->firstChild = C;

        printf("\n\t\t [!] Insert First Child [!]");
    }
}

void insertLastChild (ListParent *L, int nip, DataChild data)
{
    addressChild C, lastChild;
    addressParent P;

    P = findParent((*L), nip);
    if(P == NULL)
        printf("\n\t\t [!] Parent tidak ada [!]");
    else if(!haveChild(P))
        insertFirstChild(&(*L), nip, data);
    else
    {
        C = alokasiChild(data);
        lastChild = P->firstChild;
        while(lastChild->nextChild != NULL)
        {
            lastChild = lastChild->nextChild;
        }
        lastChild->nextChild = C;
        printf("\n\t\t [!] Insert Last Child Berhasil [!]");
    }
}

//Properti terjual:
//1. cari properti di semua sales
//2. lepaskan dari list Child sales tersebut
//3. harga ditambahkan ke totalPenjualan sales (Parent)
//4. free memori Child
void jualProperti (ListParent *L, int noProperti)
{
    addressParent P = L->first;
    addressChild C, bantu;
    bool ketemu = false;

    while(P != NULL && !ketemu)
    {
        C = P->firstChild;
        bantu = NULL;
        while(C != NULL && C->dataChild.noProperti != noProperti)
        {
            bantu = C;
            C = C->nextChild;
        }

        if(C != NULL)
        {
            if(bantu == NULL)
                P->firstChild = C->nextChild;       //yang dijual Child pertama
            else
                bantu->nextChild = C->nextChild;    //yang dijual di tengah/akhir

            P->dataParent.totalPenjualan += C->dataChild.harga;

            printf("\n\t\t [!] Properti No-%d (%s, %s) terjual oleh %s [!]", C->dataChild.noProperti,
                   C->dataChild.jenisProperti, C->dataChild.alamat, P->dataParent.nama);
            printf("\n\t\t [!] Total penjualan %s sekarang : Rp %.0f [!]", P->dataParent.nama,
                   P->dataParent.totalPenjualan);

            free(C);
            ketemu = true;
        }
        else
        {
            P = P->nextParent;
        }
    }

    if(!ketemu)
        printf("\n\t\t [!] Properti tidak ditemukan / sudah terjual [!]");
}

void deleteAllChild (addressParent P)
{
    addressChild bantu;
    while(haveChild(P))
    {
        bantu = P->firstChild;
        P->firstChild = bantu->nextChild;
        free(bantu);
    }
}

void printChild (addressChild C)
{
    printf("\n\t\t=== Properti ===");
    printf("\n\t\t[+] No. Properti : %d", C->dataChild.noProperti);
    printf("\n\t\t[+] Jenis        : %s", C->dataChild.jenisProperti);
    printf("\n\t\t[+] Alamat       : %s", C->dataChild.alamat);
    printf("\n\t\t[+] Harga        : Rp %.0f", C->dataChild.harga);
}

void printAllChild (addressParent parent)
{
    addressChild bantu = parent->firstChild;
    if(bantu == NULL)
        printf("\n\t\t(tidak ada properti)");
    while(bantu != NULL)
    {
        printChild(bantu);
        bantu = bantu->nextChild;
    }
}

void printAll (ListParent L)
{
    addressParent temp = L.first;
    if(isEmpty(L))
        printf("\n\t\t [!] Belum ada data [!]");
    while(temp != NULL)
    {
        printParent(temp);
        printAllChild(temp);
        printf("\n");
        temp = temp->nextParent;
    }
}

///////////////////////////////////LAPORAN OWNER///////////////////////////////////

//Laporan 1 : daftar nama sales
void laporanDaftarSales (ListParent L)
{
    addressParent temp = L.first;
    int no = 1;

    if(isEmpty(L))
        printf("\n\t\t [!] Belum ada sales [!]");
    while(temp != NULL)
    {
        printf("\n\t%d. %s", no, temp->dataParent.nama);
        no++;
        temp = temp->nextParent;
    }
}

//Laporan 2 : properti belum terjual milik satu sales, dikelompokkan per jenis
void laporanPropertiBelumTerjual (ListParent L, string nip)
{
    addressParent P;
    addressChild C;
    char *jenis[2] = {"Tanah", "Rumah"};
    int i, jumlah, total = 0;

    P = findParent(L, nip);
    if(P == NULL)
        printf("\n\t\t [!] Sales tidak ditemukan [!]");
    else
    {
        printf("\n\tSales : %s (NIP %s)", P->dataParent.nama, P->dataParent.nip);

        for(i = 0; i < 2; i++)
        {
            printf("\n\n\t-- %s --", jenis[i]);
            jumlah = 0;
            C = P->firstChild;
            while(C != NULL)
            {
                if(strcmp(C->dataChild.jenisProperti, jenis[i]) == 0)
                {
                    jumlah++;
                    printf("\n\t#%d | %s | Rp %.0f", C->dataChild.noProperti, C->dataChild.alamat, C->dataChild.harga);
                }
                C = C->nextChild;
            }
            if(jumlah == 0)
                printf("\n\t(tidak ada)");
            total += jumlah;
        }
        printf("\n\n\tTotal properti belum terjual : %d", total);
    }
}

//Laporan 3 : jumlah properti (belum terjual) berdasarkan jenis, seluruh perusahaan
void laporanJumlahProperti (ListParent L)
{
    addressParent P = L.first;
    addressChild C;
    int tanah = 0, rumah = 0;

    while(P != NULL)
    {
        C = P->firstChild;
        while(C != NULL)
        {
            if(strcmp(C->dataChild.jenisProperti, "Tanah") == 0)
                tanah++;
            else if(strcmp(C->dataChild.jenisProperti, "Rumah") == 0)
                rumah++;
            C = C->nextChild;
        }
        P = P->nextParent;
    }

    printf("\n\tTanah : %d", tanah);
    printf("\n\tRumah : %d", rumah);
    printf("\n\tTotal : %d", tanah + rumah);
}
