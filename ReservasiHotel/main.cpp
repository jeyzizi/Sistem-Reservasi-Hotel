#include "mll_hotel.h"
#include <iostream>
using namespace std;

int main() {
    ListHotel hotel;
    createList(hotel);

    int pilihan = -1;
    while (pilihan != 0) {
        cout << "\n=============================================\n";
        cout << "   NUSANTARASTAY - SISTEM RESERVASI HOTEL\n";
        cout << "=============================================\n";
        cout << "1. Kelola Data Kamar (Tambah / Hapus / Cari / Tampil)\n";
        cout << "2. Kelola Reservasi (Buat / Cari / Batalkan / Hapus / Check-In / Selesai)\n";
        cout << "3. Tampilkan Data Reservasi Berdasarkan Nomor Kamar\n";
        cout << "4. Tampilkan Antrean Check-In\n";
        cout << "5. Tampilkan Riwayat Reservasi\n";
        cout << "6. Tampilkan Seluruh Data\n";
        cout << "0. Keluar\n";
        cout << "Pilih menu: ";
        cin >> pilihan;
        cin.ignore();

        if (pilihan == 1) {
            int sub = -1;
            while (sub != 0) {
                cout << "\n--- Kelola Data Kamar ---\n";
                cout << "1. Tambah Kamar\n";
                cout << "2. Hapus Kamar\n";
                cout << "3. Cari Kamar\n";
                cout << "4. Tampil Daftar Kamar\n";
                cout << "0. Kembali\n";
                cout << "Pilih: ";
                cin >> sub;
                cin.ignore();

                if (sub == 1) {
                    string noKmr, tipe, status;
                    int kap;
                    cout << "Nomor Kamar : "; getline(cin, noKmr);
                    cout << "Tipe Kamar  : "; getline(cin, tipe);
                    cout << "Kapasitas   : "; cin >> kap; cin.ignore();
                    cout << "Status Awal (Tersedia/Terpesan/Check-In): "; getline(cin, status);

                    if (findParent(hotel, noKmr) != nullptr) {
                        cout << "[Info] Kamar " << noKmr << " sudah terdaftar.\n";
                    } else {
                        insertParent(hotel, createParent(noKmr, tipe, kap, status));
                        cout << "[Sukses] Kamar berhasil ditambahkan.\n";
                    }
                } else if (sub == 2) {
                    string noKmr;
                    bool ok = false;
                    cout << "Nomor Kamar yang dihapus: "; getline(cin, noKmr);
                    deleteParent(hotel, noKmr, ok);
                    cout << (ok ? "[Sukses] Kamar dan reservasi terkait dihapus.\n"
                                : "[Info] Kamar tidak ditemukan.\n");
                } else if (sub == 3) {
                    string noKmr;
                    cout << "Cari Nomor Kamar: "; getline(cin, noKmr);
                    adrParent p = findParent(hotel, noKmr);
                    if (p != nullptr) {
                        cout << "Ditemukan -> Kamar " << p->info.nomorKamar
                             << " | Tipe: " << p->info.tipeKamar
                             << " | Kapasitas: " << p->info.kapasitas
                             << " | Status: " << p->info.statusKamar << "\n";
                        printChild(p);
                    } else {
                        cout << "[Info] Kamar tidak ditemukan.\n";
                    }
                } else if (sub == 4) {
                    printParent(hotel);
                } else if (sub == 0) {
                    cout << "Kembali ke menu utama.\n";
                } else {
                    cout << "[Info] Pilihan tidak tersedia.\n";
                }
            }
        } else if (pilihan == 2) {
            int sub = -1;
            while (sub != 0) {
                cout << "\n--- Kelola Reservasi ---\n";
                cout << "1. Buat Reservasi\n";
                cout << "2. Cari Reservasi\n";
                cout << "3. Batalkan Reservasi\n";
                cout << "4. Hapus Reservasi\n";
                cout << "5. Proses Check-In\n";
                cout << "6. Selesaikan Reservasi\n";
                cout << "0. Kembali\n";
                cout << "Pilih: ";
                cin >> sub;
                cin.ignore();

                if (sub == 1) {
                    string noKmr, idRsv, idPlg, nama, kontak, periode;
                    cout << "Nomor Kamar tujuan : "; getline(cin, noKmr);
                    adrParent p = findParent(hotel, noKmr);
                    if (p == nullptr) {
                        cout << "[Info] Kamar tidak ditemukan.\n";
                    } else {
                        cout << "ID Reservasi       : "; getline(cin, idRsv);
                        cout << "ID Pelanggan       : "; getline(cin, idPlg);
                        cout << "Nama Pelanggan     : "; getline(cin, nama);
                        cout << "Kontak Pelanggan   : "; getline(cin, kontak);
                        cout << "Periode Menginap   : "; getline(cin, periode);

                        insertChild(p, createChild(idRsv, idPlg, nama, kontak, periode, "Aktif"));
                        cout << "[Sukses] Reservasi ditambahkan ke Kamar " << noKmr << ".\n";
                    }
                } else if (sub == 2) {
                    string idRsv;
                    cout << "Masukkan ID Reservasi: "; getline(cin, idRsv);
                    adrParent pFound = nullptr;
                    adrChild cFound = findChildGlobal(hotel, idRsv, pFound);
                    if (cFound != nullptr && pFound != nullptr) {
                        cout << "Ditemukan di Kamar " << pFound->info.nomorKamar
                             << " -> Tamu: " << cFound->info.namaPelanggan
                             << " | Periode: " << cFound->info.periodeMenginap
                             << " | Status: " << cFound->info.status << "\n";
                    } else {
                        cout << "[Info] ID Reservasi tidak ditemukan.\n";
                    }
                } else if (sub == 3) {
                    string idRsv;
                    bool ok = false;
                    cout << "ID Reservasi yang dibatalkan: "; getline(cin, idRsv);
                    updateStatusReservasi(hotel, idRsv, "Dibatalkan", ok);
                    cout << (ok ? "[Sukses] Status reservasi diubah menjadi Dibatalkan.\n"
                                : "[Info] Reservasi tidak ditemukan.\n");
                } else if (sub == 4) {
                    string noKmr, idRsv;
                    bool ok = false;
                    cout << "Nomor Kamar       : "; getline(cin, noKmr);
                    adrParent p = findParent(hotel, noKmr);
                    if (p == nullptr) {
                        cout << "[Info] Kamar tidak ditemukan.\n";
                    } else {
                        cout << "ID Reservasi dihapus: "; getline(cin, idRsv);
                        deleteChild(p, idRsv, ok);
                        cout << (ok ? "[Sukses] Data reservasi berhasil dihapus.\n"
                                    : "[Info] ID Reservasi tidak ditemukan pada kamar ini.\n");
                    }
                } else if (sub == 5) {
                    string idRsv;
                    bool ok = false;
                    cout << "ID Reservasi Check-In: "; getline(cin, idRsv);
                    updateStatusReservasi(hotel, idRsv, "Check-In", ok);
                    cout << (ok ? "[Sukses] Tamu telah Check-In.\n"
                                : "[Info] Reservasi tidak ditemukan.\n");
                } else if (sub == 6) {
                    string idRsv;
                    bool ok = false;
                    cout << "ID Reservasi yang diselesaikan: "; getline(cin, idRsv);
                    updateStatusReservasi(hotel, idRsv, "Selesai", ok);
                    cout << (ok ? "[Sukses] Reservasi ditandai Selesai.\n"
                                : "[Info] Reservasi tidak ditemukan.\n");
                } else if (sub == 0) {
                    cout << "Kembali ke menu utama.\n";
                } else {
                    cout << "[Info] Pilihan tidak tersedia.\n";
                }
            }
        } else if (pilihan == 3) {
            string noKmr;
            cout << "\nMasukkan Nomor Kamar: ";
            getline(cin, noKmr);
            adrParent p = findParent(hotel, noKmr);
            if (p == nullptr) {
                cout << "[Info] Kamar " << noKmr << " tidak ditemukan.\n";
            } else {
                cout << "Kamar " << p->info.nomorKamar
                     << " | Tipe: " << p->info.tipeKamar
                     << " | Kapasitas: " << p->info.kapasitas
                     << " | Status Kamar: " << p->info.statusKamar << "\n";
                printChild(p);
            }
        } else if (pilihan == 4) {
            printAntreanCheckIn(hotel);
        } else if (pilihan == 5) {
            printRiwayatReservasi(hotel);
        } else if (pilihan == 6) {
            printAll(hotel);
        } else if (pilihan == 0) {
            cout << "Terima kasih telah menggunakan NusantaraStay.\n";
        } else {
            cout << "[Info] Pilihan tidak tersedia.\n";
        }
    }

    return 0;
}
