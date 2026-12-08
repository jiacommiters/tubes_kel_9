// Tes mandiri, tidak masuk project Code::Blocks (punya main sendiri).
// g++ test_integrasi/test_sirkulasi.cpp tipe_data.cpp kel_2/parent2.cpp kel_2/child2.cpp kel_2/relasi2.cpp -o test
#include <cassert>
#include "../kel_2/relasi2.h"

int main(){
    List_parent2 L;
    create_list_parent2(L);
    adr_parent2 A = alokasi_parent2({"A1", "Ani", "Bandung"});
    adr_parent2 B = alokasi_parent2({"A2", "Budi", "Bogor"});
    insert_last_parent2(L, A);
    insert_last_parent2(L, B);

    elm_child3 buku{{"B1", 4}};
    elm_child3 habis{{"B2", 0}};

    assert(pinjam_buku(nullptr, &buku, "P1", 1) != "");
    assert(pinjam_buku(A, nullptr, "P1", 1) != "");
    assert(pinjam_buku(A, &habis, "P1", 1) != "" && habis.info.stok == 0);
    assert(pinjam_buku(A, &buku, "P1", 1) == "" && buku.info.stok == 3);
    assert(pinjam_buku(A, &buku, "P1", 1) != "" && buku.info.stok == 3);
    assert(pinjam_buku(A, &buku, "P2", 1) == "");
    assert(pinjam_buku(A, &buku, "P3", 1) == "");
    assert(pinjam_buku(A, &buku, "P4", 1) != "" && buku.info.stok == 1);

    assert(kembalikan_buku(A, "P9", 5) == -1);
    assert(kembalikan_buku(A, "P1", 0) == -1);
    assert(kembalikan_buku(A, "P1", 8) == 0 && buku.info.stok == 2);
    assert(kembalikan_buku(A, "P1", 8) == -1 && buku.info.stok == 2);
    assert(kembalikan_buku(A, "P2", 10) == 2 * DENDA_PER_HARI && buku.info.stok == 3);
    assert(pinjam_buku(A, &buku, "P4", 10) == "" && buku.info.stok == 2);

    // P3 dan P4 belum kembali, P1 dan P2 tidak boleh dihitung dua kali
    hapus_anggota(L, A);
    assert(A == nullptr && buku.info.stok == 4);
    assert(L.first == B && B->next == nullptr);
    hapus_anggota(L, B);
    assert(L.first == nullptr);

    cout << "OK" << endl;
}
