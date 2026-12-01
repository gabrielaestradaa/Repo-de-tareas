#ifndef LIST_H
#define LIST_H

#include <string>
#include <sstream>

using namespace std;

template <class T> class List;

template <class T>
class Link {
private:
    Link(T);
    Link(T, Link<T>*);

    T value;
    Link<T> *next;

    friend class List<T>;
};

template <class T>
Link<T>::Link(T val) : value(val), next(0) {}

template <class T>
Link<T>::Link(T val, Link<T>* nxt) : value(val), next(nxt) {}

template <class T>
class List {
public:
    List();
    ~List();

    void insertion(T);
    int search(T) const;
    void update(int, T);
    T deleteAt(int);
    bool empty() const;
    void clear();
    string toString() const;

private:
    Link<T> *head;
    int size;
};

template <class T>
List<T>::List() : head(0), size(0) {}

template <class T>
List<T>::~List() {
    clear();
}

template <class T>
bool List<T>::empty() const {
    return (head == 0);
}

template <class T>
void List<T>::clear() {
    Link<T> *p, *q;
    p = head;

    while (p != 0) {
        q = p->next;
        delete p;
        p = q;
    }

    head = 0;
    size = 0;
}

template <class T>
void List<T>::insertion(T val) {
    Link<T> *newLink, *p;
    newLink = new Link<T>(val);

    if (empty()) {
        head = newLink;
    }
    else {
        p = head;

        while (p->next != 0) {
            p = p->next;
        }

        p->next = newLink;
    }

    size++;
}

template <class T>
int List<T>::search(T val) const {
    Link<T> *p;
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
void List<T>::update(int index, T val) {
    Link<T> *p;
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
T List<T>::deleteAt(int index) {
    Link<T> *p, *q;
    T val;
    int pos;

    if (index < 0 || index >= size) {
        return T();
    }

    if (index == 0) {
        p = head;
        head = p->next;
        val = p->value;

        delete p;
        size--;

        return val;
    }

    p = head;
    pos = 0;

    while (pos != index - 1) {
        p = p->next;
        pos++;
    }

    q = p->next;
    p->next = q->next;
    val = q->value;

    delete q;
    size--;

    return val;
}

template <class T>
string List<T>::toString() const {
    stringstream aux;
    Link<T> *p;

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

#endif