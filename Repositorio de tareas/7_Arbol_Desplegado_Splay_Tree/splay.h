#ifndef SPLAY_H
#define SPLAY_H

#include <string>
#include <sstream>
#include <stdexcept>

using namespace std;

template <class T> class SplayTree;

template <class T>
class TreeNode {
private:
    T value;
    TreeNode *left, *right, *parent;

public:
    TreeNode(T);
    void removeChilds();
    void preorder(stringstream&) const;
    void inorder(stringstream&) const;
    void print_tree(stringstream&) const;

    friend class SplayTree<T>;
};

template <class T>
TreeNode<T>::TreeNode(T val) : value(val), left(0), right(0), parent(0) {}

template <class T>
void TreeNode<T>::removeChilds() {
    if (left != 0) {
        left->removeChilds();
        delete left;
        left = 0;
    }

    if (right != 0) {
        right->removeChilds();
        delete right;
        right = 0;
    }
}

template <class T>
void TreeNode<T>::preorder(stringstream& aux) const {
    if (aux.tellp() != 1) {
        aux << " ";
    }

    aux << value;

    if (left != 0) {
        left->preorder(aux);
    }

    if (right != 0) {
        right->preorder(aux);
    }
}

template <class T>
void TreeNode<T>::inorder(stringstream& aux) const {
    if (left != 0) {
        left->inorder(aux);
    }

    if (aux.tellp() != 1) {
        aux << " ";
    }

    aux << value;

    if (right != 0) {
        right->inorder(aux);
    }
}

template <class T>
void TreeNode<T>::print_tree(stringstream& aux) const {
    if (parent != 0) {
        aux << "\n node " << value;
        aux << " parent " << parent->value;
    } else {
        aux << "\n root " << value;
    }

    if (left != 0) {
        aux << " left " << left->value;
    }

    if (right != 0) {
        aux << " right " << right->value;
    }

    aux << "\n";

    if (left != 0) {
        left->print_tree(aux);
    }

    if (right != 0) {
        right->print_tree(aux);
    }
}

template <class T>
class SplayTree {
private:
    TreeNode<T>* root;

    void rotate(TreeNode<T>*);
    void splay(TreeNode<T>*);

public:
    SplayTree();
    ~SplayTree();

    void add(T);
    bool find(T);
    void remove(T);

    string inorder() const;
    string preorder() const;
    string print_tree() const;
};

template <class T>
SplayTree<T>::SplayTree() : root(0) {}

template <class T>
SplayTree<T>::~SplayTree() {
    if (root != 0) {
        root->removeChilds();
        delete root;
        root = 0;
    }
}

template <class T>
void SplayTree<T>::rotate(TreeNode<T>* actual) {
    TreeNode<T> *pa = actual->parent;
    TreeNode<T> *ga = pa->parent;

    if (pa->left == actual) {
        pa->left = actual->right;

        if (actual->right != 0) {
            actual->right->parent = pa;
        }

        actual->right = pa;
    } else {
        pa->right = actual->left;

        if (actual->left != 0) {
            actual->left->parent = pa;
        }

        actual->left = pa;
    }

    pa->parent = actual;
    actual->parent = ga;

    if (ga == 0) {
        root = actual;
    } else if (ga->left == pa) {
        ga->left = actual;
    } else {
        ga->right = actual;
    }
}

template <class T>
void SplayTree<T>::splay(TreeNode<T>* actual) {
    while (actual->parent != 0) {
        TreeNode<T> *pa = actual->parent;
        TreeNode<T> *ga = pa->parent;

        if (ga == 0) {
            rotate(actual);
        } else if (ga->left == pa && pa->left == actual) {
            rotate(pa);
            rotate(actual);
        } else if (ga->right == pa && pa->right == actual) {
            rotate(pa);
            rotate(actual);
        } else {
            rotate(actual);
            rotate(actual);
        }
    }
}

template <class T>
void SplayTree<T>::add(T val) {
    if (root == 0) {
        root = new TreeNode<T>(val);
        return;
    }

    TreeNode<T> *actual = root;
    TreeNode<T> *anterior = 0;

    while (actual != 0) {
        anterior = actual;

        if (val == actual->value) {
            splay(actual);
            throw invalid_argument("Duplicate");
        }

        if (val < actual->value) {
            actual = actual->left;
        } else {
            actual = actual->right;
        }
    }

    TreeNode<T> *nuevo = new TreeNode<T>(val);
    nuevo->parent = anterior;

    if (val < anterior->value) {
        anterior->left = nuevo;
    } else {
        anterior->right = nuevo;
    }

    splay(nuevo);
}

template <class T>
bool SplayTree<T>::find(T val) {
    TreeNode<T> *actual = root;
    TreeNode<T> *anterior = 0;

    while (actual != 0) {
        anterior = actual;

        if (actual->value == val) {
            splay(actual);
            return true;
        }

        if (val < actual->value) {
            actual = actual->left;
        } else {
            actual = actual->right;
        }
    }

    if (anterior != 0) {
        splay(anterior);
    }

    return false;
}

template <class T>
void SplayTree<T>::remove(T val) {
    TreeNode<T> *actual = root;

    while (actual != 0 && actual->value != val) {
        if (val < actual->value) {
            actual = actual->left;
        } else {
            actual = actual->right;
        }
    }

    if (actual == 0) {
        throw out_of_range("No such element");
    }

    if (actual->left != 0 && actual->right != 0) {
        TreeNode<T> *suc = actual->right;

        while (suc->left != 0) {
            suc = suc->left;
        }

        actual->value = suc->value;
        actual = suc;
    }

    TreeNode<T> *hijo = actual->left;

    if (hijo == 0) {
        hijo = actual->right;
    }

    TreeNode<T> *pa = actual->parent;

    if (hijo != 0) {
        hijo->parent = pa;
    }

    if (pa == 0) {
        root = hijo;
    } else if (pa->left == actual) {
        pa->left = hijo;
    } else {
        pa->right = hijo;
    }

    delete actual;

    if (pa != 0) {
        splay(pa);
    }
}

template <class T>
string SplayTree<T>::inorder() const {
    stringstream aux;

    aux << "[";

    if (root != 0) {
        root->inorder(aux);
    }

    aux << "]";
    return aux.str();
}

template <class T>
string SplayTree<T>::preorder() const {
    stringstream aux;

    aux << "[";

    if (root != 0) {
        root->preorder(aux);
    }

    aux << "]";
    return aux.str();
}

template <class T>
string SplayTree<T>::print_tree() const {
    stringstream aux;

    if (root != 0) {
        root->print_tree(aux);
    }

    return aux.str();
}

#endif