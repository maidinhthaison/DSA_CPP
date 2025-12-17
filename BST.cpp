#include <iostream>

using namespace std;
struct Node {
    int data;
    Node *pLeft;
    Node *pRight;
};

Node* createNode(int data) {
    Node* newNode = new Node();
    newNode->data = data;
    newNode->pLeft = nullptr;
    newNode->pRight = nullptr;
    return newNode;
}

void insertNode(Node* &p, int k) {
    if(p == nullptr) {
        Node *newNode = createNode(k);
        p = newNode;
    }
    if(k < p->data) {
        insertNode(p->pLeft, k);
    } else if(k > p->data) {
        insertNode(p->pRight, k);
    }
}

bool searchNode(Node* p , int k) {
    if(p == nullptr) {
        return false;
    }
    if(p->data == k) {
        return true;
    } else if(k < p->data) {
        return searchNode(p->pLeft, k);
    } else {
        return searchNode(p->pRight, k);
    }
}

void NLR(Node* p) {
    if(p == nullptr) {
        return;
    }
    cout << p->data << " ";
    NLR(p->pLeft);
    NLR(p->pRight);
}

void LNR(Node* p) {
    if(p == nullptr) {
        return;
    }
    LNR(p->pLeft);
    cout << p->data << " ";
    LNR(p->pRight);
}

void LRN(Node* p) {
    if(p == nullptr) {
        return;
    }
    LRN(p->pLeft);
    LRN(p->pRight);
    cout << p->data << " ";
}

void RNL(Node* p) {
    if(p == nullptr) {
        return;
    }
    RNL(p->pRight);
    cout << p->data << " ";
    RNL(p->pLeft);
}

void * findMin(Node* p) {
    if(p == nullptr) {
        return nullptr;
    }
    while(p->pLeft != nullptr) {
        p = p->pLeft;
    }
    return p;
}

// void deleteNode(Node* &p, int k) {
//    if(k < p->data) {
//         deleteNode(p->pLeft, k);
//     } else if(k > p->data) {
//         deleteNode(p->pRight, k);
//     } else {
        
//         if(p->pLeft == nullptr && p->pRight == nullptr) { //lá
//            p = nullptr;
//         } else if(p->pLeft != nullptr && p->pRight == nullptr) { // có con bên trái
//             p = p->pLeft;
//         } else if (p->pLeft == nullptr && p->pRight != nullptr){ // có con bên phải
//             p = p->pRight;
//         } else { // có 2 con
//             Node* pTemp = (Node*)findMin(p->pRight);
//             p->data = pTemp->data; 
//             deleteNode(pTemp, k); 
//         }
//     }
// }

void deleteNode(Node* &p, int k) {
   if(p == nullptr) {
       return;
   }
   if(k < p->data) {
        deleteNode(p->pLeft, k);
    } else if(k > p->data) {
        deleteNode(p->pRight, k);
    } else {
        
        if(p->pLeft == nullptr && p->pRight == nullptr) { //lá
           delete p;
           p = nullptr;
        } else if(p->pLeft != nullptr && p->pRight == nullptr) { // có con bên trái
            Node* temp = p;
            p = p->pLeft;
            delete temp;
        } else if (p->pLeft == nullptr && p->pRight != nullptr){ // có con bên phải
            Node* temp = p;
            p = p->pRight;
            delete temp;
        } else { // có 2 con
            Node* pTemp = (Node*)findMin(p->pRight);
            p->data = pTemp->data; 
            deleteNode(p->pRight, pTemp->data); 
        }
    }
}

int main() {

    Node *root = createNode(10);
    insertNode(root, 3);
    insertNode(root, 2);
    insertNode(root, 5);
    insertNode(root, 4);

    searchNode(root, 4) ? cout << "TÌM THẤY" : cout << "KHÔNG TÌM THẤY";
    cout << endl;
    cout << "NLR: ";
    NLR(root);
    cout << endl;
    cout << "LNR: ";
    LNR(root);
    cout << endl;
    cout << "LRN: ";
    LRN(root);
    cout << endl;   
    cout << "RNL: ";
    RNL(root);
    cout << endl;
    cout << "Nhỏ nhất: " << ((Node*)findMin(root))->data << endl;
    deleteNode(root, 5);
    cout << "Sau khi xóa 5, LNR: ";
    LNR(root);
    cout << endl;
    return 0;
}
