#include <iostream>
#include <string>
#include <utility>
#ifdef _WIN32
#include <windows.h>
#endif
#include "sequential_container.hpp"
#include "doubly_linked_list.hpp"
#include "singly_linked_list.hpp"

template <typename Container>
void print_container(const Container& c, const std::string& name) {
    std::cout << name << ": ";
    for (auto it = c.begin(); it != c.end(); ++it) {
        std::cout << *it;
        auto next = it;
        ++next;
        if (next != c.end()) std::cout << ", ";
    }
    std::cout << "\n";
}

template <typename Container>
void demonstrate(Container& c, const std::string& name) {
    std::cout << "\n=== " << name << " ===\n";

    for (int i = 0; i < 10; ++i) {
        c.push_back(i);
    }
    std::cout << "После push_back 0..9:\n";
    print_container(c, "Контейнер");
    std::cout << "Размер: " << c.size() << "\n";

    c.erase(6);
    c.erase(4);
    c.erase(2);

    std::cout << "После удаления 3-го, 5-го и 7-го элементов:\n";
    print_container(c, "Контейнер");

    c.insert(0, 10);
    std::cout << "После вставки 10 в начало:\n";
    print_container(c, "Контейнер");

    c.insert(c.size() / 2, 20);
    std::cout << "После вставки 20 в середину:\n";
    print_container(c, "Контейнер");

    c.push_back(30);
    std::cout << "После добавления 30 в конец:\n";
    print_container(c, "Контейнер");
}

int main() {
    #ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    #endif   
    std::cout << "Лабораторная работа №3. Реализация контейнеров.\n";

    SequentialContainer<int> seq;
    demonstrate(seq, "SequentialContainer<int>");

    DoublyLinkedList<int> dlist;
    demonstrate(dlist, "DoublyLinkedList<int>");

    SinglyLinkedList<int> slist;
    demonstrate(slist, "SinglyLinkedList<int>");

    std::cout << "\n Демонстрация семантики перемещения \n";

    SequentialContainer<int> seq2;
    seq2.push_back(100);
    seq2.push_back(200);
    std::cout << "seq2 до перемещения: ";
    print_container(seq2, "seq2");

    SequentialContainer<int> seq3(std::move(seq2));
    std::cout << "seq3 после move-конструктора: ";
    print_container(seq3, "seq3");
    std::cout << "Размер seq2 после move-конструктора: " << seq2.size() << "\n";

    SequentialContainer<int> seq4;
    seq4 = std::move(seq3);
    std::cout << "seq4 после move-присваивания: ";
    print_container(seq4, "seq4");
    std::cout << "Размер seq3 после move-присваивания: " << seq3.size() << "\n";

    DoublyLinkedList<int> dlist2;
    dlist2.push_back(7);
    dlist2.push_back(8);
    DoublyLinkedList<int> dlist3(std::move(dlist2));
    std::cout << "DoublyLinkedList после move-конструктора: ";
    print_container(dlist3, "dlist3");
    std::cout << "Размер dlist2 после move-конструктора: " << dlist2.size() << "\n";

    return 0;
}