#include "mll_hotel.h"
#include <iostream>
using namespace std;

void createList(ListHotel &L) {
    L.first = nullptr;
}

adrParent createParent(string nomorKamar, string tipeKamar, int kapasitas, string statusKamar) {
    adrParent P = new ParentNode;
    P->info.nomorKamar = nomorKamar;
    P->info.tipeKamar = tipeKamar;
    P->info.kapasitas = kapasitas;
    P->info.statusKamar = statusKamar;
    P->next = nullptr;
    P->firstChild = nullptr;
    return P;
}

adrChild createChild(string idReservasi, string idPelanggan, string namaPelanggan, string kontakPelanggan, string periodeMenginap, string status) {
    adrChild C = new ChildNode;
    C->info.idReservasi = idReservasi;
    C->info.idPelanggan = idPelanggan;
    C->info.namaPelanggan = namaPelanggan;
    C->info.kontakPelanggan = kontakPelanggan;
    C->info.periodeMenginap = periodeMenginap;
    C->info.status = status;
    C->next = nullptr;
    return C;
}

void insertParent(ListHotel &L, adrParent P) {
    if (P == nullptr) {
        return;
    }
    if (L.first == nullptr) {
        L.first = P;
    } else {
        adrParent curr = L.first;
        while (curr->next != nullptr) {
            curr = curr->next;
        }
        curr->next = P;
    }
}

adrParent findParent(ListHotel L, string nomorKamar) {
    adrParent curr = L.first;
    while (curr != nullptr) {
        if (curr->info.nomorKamar == nomorKamar) {
            return curr;
        }
        curr = curr->next;
    }
    return nullptr;
}

void deleteParent(ListHotel &L, string nomorKamar, bool &berhasil) {
    berhasil = false;
    if (L.first == nullptr) {
        return;
    }

    adrParent prev = nullptr;
    adrParent curr = L.first;

    while (curr != nullptr && curr->info.nomorKamar != nomorKamar) {
        prev = curr;
        curr = curr->next;
    }

    if (curr == nullptr) {
        return;
    }

    adrChild cCurr = curr->firstChild;
    while (cCurr != nullptr) {
        adrChild tempChild = cCurr;
        cCurr = cCurr->next;
        delete tempChild;
    }
    curr->firstChild = nullptr;

    if (prev == nullptr) {
        L.first = curr->next;
    } else {
        prev->next = curr->next;
    }

    delete curr;
    berhasil = true;
}

void printParent(ListHotel L) {
    if (L.first == nullptr) {
        cout << "[Info] Belum ada data kamar.\n";
        return;
    }

    cout << "\n=== DAFTAR KAMAR (PARENT LIST) ===\n";
    adrParent curr = L.first;
    int idx = 1;
    while (curr != nullptr) {
        cout << idx << ". Kamar " << curr->info.nomorKamar
             << " | Tipe: " << curr->info.tipeKamar
             << " | Kapasitas: " << curr->info.kapasitas
             << " | Status: " << curr->info.statusKamar
             << " | Jumlah Reservasi: " << countChild(curr) << "\n";
        curr = curr->next;
        idx++;
    }
}

void insertChild(adrParent P, adrChild C) {
    if (P == nullptr || C == nullptr) {
        return;
    }
    if (P->firstChild == nullptr) {
        P->firstChild = C;
    } else {
        adrChild curr = P->firstChild;
        while (curr->next != nullptr) {
            curr = curr->next;
        }
        curr->next = C;
    }
    if (C->info.status == "Aktif") {
        P->info.statusKamar = "Terpesan";
    } else if (C->info.status == "Check-In") {
        P->info.statusKamar = "Check-In";
    }
}

adrChild findChild(adrParent P, string idReservasi) {
    if (P == nullptr) {
        return nullptr;
    }
    adrChild curr = P->firstChild;
    while (curr != nullptr) {
        if (curr->info.idReservasi == idReservasi) {
            return curr;
        }
        curr = curr->next;
    }
    return nullptr;
}

adrChild findChildGlobal(ListHotel L, string idReservasi, adrParent &parentDitemukan) {
    parentDitemukan = nullptr;
    adrParent pCurr = L.first;
    while (pCurr != nullptr) {
        adrChild found = findChild(pCurr, idReservasi);
        if (found != nullptr) {
            parentDitemukan = pCurr;
            return found;
        }
        pCurr = pCurr->next;
    }
    return nullptr;
}

void deleteChild(adrParent P, string idReservasi, bool &berhasil) {
    berhasil = false;
    if (P == nullptr || P->firstChild == nullptr) {
        return;
    }

    adrChild prev = nullptr;
    adrChild curr = P->firstChild;

    while (curr != nullptr && curr->info.idReservasi != idReservasi) {
        prev = curr;
        curr = curr->next;
    }

    if (curr == nullptr) {
        return;
    }

    if (prev == nullptr) {
        P->firstChild = curr->next;
    } else {
        prev->next = curr->next;
    }

    delete curr;
    berhasil = true;

    bool masihAdaAktif = false;
    adrChild c = P->firstChild;
    while (c != nullptr) {
        if (c->info.status == "Aktif" || c->info.status == "Check-In") {
            masihAdaAktif = true;
            break;
        }
        c = c->next;
    }
    if (!masihAdaAktif) {
        P->info.statusKamar = "Tersedia";
    }
}

void printChild(adrParent P) {
    if (P == nullptr) {
        cout << "[Info] Kamar tidak ditemukan.\n";
        return;
    }

    cout << "\n--- Reservasi pada Kamar " << P->info.nomorKamar << " (" << P->info.tipeKamar << ") ---\n";
    if (P->firstChild == nullptr) {
        cout << "  (Belum ada reservasi pada kamar ini)\n";
        return;
    }

    adrChild curr = P->firstChild;
    int idx = 1;
    while (curr != nullptr) {
        cout << "  " << idx << ". [" << curr->info.idReservasi << "] "
             << curr->info.namaPelanggan << " (" << curr->info.idPelanggan << ")"
             << " | Kontak: " << curr->info.kontakPelanggan
             << " | Periode: " << curr->info.periodeMenginap
             << " | Status: " << curr->info.status << "\n";
        curr = curr->next;
        idx++;
    }
}

void printAll(ListHotel L) {
    if (L.first == nullptr) {
        cout << "[Info] Struktur Multi Linked List masih kosong.\n";
        return;
    }

    cout << "\n================ REKAPITULASI DATA NUSANTARASTAY ================\n";
    adrParent pCurr = L.first;
    while (pCurr != nullptr) {
        cout << "\n[PARENT] Kamar " << pCurr->info.nomorKamar
             << " | Tipe: " << pCurr->info.tipeKamar
             << " | Kapasitas: " << pCurr->info.kapasitas
             << " | Status Kamar: " << pCurr->info.statusKamar << "\n";
        printChild(pCurr);
        pCurr = pCurr->next;
    }
    cout << "=================================================================\n";
}

int countChild(adrParent P) {
    if (P == nullptr) {
        return 0;
    }
    int jumlah = 0;
    adrChild curr = P->firstChild;
    while (curr != nullptr) {
        jumlah++;
        curr = curr->next;
    }
    return jumlah;
}

void updateStatusReservasi(ListHotel &L, string idReservasi, string statusBaru, bool &berhasil) {
    berhasil = false;
    adrParent parentTerkait = nullptr;
    adrChild target = findChildGlobal(L, idReservasi, parentTerkait);

    if (target == nullptr || parentTerkait == nullptr) {
        return;
    }

    target->info.status = statusBaru;
    berhasil = true;

    if (statusBaru == "Check-In") {
        parentTerkait->info.statusKamar = "Check-In";
    } else if (statusBaru == "Selesai" || statusBaru == "Dibatalkan") {
        bool masihAdaAktif = false;
        adrChild c = parentTerkait->firstChild;
        while (c != nullptr) {
            if (c->info.status == "Aktif" || c->info.status == "Check-In") {
                masihAdaAktif = true;
                break;
            }
            c = c->next;
        }
        if (!masihAdaAktif) {
            parentTerkait->info.statusKamar = "Tersedia";
        }
    }
}

void printAntreanCheckIn(ListHotel L) {
    cout << "\n=== ANTREAN CHECK-IN (RESERVASI AKTIF) ===\n";
    bool adaAntrean = false;
    int no = 1;

    adrParent pCurr = L.first;
    while (pCurr != nullptr) {
        adrChild cCurr = pCurr->firstChild;
        while (cCurr != nullptr) {
            if (cCurr->info.status == "Aktif") {
                cout << no << ". ID: " << cCurr->info.idReservasi
                     << " | Tamu: " << cCurr->info.namaPelanggan
                     << " | Kamar: " << pCurr->info.nomorKamar
                     << " | Periode: " << cCurr->info.periodeMenginap << "\n";
                adaAntrean = true;
                no++;
            }
            cCurr = cCurr->next;
        }
        pCurr = pCurr->next;
    }

    if (!adaAntrean) {
        cout << "(Tidak ada antrean check-in aktif saat ini)\n";
    }
}

void printRiwayatReservasi(ListHotel L) {
    cout << "\n=== RIWAYAT RESERVASI (SELESAI & DIBATALKAN) ===\n";
    bool adaRiwayat = false;
    int no = 1;

    adrParent pCurr = L.first;
    while (pCurr != nullptr) {
        adrChild cCurr = pCurr->firstChild;
        while (cCurr != nullptr) {
            if (cCurr->info.status == "Selesai" || cCurr->info.status == "Dibatalkan") {
                cout << no << ". ID: " << cCurr->info.idReservasi
                     << " | Tamu: " << cCurr->info.namaPelanggan
                     << " | Kamar: " << pCurr->info.nomorKamar
                     << " | Periode: " << cCurr->info.periodeMenginap
                     << " | Status: " << cCurr->info.status << "\n";
                adaRiwayat = true;
                no++;
            }
            cCurr = cCurr->next;
        }
        pCurr = pCurr->next;
    }

    if (!adaRiwayat) {
        cout << "(Belum ada riwayat reservasi selesai atau dibatalkan)\n";
    }
}
