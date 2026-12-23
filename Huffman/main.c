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
        cur = cur->next;
    n->next = cur->next; //hena ehna benhshor el node el gdeda fel nos ben currant wel node wel node el baado 
    cur->next = n;
    return head; // el head zy mahowa matghyarsh 
}
// PART 2 : function counts  every char in the file and returns the total number of chars
int countCharacters(const char* fileName, int freq[256]) {
    int i, c, total = 0;
    for (i = 0; i < 256; i++) // set all 256 slots to 0 before counting
        freq[i] = 0;                     //we ehna ben3ml keda 3shan ne clear el memory garbage
    FILE* f = fopen(fileName, "rb");    // we used rb no r so windows dosent change the line ending
    if (f == NULL) //if the fie didnot open return -1 3shan keda ehna ben20l en el file da msh shghal 3shan mostahel ykon fe file hagmo bel negative
        return -1;            //la2en el file mostahel ykon a2al men zero
    while ((c = fgetc(f)) != EOF) { // loop betkra2 el file harf harf we kol harf betzwed khanto 1 we betzwed lehad el end of the file
        freq[c]++;
        total++;
    }
    fclose(f);// close the file afteer finshing
    return total; // betrga3 3dad el hrof kolo
}
//print every char zahar and it's count
void printTable(int freq[256]) {
    int i;
    printf("Char  Count\n");
    for (i = 0; i < 256; i++) {
        if (freq[i] > 0) {
            if (i > 32 && i < 127) // the ascii code 3shan de visbale char fel file
                printf("%-11c %d\n", i, freq[i]);// print the char in 11 spaces so the count line up
            else                       //othe codes like space dont show so we print there number
                printf("(code %3d)  %d\n", i, freq[i]);
        }
    }
}
 
// PART 3 :bthwel el sorted linked list le huffman tree wel for loop betmla el linked list node wahda le kol char el 
// while loop btkhod asghar etnen we bt3ml parent node we btkhodhom tehthom 3al left we right wel freq heya el sum bt3 el left wel right we btkhod el parent thoto fel linked list 
// btfdal t3ml keda bto2af lehad mabt2bl node wahda wel node de btb2a el root 
//fretree method free the childern first b3d keda el parents 3shan mankhsrsh el pointers to the childern 
struct Node* buildTree(int freq[256]) { //make  a node le kol char byzhar we byhoto fel sorted list 
    struct Node* head = NULL; // the linked list starts empty 
    int i;

    for (i = 0; i < 256; i++)
        if (freq[i] > 0)
            head = insertSorted(head, createNode((unsigned char)i, freq[i])); //loop 3la el 256 slots lw la2a 3dad fo2 el 0 by3ml node we yhotha fel sorted linked list 
   // while loop btkhod asghar etnen we bt3ml parent node we btkhodhom tehthom 3al left we right wel freq heya el sum bt3 el left wel right we btkhod el parent thoto fel linked list
        // btfdal t3ml keda bto2af lehad mabt2bl node wahda wel node de btb2a el root 
    while (head != NULL && head->next != NULL) {
        struct Node* a = head;
        struct Node* b = head->next;
        head = b->next;

        struct Node* parent = createNode(0, a->freq + b->freq);
        parent->left = a;
        parent->right = b;
        head = insertSorted(head, parent);
    }
    return head;
}
//  fretree method free the childern first b3d keda el parents 3shan mankhsrsh el pointers to the childern
void freeTree(struct Node* root) {
    if (root == NULL)
        return;
    freeTree(root->left);
    freeTree(root->right);
    free(root);
}

// temporary main to test part 3
int main() {
    int freq[256];
    int total = countCharacters("C:\\Users\\user\\Downloads\\calc 2\\Calculus 2_partial fractions_sheet 5 _Fall 2026.pdf", freq);
    if (total == -1) {
        printf("cannot open the file\n");
        return 1;
    }
    struct Node* root = buildTree(freq);
    if (root != NULL)
        printf("Total = %d, Root = %d\n", total, root->freq);
    freeTree(root);
    return 0;
}