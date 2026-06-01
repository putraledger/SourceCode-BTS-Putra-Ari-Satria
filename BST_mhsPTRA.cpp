#include <iostream>
#include <string>
#include <iomanip>
using namespace std;


struct Mahasiswa {
    long long nim;          
    string nama;
};

struct Node {
    Mahasiswa data;
    Node *left;
    Node *right;
};

Node* buatNode(long long nim, string nama) {
    Node *baru = new Node;
    baru->data.nim = nim;
    baru->data.nama = nama;
    baru->left = NULL;
    baru->right = NULL;
    return baru;
}

Node* insert(Node *root, long long nim, string nama) {
    if (root == NULL) {
        return buatNode(nim, nama);
    }
    if (nim < root->data.nim) {
        root->left = insert(root->left, nim, nama);
    } else if (nim > root->data.nim) {
        root->right = insert(root->right, nim, nama);
    } else {
        cout << "NIM sudah ada! Data tidak ditambahkan.\n";
    }
    return root;
}

Node* cari(Node *root, long long nim) {
    if (root == NULL || root->data.nim == nim) {
        return root;
    }
    if (nim < root->data.nim) {
        return cari(root->left, nim);
    }
    return cari(root->right, nim);
}

Node* cariMin(Node *root) {
    Node *current = root;
    while (current && current->left != NULL) {
        current = current->left;
    }
    return current;
}

Node* hapus(Node *root, long long nim) {
    if (root == NULL) {
        cout << "NIM tidak ditemukan!\n";
        return root;
    }
    if (nim < root->data.nim) {
        root->left = hapus(root->left, nim);
    } else if (nim > root->data.nim) {
        root->right = hapus(root->right, nim);
    } else {
        if (root->left == NULL) {       
            Node *temp = root->right;
            delete root;
            cout << "Data berhasil dihapus.\n";
            return temp;
        } else if (root->right == NULL) { 
            Node *temp = root->left;
            delete root;
            cout << "Data berhasil dihapus.\n";
            return temp;
        }
        Node *temp = cariMin(root->right);
        root->data = temp->data;  
        root->right = hapus(root->right, temp->data.nim);
        cout << "Data berhasil dihapus.\n";
    }
    return root;
}

void inorder(Node *root) {
    if (root != NULL) {
        inorder(root->left);
        cout << "NIM : " << root->data.nim 
             << " | Nama : " << root->data.nama << endl;
        inorder(root->right);
    }
}

void preorder(Node *root) {
    if (root != NULL) {
        cout << "NIM : " << root->data.nim 
             << " | Nama : " << root->data.nama << endl;
        preorder(root->left);
        preorder(root->right);
    }
}

void postorder(Node *root) {
    if (root != NULL) {
        postorder(root->left);
        postorder(root->right);
        cout << "NIM : " << root->data.nim 
             << " | Nama : " << root->data.nama << endl;
    }
}

int hitungNode(Node *root) {
    if (root == NULL) return 0;
    return 1 + hitungNode(root->left) + hitungNode(root->right);
}

void tampilkanMenu() {
    cout << "\n====================================\n";
    cout << "      SISTEM DATA MAHASISWA (BST)\n";
    cout << "====================================\n";
    cout << "1. Tambah Data Mahasiswa\n";
    cout << "2. Cari Data Mahasiswa\n";
    cout << "3. Hapus Data Mahasiswa\n";
    cout << "4. Tampilkan Traversal Inorder\n";
    cout << "5. Tampilkan Traversal Preorder\n";
    cout << "6. Tampilkan Traversal Postorder\n";
    cout << "7. Hitung Jumlah Data\n";
    cout << "0. Keluar\n";
    cout << "Pilihan : ";
}

int main() {
    Node *root = NULL;
    int pilihan;
    long long nim;
    string nama;
    
    do {
        tampilkanMenu();
        cin >> pilihan;
        cin.ignore(); 
        
        switch(pilihan) {
            case 1:
                cout << "Masukkan NIM : ";
                cin >> nim;
                cin.ignore();
                cout << "Masukkan Nama : ";
                getline(cin, nama);
                root = insert(root, nim, nama);
                cout << "Data berhasil ditambahkan.\n";
                break;
            case 2:
                cout << "Masukkan NIM yang dicari : ";
                cin >> nim;
                {
                    Node *hasil = cari(root, nim);
                    if (hasil != NULL) {
                        cout << "Data ditemukan:\n";
                        cout << "NIM  : " << hasil->data.nim << endl;
                        cout << "Nama : " << hasil->data.nama << endl;
                    } else {
                        cout << "Data dengan NIM " << nim << " tidak ditemukan.\n";
                    }
                }
                break;
            case 3:
                cout << "Masukkan NIM yang akan dihapus : ";
                cin >> nim;
                root = hapus(root, nim);
                break;
            case 4:
                if (root == NULL)
                    cout << "BST kosong, tidak ada data.\n";
                else {
                    cout << "\n--- Traversal Inorder (Terurut NIM) ---\n";
                    inorder(root);
                }
                break;
            case 5:
                if (root == NULL)
                    cout << "BST kosong, tidak ada data.\n";
                else {
                    cout << "\n--- Traversal Preorder ---\n";
                    preorder(root);
                }
                break;
            case 6:
                if (root == NULL)
                    cout << "BST kosong, tidak ada data.\n";
                else {
                    cout << "\n--- Traversal Postorder ---\n";
                    postorder(root);
                }
                break;
            case 7:
                cout << "Jumlah node (data mahasiswa) : " << hitungNode(root) << endl;
                break;
            case 0:
                cout << "Terima kasih telah menggunakan program.\n";
                break;
            default:
                cout << "Pilihan tidak valid!\n";
        }
    } while (pilihan != 0);
    
    return 0;
}