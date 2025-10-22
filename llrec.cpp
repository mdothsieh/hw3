#include "llrec.h"

//*********************************************
// Provide your implementation of llpivot below
//*********************************************

void llpivot(Node *&head, Node *&smaller, Node *&larger, int pivot){
    if(head == NULL) {
        smaller = NULL;
        larger = NULL;
        return;
    }

    Node* nextNode = head->next; //store next node
    llpivot(nextNode, smaller, larger, pivot); // recursive call

    if(head->val <= pivot) {
        head->next = smaller; //add to start of smaller
        smaller = head; 
    }
    else{
        head->next = larger; //add to start of larger
        larger = head;
    }

    head = NULL; //set to NULL because all nodes have been moved

}