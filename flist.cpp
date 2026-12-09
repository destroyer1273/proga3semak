#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <windows.h>
using namespace std;


struct Node{
    int value;
    Node* next = nullptr;

};
struct FList{
    Node* head= nullptr;
    void FPUSH_FORWARD(int value) {
        Node* newNode = new Node();
        newNode->value = value;
        newNode->next = head;
        head = newNode;
    }
    void FPUSH_BACK(int value) {
        Node* newNode = new Node();
        newNode->value = value;
        if(head == nullptr) {
            head = newNode;
            return;
        }
        Node* current = head;
        while(current->next != nullptr) {
            current = current->next;
        }
        current->next = newNode;
    }
    void FDELETE_FORWARD() {
        if(head==nullptr) return;
        Node* temp = head;
        head = head->next;
        delete temp;
    }
    void FDELETE_BACK() {
        if (head==nullptr) return;

        if (head->next == nullptr) {
            delete head;
            head = nullptr;
            return;
        }
        Node* current = head;
        while(current->next->next!= nullptr){
            current = current->next;
        }
        delete current->next;
        current->next = nullptr;
    }
    int FREAD_FORWARD(){
        if(head != nullptr) return head->value;
    }
    int FREAD_BACK() {
        Node* current = head;
        while(current->next!= nullptr) {
            current = current->next;
        }
        return current->value;
    }
    void FDELETE_VALUE(int value) {
        if(head == nullptr) return;
        Node* current = head;
        while(current->next!=nullptr) {
            if(current->next->value == value){
                Node* temp = current->next->next;
                delete current->next;
                current->next = temp;
            }
            current = current->next;
        }
    }
    void FDELETE_VALUE(int value) {
        while (head != nullptr && head->value == value) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
        if (head == nullptr) return;
        Node* current = head;
        while (current->next != nullptr) {
            if (current->next->value == value) {
                Node* temp = current->next;      
                current->next = temp->next;      
                delete temp;                     
            } else {
                current = current->next;            
            }
        }
    }
    Node* FSEARCH(int value) {
        Node* current = head;
        while (current != nullptr) {
            if (current->value == value) {
                return current; 
            }
            current = current->next;
        }
        return nullptr;
    }
};
void printList(Node* head) {
    Node* current = head;
    while (current != nullptr) {
        cout << current->value << " -> ";
        current = current->next;
    }
    cout << "NULL" << endl;
}

struct DNode{
    int value;
    DNode* prev;
    DNode* next;
};
struct DList{
    DNode* head = nullptr;
    DNode* tail = nullptr;
    void DPUSH_HEAD(int value) {
        if(head == nullptr) {
            DNode* newNode = new DNode;
            newNode->value = value;
            newNode->prev = nullptr;
            newNode->next = nullptr;
            head = newNode;
        } else {
            DNode* newNode = new DNode;
            newNode->value = value;
            newNode->next = head;
            newNode->prev = nullptr;
            head->prev = newNode;
            head = newNode;
        }
    }
    void DPOP_HEAD
}
int main() {
    SetConsoleOutputCP(CP_UTF8); 
    SetConsoleCP(CP_UTF8);   
    FList list;

    // 1. Добавляем элементы: 10, 20, 30
    // После push_forward(10): [10]
    // После push_forward(20): [20] -> [10]
    // После push_forward(30): [30] -> [20] -> [10]
    list.FPUSH_FORWARD(10);
    list.FPUSH_FORWARD(20);
    list.FPUSH_FORWARD(30);

    cout << "Исходный список: ";
    printList(list.head);

    // 2. Удаляем последний элемент (должен удалиться 10)
    list.FDELETE_BACK();

    cout << "После удаления хвоста: ";
    printList(list.head);

    // 3. Проверка чтения хвоста (теперь хвост — это 20)
    if (list.head != nullptr) {
        cout << "Текущий хвост (последний элемент): " << list.FREAD_BACK() << endl;
    }

    return 0;
}