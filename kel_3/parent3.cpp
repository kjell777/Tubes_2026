#include "parent3.h"
#include "child3.h"

void create_list_parent3(List_parent3 &L) {
    L.first = nullptr;
}

adr_parent3 alokasi_parent3(info_parent3 x) {
    adr_parent3 P = new elm_parent3;
    P->info = x;
    P->pasien = nullptr;
    P->next = nullptr;
    create_list_child3(P->child);
    return P;
}

void insert_last_parent3(List_parent3 &L, adr_parent3 P) {
    if (L.first == nullptr) {
        L.first = P;
    } else {
        adr_parent3 Q = L.first;
        while (Q->next != nullptr) {
            Q = Q->next;
        }
        Q->next = P;
    }
}

void delete_first_parent3(List_parent3 &L, adr_parent3 &P) {
    if (L.first == nullptr) {
        P = nullptr;
    } else {
        P = L.first;
        L.first = P->next;
        P->next = nullptr;
    }
}

void delete_last_parent3(List_parent3 &L, adr_parent3 &P) {
    if (L.first == nullptr) {
        P = nullptr;
    } else if (L.first->next == nullptr) {
        P = L.first;
        L.first = nullptr;
    } else {
        adr_parent3 Q = L.first;
        while (Q->next->next != nullptr) {
            Q = Q->next;
        }
        P = Q->next;
        Q->next = nullptr;
    }
}

void delete_parent3(List_parent3 &L, adr_parent3 &P) {
    if (P == nullptr || L.first == nullptr) {
        P = nullptr;
    } else if (P == L.first) {
        delete_first_parent3(L, P);
    } else {
        adr_parent3 Q = L.first;
        while (Q->next != nullptr && Q->next != P) {
            Q = Q->next;
        }
        if (Q->next == P) {
            Q->next = P->next;
            P->next = nullptr;
        } else {
            P = nullptr;
        }
    }
}

void print_list_parent3(List_parent3 L, bool all) {
    if (L.first == nullptr) {
        cout << "List Resep kosong" << endl;
    } else {
        adr_parent3 P = L.first;
        while (P != nullptr) {
            print_data(P->info, all);
            if (all) {
                if (P->pasien == nullptr) {
                    cout << "   Pasien: -" << endl;
                } else {
                    cout << "   Pasien: " << P->pasien->info.id << endl;
                }
                print_list_child3(P->child, true);
                cout << "   Total Biaya: " << total_biaya_resep3(P) << endl;
            }
            P = P->next;
        }
    }
}

adr_parent3 find_element_parent3(List_parent3 L, info_parent3 x) {
    adr_parent3 P = L.first;
    while (P != nullptr && P->info.id != x.id) {
        P = P->next;
    }
    return P;
}

void add_child3(adr_parent3 &R, adr_child3 K) {
    if (R != nullptr && K != nullptr) {
        insert_last_child3(R->child, K);
    }
}

void remove_child3(adr_parent3 &R, adr_child3 &K) {
    if (R == nullptr) {
        K = nullptr;
    } else {
        delete_child3(R->child, K);
    }
}

int total_biaya_resep3(adr_parent3 R) {
    int total = 0;
    adr_child3 C = R->child.first;
    while (C != nullptr) {
        total = total + C->info.harga * C->info.jumlah;
        C = C->next;
    }
    return total;
}
