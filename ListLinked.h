#ifndef LISTLINKED_H
#define LISTLINKED_H

#include <ostream>
#include <stdexcept>
#include "List.h"
#include "Node.h"

template <typename T>
class ListLinked : public List<T> {
private:
    Node<T>* first;  
    int n;            

public:
    ListLinked() {
        first = nullptr;
        n = 0;
    }

    ~ListLinked() override {
        while (first != nullptr) {
            Node<T>* aux = first->next;
            delete first;
            first = aux;
        }
    }

    void insert(int pos, T e) override {
        if (pos < 0 || pos > n)
            throw std::out_of_range("insert: posicion fuera de rango");

        if (pos == 0) {
            first = new Node<T>(e, first);
        } else {
            Node<T>* prev = first;
            for (int i = 0; i < pos - 1; i++) {
                prev = prev->next;
            }
            prev->next = new Node<T>(e, prev->next);
        }

        n++;
    }
    void append(T e) override {
        insert(n, e);
    }

    void prepend(T e) override {
        insert(0, e);
    }

    T remove(int pos) override {
        if (pos < 0 || pos >= n)
            throw std::out_of_range("remove: posicion fuera de rango");

        Node<T>* to_delete;
        T value;

        if (pos == 0) {
            to_delete = first;
            first = first->next;
        } else {
            Node<T>* prev = first;
            for (int i = 0; i < pos - 1; i++) {
                prev = prev->next;
            }
            to_delete = prev->next;
            prev->next = to_delete->next;
        }

        value = to_delete->data;
        delete to_delete;
        n--;

        return value;
    }

    T get(int pos) override {
        if (pos < 0 || pos >= n)
            throw std::out_of_range("get: posicion fuera de rango");

        Node<T>* current = first;
        for (int i = 0; i < pos; i++) {
            current = current->next;
        }
        return current->data;
    }

    T operator[](int pos) {
        return get(pos);
    }

    int search(T e) override {
        Node<T>* current = first;
        int index = 0;

        while (current != nullptr) {
            if (current->data == e)
                return index;
            current = current->next;
            index++;
        }

        return -1;
    }

    bool empty() override {
        return n == 0;
    }

    int size() override {
        return n;
    }
    friend std::ostream& operator<<(std::ostream &out, const ListLinked<T> &list) {
        out << "[";
        Node<T>* current = list.first;
        while (current != nullptr) {
            out << current->data;
            if (current->next != nullptr)
                out << ", ";
            current = current->next;
        }
        out << "]";
        return out;
    }
};

#endif

