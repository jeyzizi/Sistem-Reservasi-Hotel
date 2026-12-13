#ifndef MLL_HOTEL_H
#define MLL_HOTEL_H

#include <string>
using namespace std;

struct ChildNode;
struct ParentNode;

typedef ParentNode* adrParent;
typedef ChildNode* adrChild;

struct InfoChild {
    string idReservasi;
    string idPelanggan;
    string namaPelanggan;
    string kontakPelanggan;
    string periodeMenginap;
    string status;
};

struct ChildNode {
    InfoChild info;
    adrChild next;
};

struct InfoParent {
    string nomorKamar;
    string tipeKamar;
    int kapasitas;
    string statusKamar; // "Tersedia", "Terpesan", "Check-In"
};

struct ParentNode {
    InfoParent info;
    adrParent next;
    adrChild firstChild;
};

struct ListHotel {
    adrParent first;
};

void createList(ListHotel &L);
adrParent createParent(string nomorKamar, string tipeKamar, int kapasitas, string statusKamar);
adrChild createChild(string idReservasi, string idPelanggan, string namaPelanggan, string kontakPelanggan, string periodeMenginap, string status);

void insertParent(ListHotel &L, adrParent P);
adrParent findParent(ListHotel L, string nomorKamar);
void deleteParent(ListHotel &L, string nomorKamar, bool &berhasil);
void printParent(ListHotel L);

void insertChild(adrParent P, adrChild C);
adrChild findChild(adrParent P, string idReservasi);
adrChild findChildGlobal(ListHotel L, string idReservasi, adrParent &parentDitemukan);
void deleteChild(adrParent P, string idReservasi, bool &berhasil);
void printChild(adrParent P);

void printAll(ListHotel L);
int countChild(adrParent P);
void updateStatusReservasi(ListHotel &L, string idReservasi, string statusBaru, bool &berhasil);
void printAntreanCheckIn(ListHotel L);
void printRiwayatReservasi(ListHotel L);

#endif
