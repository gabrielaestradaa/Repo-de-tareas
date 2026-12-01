#ifndef DLIST_H
#define DLIST_H

#include <string>
#include <sstream>

using namespace std;

template <class T> class DList;

template <class T>
class DLink {
private:
    DLink(T);
    DLink(T, DLink<T>*, DLink<T>*);

    T value;
    DLink<T>* previous;
    DLink<T>* next;

    friend class DList<T>;
};

template <class T>
DLink<T>::DLink(T val) : value(val), previous(0), next(0) {}

template <class T>
DLink<T>::DLink(T val, DLink<T>* prev, DLink<T>* nxt)
    : value(val), previous(prev), next(nxt) {}

template <class T>
class DList {
public:
    DList();
    ~DList();

    void insertion(T);
    int search(T) const;
    void update(int, T);
    T deleteAt(int);

    string toStringForward() const;
    string toStringBackward() const;

    bool empty() const;
    void clear();

private:
    DLink<T>* head;
    DLink<T>* tail;
    int size;
};

template <class T>
DList<T>::DList() : head(0), tail(0), size(0) {}

template <class T>
DList<T>::~DList() {
    clear();
}

template <class T>
bool DList<T>::empty() const {
    return (head == 0);
}

template <class T>
void DList<T>::clear() {
    DLink<T>* p;
    DLink<T>* q;

    p = head;

    while (p != 0) {
        q = p->next;
        delete p;
        p = q;
    }

    head = 0;
    tail = 0;
    size = 0;
}

template <class T>
void DList<T>::insertion(T val) {
    DLink<T>* newLink;

    newLink = new DLink<T>(val);

    if (empty()) {
        head = newLink;
        tail = newLink;
    }
    else {
        tail->next = newLink;
        newLink->previous = tail;
        tail = newLink;
    }

    size++;
}

template <class T>
int DList<T>::search(T val) const {
    DLink<T>* p;
    int pos;

    p = head;
    pos = 0;

    while (p != 0) {
        if (p->value == val) {
            return pos;
        }

        p = p->next;
        pos++;
    }

    return -1;
}

template <class T>
void DList<T>::update(int index, T val) {
    DLink<T>* p;
    int pos;

    if (index < 0 || index >= size) {
        return;
    }

    p = head;
    pos = 0;

    while (pos != index) {
        p = p->next;
        pos++;
    }

    p->value = val;
}

template <class T>
T DList<T>::deleteAt(int index) {
    DLink<T>* p;
    T val;
    int pos;

    if (index < 0 || index >= size) {
        return T();
    }

    if (index == 0) {
        p = head;
        val = p->value;

        if (head == tail) {
            head = 0;
            tail = 0;
        }
        else {
            head = head->next;
            head->previous = 0;
        }

        delete p;
    }
    else if (index == size - 1) {
        p = tail;
        val = p->value;

        tail = tail->previous;
        tail->next = 0;

        delete p;
    }
    else {
        p = head;
        pos = 0;

        while (pos != index) {
            p = p->next;
            pos++;
        }

        val = p->value;

        p->previous->next = p->next;
        p->next->previous = p->previous;

        delete p;
    }

    size--;

    return val;
}

template <class T>
string DList<T>::toStringForward() const {
    stringstream aux;
    DLink<T>* p;

    p = head;
    aux << "[";

    while (p != 0) {
        aux << p->value;

        if (p->next != 0) {
            aux << ", ";
        }

        p = p->next;
    }

    aux << "]";

    return aux.str();
}

template <class T>
string DList<T>::toStringBackward() const {
    stringstream aux;
    DLink<T>* p;

    p = tail;
    aux << "[";

    while (p != 0) {
        aux << p->value;

        if (p->previous != 0) {
            aux << ", ";
        }

        p = p->previous;
    }

    aux << "]";

    return aux.str();
}

#endif