#include <iostream>

using namespace std;
struct Node {
    int data;
    Node *pNext;
};

Node* CreateNode(int value) {
    Node *newNode = new Node();
    newNode->data = value;
    newNode->pNext = nullptr;
    return newNode;
}

void printLinkedList(Node *pHead){
    Node *current = pHead;
    while (current != nullptr) {
        cout << current->data << " ";
        current = current->pNext;
    }
    cout << endl;
}

// Hàm chèn một nút mới vào đầu danh sách liên kết
void insertHead(Node* &pHead, int value) {
    Node *newNode = CreateNode(value);
    if(pHead == nullptr) { // danh sách rỗng    
        pHead = newNode;
        return;
    }
    newNode->pNext = pHead;
    pHead = newNode;
}   

Node* findLastNode(Node *pHead) {
    Node *p = pHead;
    while (p->pNext != nullptr) {
        p = p->pNext;
    }
    return p;
}

void insertTail(Node* &pHead, int value) {
    Node *newNode = CreateNode(value);
    if(pHead == nullptr) { // danh sách rỗng    
        pHead = newNode;
    }else{
        Node *pTail = findLastNode(pHead);
        pTail->pNext = newNode;
    }
    
}

void insertMiddle(Node *pHead, Node *p, int key) {
    Node *pNew = CreateNode(key);
    Node *a = p->pNext;
    pNew->pNext = a;
    p->pNext = pNew;
}

Node *findNodeBeforeLastNode(Node *pHead) {
    Node *p = pHead;
    while (p->pNext->pNext != nullptr) {
        p = p->pNext;
    }
    return p;
}

void deleteTail(Node *pHead) {
    Node *pBeforeTail = findNodeBeforeLastNode(pHead);
    Node *pDelete = pBeforeTail->pNext;
    pBeforeTail->pNext = nullptr;
    delete pDelete;
}

void deleteHead(Node* &pHead) {
    if (pHead == nullptr) return; // danh sách rỗng
    Node *pDelete = pHead;
    pHead = pDelete->pNext;
    delete pDelete;
}
int main() {
    Node *pHead = nullptr;
    insertHead(pHead, 10);
    insertHead(pHead, 20);
    insertHead(pHead, 30);
    printLinkedList(pHead); // Output: 30 20 10

    insertTail(pHead, 5);
    printLinkedList(pHead); // Output: 30 20 10 5

    Node *secondNode = pHead->pNext; // Node with value 20
    insertMiddle(pHead, secondNode, 15);
    printLinkedList(pHead); // Output: 30 20 15 10 5

    deleteTail(pHead);
    printLinkedList(pHead); // Output: 30 20 15 10

    deleteHead(pHead);
    printLinkedList(pHead); // Output: 20 15 10

    return 0;
}