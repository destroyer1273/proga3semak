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
            tail = newNode;
        } else {
            DNode* newNode = new DNode;
            newNode->value = value;
            newNode->next = head;
            newNode->prev = nullptr;
            head->prev = newNode;
            head = newNode;
        }
    }
    void DPUSH_TAIL(int value) {
        if(head==nullptr) {
            DNode* newNode = new DNode;
            newNode->value = value;
            newNode->prev = nullptr;
            newNode->next = nullptr;
            head = newNode;
            tail = newNode;
        } else {
            DNode* newNode = new DNode;
            newNode->value = value;
            tail->next = newNode;
            newNode->prev = tail;
            newNode->next = nullptr;
            tail = newNode;
        }
    }
    void DINSERT(int value, int index) {
        if (index == 0) {
            DPUSH_HEAD(value);
            return;
        }
        DNode* current = head;
        int counter = 0;
        while (current != nullptr && counter < index) {
            current = current->next;
            counter++;
        }
        if (current == nullptr && counter == index) {
            DPUSH_TAIL(value); 
            return;
        }
        if (current != nullptr) {
            DNode* prev = current->prev;
            DNode* newNode = new DNode();
            newNode->value = value;

            // Настраиваем 4 стрелочки
            newNode->next = current;
            newNode->prev = prev;
            
            prev->next = newNode;
            current->prev = newNode;
        } else {
            cout << "Индекс выходит за границы списка" << endl;
        }
    }   
    void DREMOVE(int index) {
        if (head == nullptr) return;
        if (index == 0) {
            DPOP_HEAD(); 
            return;
        }
        DNode* current = head;
        int counter = 0;
        while (current != nullptr && counter < index) {
            current = current->next;
            counter++;
        }
        if (current == nullptr) {
            cout << "Индекс выходит за границы списка" << endl;
            return;
        }
        if (current->next == nullptr) {
            DPOP_TAIL(); 
            return;
        }
        DNode* prevNode = current->prev;
        DNode* nextNode = current->next;
        prevNode->next = nextNode;
        nextNode->prev = prevNode; 
        delete current;
    }
    void DPOP_HEAD() {
        if (head == nullptr) return;
        DNode* temp = head;
        head = head->next;
        if (head != nullptr) {
            head->prev = nullptr;
        } else {
            tail = nullptr;
        }
        delete temp;
    }
    void DPOP_TAIL() {
        if (tail == nullptr) return; 
        DNode* temp = tail; 
        tail = tail->prev;
        if (tail != nullptr) {
            tail->next = nullptr;
        } else {
            head = nullptr;
        }
        delete temp;
    }
    int DGET_AT(int index) {
        DNode* current = head;
        int i = 0;
        while (current != nullptr) {
            if (i == index) return current->value;
            current = current->next;
            i++;
        }
        return -1;
    }
    int getFirst() {
        if (head != nullptr) return head->value;
        return -1;
    }
    int getLast() {
        if (tail != nullptr) return tail->value;
        return -1;
    }
    DNode* DSEARCH(int value) {
        DNode* current = head;
        while (current != nullptr) {
            if (current->value == value) {
                return current;
            }
            current = current->next;
        }
        return nullptr;
    }
    void DREMOVE_VALUE(int value) {
        DNode* target = DSEARCH(value);
        if (target == nullptr) return;
        if (target->prev != nullptr) {
            target->prev->next = target->next;
        } else {
            head = target->next;
        }
        if (target->next != nullptr) {
            target->next->prev = target->prev;
        } else {
            tail = target->prev;
        }
        delete target;
    }
};
struct SNode {
    int value;
    SNode* next = nullptr;
};
struct Stack {
    SNode* top = nullptr;

    void SPUSH(int value) {
        SNode* newNode = new SNode();
        newNode->value = value;
        newNode->next = top;
        top = newNode;
    }
    void SPOP() {
        if (top == nullptr) {
            cout << "Стек пуст!" << endl;
            return;
        }
        SNode* temp = top;   
        top = top->next;      
        delete temp;         
    }
    int SREAD() {
        if (top != nullptr) {
            return top->value;
        }
        return -1;
    }
    bool ISEMPTY() {
        return top == nullptr;
    }
};
// struct QNode {
//     int value;
//     QNode* next = nullptr;
// };

// struct Queue {
//     QNode* front = nullptr;
//     QNode* back = nullptr;  
//     void QPUSH(int value) {
//         QNode* newNode = new QNode();
//         newNode->value = value;
//         newNode->next = nullptr;
//         if (back == nullptr) {
//             front = newNode;
//             back = newNode;
//         } else {
//             back->next = newNode;
//             back = newNode; 
//         }
//     }
//     void QPOP() {
//         if (front == nullptr) {
//             cout << "Очередь пуста!" << endl;
//             return;
//         }
//         QNode* temp = front;      
//         front = front->next;     
//         if (front == nullptr) {
//             back = nullptr;
//         }
//         delete temp;     
//     }
//     int QREAD() {
//         if (front != nullptr) {
//             return front->value;
//         }
//         return -1;
//     }

//     bool ISEMPTY() {
//         return front == nullptr;
//     }
// };
struct TreeNode;    
struct QNode {
    TreeNode* data;
    QNode* next = nullptr;
};

struct Queue {
    QNode* front = nullptr;
    QNode* back = nullptr;

    void QPUSH(TreeNode* value) {
        QNode* newNode = new QNode();
        newNode->data = value;
        newNode->next = nullptr;

        if (back == nullptr) {
            front = newNode;
            back = newNode;
        } else {
            back->next = newNode;
            back = newNode;
        }
    }

    TreeNode* QPOP() {
        if (front == nullptr) return nullptr;

        QNode* temp = front;
        TreeNode* value = front->data;
        front = front->next;

        if (front == nullptr) {
            back = nullptr;
        }

        delete temp;
        return value;
    }
    
    bool ISEMPTY() {
        return front == nullptr;
    }
};


struct TreeNode {
    int value;
    TreeNode* left;
    TreeNode* right;
    TreeNode(int val) : value(val), left(nullptr), right(nullptr) {}
};
struct CBTree {
    TreeNode* root;
    CBTree() : root(nullptr) {}

    void add(int value) {
        TreeNode* newNode = new TreeNode(value);
        if (root == nullptr) {
            root = newNode;
            return;
        }
        Queue q;
        q.QPUSH(root);
        while (!q.ISEMPTY()) {
            TreeNode* current = q.QPOP();
            if (current->left == nullptr) {
                current->left = newNode;
                return;
            } else {
                q.QPUSH(current->left);
            }
            if (current->right == nullptr) {
                current->right = newNode;
                return;
            } else {
                q.QPUSH(current->right);
            }
        }
    }
    bool search(int value) {
        if (root == nullptr) return false;
        
        Queue q;
        q.QPUSH(root);

        while (!q.ISEMPTY()) {
            TreeNode* current = q.QPOP();
            if (current->value == value) return true;

            if (current->left) q.QPUSH(current->left);
            if (current->right) q.QPUSH(current->right);
        }
        return false;
    }
    void remove(int value) {
        if (root == nullptr) return;
        TreeNode* target = nullptr;
        TreeNode* deepestNode = nullptr;
        Queue q;
        q.QPUSH(root);
        while (!q.ISEMPTY()) {
            TreeNode* current = q.QPOP();
            if (current->value == value) target = current;
            deepestNode = current;
            if (current->left) q.QPUSH(current->left);
            if (current->right) q.QPUSH(current->right);
        }
        if (target == nullptr) return;
        target->value = deepestNode->value;
        deleteDeepest(deepestNode);
    }
    void deleteDeepest(TreeNode* deepest) {
        if (root == deepest) {
            delete root;
            root = nullptr;
            return;
        }
        Queue q;
        q.QPUSH(root);
        while (!q.ISEMPTY()) {
            TreeNode* current = q.QPOP();
            if (current->left == deepest) {
                delete current->left;
                current->left = nullptr;
                return;
            }
            if (current->right == deepest) {
                delete current->right;
                current->right = nullptr;
                return;
            }
            if (current->left) q.QPUSH(current->left);
            if (current->right) q.QPUSH(current->right);
        }
    }
    void printInOrder(TreeNode* node) {
        if (!node) return;
        printInOrder(node->left);
        cout << node->value << " ";
        printInOrder(node->right);
    }
    void printTree() {
        printInOrder(root);
        cout << endl;
    }
    bool isComplete() {
         if (root == nullptr) return true;
         Queue q;
         q.QPUSH(root);
         bool foundNonFull = false;
         while (!q.ISEMPTY()) {
             TreeNode* current = q.QPOP();
             if (current->left) {
                 if (foundNonFull) return false;
                 q.QPUSH(current->left);
             } else { foundNonFull = true; }
             
             if (current->right) {
                 if (foundNonFull) return false;
                 q.QPUSH(current->right);
             } else { foundNonFull = true; }
         }
         return true;
    }   
};
int main() {
    CBTree tree;
    return 0;
}