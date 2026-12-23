// Huffman file compression 

#define _CRT_SECURE_NO_WARNINGS   
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME 1000

//PART 1: node and sorted linked list 

struct Node {
    unsigned char ch;     // the character ehna estkhdmna unsigned char 3shan char el 3ady momken yakhod val bel negative -128 to 127 lakn unsigend char 0 le 256 we da mohem 3shan ben3ed el horof fe array fe 256 slot we negative momken ybwazha
    int freq;             // 3dad el marat el char zahar feha fl file 
    struct Node* left;    // pointer byshwer 3la child el shemal fl tree
    struct Node* right;   //pointer byshwer 3la child el ymen fl tree
    struct Node* next;    // pointer byshwer 3la el node el baado fl linked list  
};

// func bt3ml node gdeda we bthot feha el harf we 3dad marto wel pointers kolha null
struct Node* createNode(unsigned char ch, int freq) {
    struct Node* n = (struct Node*)malloc(sizeof(struct Node));
    if (n == NULL) {
        printf("sorry there is no memory cant cont\n");
        exit(1);
    }
    n->ch = ch;
    n->freq = freq;
    n->left = NULL;
    n->right = NULL;
    n->next = NULL;
    return n;
}

// func bethot el node fe maknha fel list el asghar freq el awal lw el list fadya aw 
// el node el gdeda asghar men awal wahda hotha fel awal
struct Node* insertSorted(struct Node* head, struct Node* n) {
    if (head == NULL || n->freq < head->freq) {
        n->next = head;    // the new node poitns to the old head 
        return n;         // n is the new head // el node el gdeda ba2et heya el head 
    }
    struct Node* cur = head;
    while (cur->next != NULL && cur->next->freq <= n->freq) //loop lehad matl2e el makan el sah lel el node el gdeda 
        cur = cur->next;//hena ehna benhshor el node el gdeda fel nos ben currant wel node wel node el baado 
    n->next = cur->next;
    cur->next = n;
    return head; // el head zy mahowa matghyarsh 
}

