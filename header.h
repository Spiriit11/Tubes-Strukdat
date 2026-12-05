#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <conio.h>

typedef char string[100];
typedef struct tChild* addressChild;
typedef struct tParent* addressParent;

/* ===== PARENT : Sales ===== */
typedef struct
{
    string nip;
    string nama;
    string noTelp;
    double totalPenjualan;
}DataParent;

/* ===== CHILD : Properti ===== */
typedef struct
{
    int noProperti;
    string jenisProperti;   // "Tanah" atau "Rumah"
    string alamat;
    double harga;
}DataChild;

typedef struct tChild
{
    DataChild dataChild;
    addressChild nextChild;
}NodeChild;

typedef struct tParent
{
    DataParent dataParent;
    addressParent nextParent;
    addressChild firstChild;
}NodeParent;

typedef struct
{
    addressParent first;
}ListParent;

////////////////////Fungsi List////////////////////
void inisialisasi (ListParent *L);   //Menginisialisasikan LIST
bool isEmpty (ListParent L);         //Mengecek apakah list kosong

////////////////////Fungsi Parent (Sales)////////////////////
bool haveChild (addressParent P);                                   //Mengecek apakah Parent memiliki anak
addressParent alokasiParent (DataParent dataParent);                //Mengalokasikan data Parent (Konstruktor)
addressParent findParent (ListParent L, string nip);                //Mencari Parent berdasarkan NIP
void insertFirstParent (ListParent *L, DataParent databaru);        //Penginputan di awal list
void insertLastParent (ListParent *L, DataParent databaru);         //Penginputan di akhir list
void deleteFirstParent (ListParent *L);                             //Penghapusan di awal list
void deleteAtParent (ListParent *L, string nip);                    //Penghapusan Parent sesuai NIP
void deleteAllParent (ListParent *L);                               //Menghapus semua Parent (dipanggil saat exit)
void printParent (addressParent parent);                            //Menampilkan data Parent
void printAllParent (ListParent L);                                 //Menampilkan semua Parent tanpa Child
void pindahChild (addressParent asal, addressParent tujuan);        //Memindahkan semua Child ke Parent lain

////////////////////Fungsi Child (Properti)////////////////////
addressChild alokasiChild (DataChild dataChild);                    //Konstruktor Child
addressChild findChild (ListParent L, int noProperti);              //Mencari Child di SEMUA Parent
void insertFirstChild (ListParent *L, string nip, DataChild data);
void insertLastChild (ListParent *L, string nip, DataChild data);
void jualProperti (ListParent *L, int noProperti);                  //Properti terjual: hapus Child + tambah total penjualan
void deleteAllChild (addressParent P);                              //Menghapus semua Child dari Parent
void printChild (addressChild C);
void printAllChild (addressParent parent);
void printAll (ListParent L);                                       //Menampilkan semua Parent beserta Child

////////////////////Fungsi Laporan Owner////////////////////
void laporanDaftarSales (ListParent L);
void laporanPropertiBelumTerjual (ListParent L, string nip);
void laporanJumlahProperti (ListParent L);
