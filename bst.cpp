#include <iostream>
#include "bst.h"
using namespace std;

void createBST(adrNode &root) {
    root = NULL;
}

adrNode newNode(string resi, string idKurir, int status) {
    adrNode n = new Node;
    n->resi = resi;
    n->idKurir = idKurir;
    n->status = status;
    n->left = NULL;
    n->right = NULL;
    return n;
}

void insertBST(adrNode &root, adrNode n) {
    if (root == NULL) {
        root = n;
    } else if (n->resi < root->resi) {
        insertBST(root->left, n);
    } else if (n->resi > root->resi) {
        insertBST(root->right, n);
    }
}

adrNode searchBST(adrNode root, string resi) {
    adrNode ketemu = NULL;
    if (root != NULL) {
        if (resi == root->resi) {
            ketemu = root;
        } else if (resi < root->resi) {
            ketemu = searchBST(root->left, resi);
        } else {
            ketemu = searchBST(root->right, resi);
        }
    }
    return ketemu;
}

void deleteBST(adrNode &root, string resi) {
    if (root != NULL) {
        if (resi < root->resi) {
            deleteBST(root->left, resi);
        } else if (resi > root->resi) {
            deleteBST(root->right, resi);
        } else {
            adrNode hapus = root;
            if (root->left == NULL && root->right == NULL) {
                root = NULL;
                delete hapus;
            } else if (root->left == NULL) {
                root = root->right;
                delete hapus;
            } else if (root->right == NULL) {
                root = root->left;
                delete hapus;
            } else {
                adrNode pengganti = minNode(root->right);
                string resiGanti = pengganti->resi;
                root->resi = pengganti->resi;
                root->idKurir = pengganti->idKurir;
                root->status = pengganti->status;
                deleteBST(root->right, resiGanti);
            }
        }
    }
}

adrNode minNode(adrNode root) {
    adrNode p = root;
    while (p != NULL && p->left != NULL) {
        p = p->left;
    }
    return p;
}

adrNode maxNode(adrNode root) {
    adrNode p = root;
    while (p != NULL && p->right != NULL) {
        p = p->right;
    }
    return p;
}

void inOrder(adrNode root) {
    if (root != NULL) {
        inOrder(root->left);
        cout << root->resi << " ";
        inOrder(root->right);
    }
}

void preOrder(adrNode root) {
    if (root != NULL) {
        cout << root->resi << " ";
        preOrder(root->left);
        preOrder(root->right);
    }
}

void postOrder(adrNode root) {
    if (root != NULL) {
        postOrder(root->left);
        postOrder(root->right);
        cout << root->resi << " ";
    }
}

int tinggiBST(adrNode root) {
    int tinggi = 0;
    if (root != NULL) {
        int kiri = tinggiBST(root->left);
        int kanan = tinggiBST(root->right);
        if (kiri > kanan) {
            tinggi = kiri + 1;
        } else {
            tinggi = kanan + 1;
        }
    }
    return tinggi;
}

int jumlahNode(adrNode root) {
    int total = 0;
    if (root != NULL) {
        total = 1 + jumlahNode(root->left) + jumlahNode(root->right);
    }
    return total;
}
