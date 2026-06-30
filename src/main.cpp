#include <iostream>
#include <vector>
#include <tuple>
#include <exception>
// Menyertakan header dari liboqs-cpp
#include "oqs_cpp.hpp"

using namespace std;
using namespace oqs;

int main() {
    try {
        // Menginisialisasi KEM dengan algoritma spesifik proyek
        KeyEncapsulation kem("ML-KEM-1024");
        cout << "[Sistem] Algoritma diinisialisasi: " << kem.get_details().name << endl;

        // ================= SISI SERVER (LTI) =================
        cout << "\n[Server] Membuat pasangan kunci PQC..." << endl;
        bytes public_key = kem.generate_keypair();
        // Secret key tersimpan aman di dalam objek 'kem'
        cout << "[Server] Public Key berhasil dibuat dan dikirim ke Klien." << endl;

        // ================= SISI KLIEN (Bank) =================
        cout << "\n[Klien] Menerima Public Key Server." << endl;
        cout << "[Klien] Mengenkapuslasi Shared Secret..." << endl;
        bytes ciphertext, client_shared_secret;
        
        // Klien menggunakan Public Key Server untuk membungkus kunci rahasia
        tie(ciphertext, client_shared_secret) = kem.encap_secret(public_key);
        cout << "[Klien] Ciphertext dikirim kembali ke Server." << endl;

        // ================= SISI SERVER (LTI) =================
        cout << "\n[Server] Menerima Ciphertext dari Klien." << endl;
        cout << "[Server] Mendekapsulasi Ciphertext untuk membuka Shared Secret..." << endl;
        
        // Server membuka bungkusan menggunakan Secret Key-nya sendiri
        bytes server_shared_secret = kem.decap_secret(ciphertext);

        // ================= VERIFIKASI =================
        cout << "\n=============================================" << endl;
        if (client_shared_secret == server_shared_secret) {
            cout << "[SUKSES] Kunci PQC Identik pada Server dan Klien!" << endl;
            cout << "[INFO] Panjang kunci: " << server_shared_secret.size() << " bytes." << endl;
        } else {
            cout << "[GAGAL] Pertukaran Kunci tidak cocok!" << endl;
        }
        cout << "=============================================" << endl;

    } catch (exception& e) {
        cerr << "Terjadi kesalahan: " << e.what() << endl;
    }

    return 0;
}
