// Huffman file compression and decompression 

#define _CRT_SECURE_NO_WARNINGS   
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME 1000

//PART 1: node and sorted linked list 

struct Node {
    unsigned char ch;     // the character ehna estkhdmna unsigned char 3shan char el 3ady momken yakhod val bel negative -128 to 127 lakn unsigend char 0 le 255 we da mohem 3shan ben3ed el horof fe array fe 256 slot we negative momken ybwazha
    int freq;             // 3dad el marat el char zahar feha fl file 
    struct Node* left;    // pointer byshwer 3la child el shemal fl tree
    struct Node* right;   //pointer byshwer 3la child el ymen fl tree
    struct Node* next;    // pointer byshwer 3la el node el baado fl linked list  
    char code[257];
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
    n->code[0] = '\0';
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
    struct Node* temp = cur->next; // temp beyshel el address bt3 el node el baad cur 3shan manday3sh ba2y el list
    cur->next = n; //hena ehna benhshor el node el gdeda fel nos ben currant wel node wel node el baado 
    n->next = temp;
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

// PART 4
void GenerateCodes(struct Node* root, char CurrentCode[], int Length) { //root: el node el wa2fen 3leha dlw fel tree 
    if (root == NULL)                                                   //CurrentCode:lama byroh left benzwed fe "0" right "1"
        //length: counter for left and right steps fe el tree
        return;
    if (root->left == NULL && root->right == NULL) {                 //benshof de leaf wla la 
        if (Length == 0) {                                           //de if condation 3shan law el file fe harf 1 bs law mslan 
            //fe 'aaa'el code bet3o yb2a '0'        
            CurrentCode[0] = '0';
            Length = 1;
        }
        CurrentCode[Length] = '\0';
        strcpy(root->code, CurrentCode);
        return;
    }
    CurrentCode[Length] = '0';
    GenerateCodes(root->left, CurrentCode, Length + 1);
    CurrentCode[Length] = '1';
    GenerateCodes(root->right, CurrentCode, Length + 1);
}

struct Node* SearchChar(struct Node* root, int ch) {
    if (root == NULL)
        return NULL;
    if (root->left == NULL && root->right == NULL) { //benshof de leaf wla la 
        if (root->ch == ch)                         // be ne cheak el char el fel leaf howa howa el char el bendwar 3aleh
            return root;
        return NULL;
    }
    struct Node* found = SearchChar(root->left, ch); //ben3ml lama el root de matb2ash leaf bendwar fel left el awal 
    //law mal2nhosh we ndwar fel right be ne return pointer lel node el
    if (found != NULL)                                // feha el char aw null lw msh mawgod 
        return found;
    else
        return SearchChar(root->right, ch);
}
// loops on all 256 chars, and every char found in the tree,
// writes its number and its code in the .cod file
int SaveCodes(const char* codName, struct Node* root, int total) {
    int i;
    FILE* f = fopen(codName, "w");
    if (f == NULL)
        return 0;
    fprintf(f, "%d\n", total); // the first line is the total number of chars
    for (i = 0; i < 256; i++) {
        struct Node* n = SearchChar(root, i);
        if (n != NULL)
            fprintf(f, "%d %s\n", i, n->code);
    }
    fclose(f);
    return 1;
}
//part 5
// compression code: reads the original file char by char,
// puts the code of every char in a byte, and every 8 bits writes them in the .com file
// if the last byte is not full fill it with zeros
int Compress(const char* OrigName, const char* compName, struct Node* root) {
    int c, i;
    int number = 0;
    int count = 0;

    FILE* origFile = fopen(OrigName, "rb");  // opens the original file to read it as bytes
    if (origFile == NULL)                   //// if the file cannot be opened, return 0
        return 0;
    FILE* CompFile = fopen(compName, "wb"); /// opens the compressed file to write in it as bytes
    if (CompFile == NULL) {                 // if it cannot write in the file, return 0
        fclose(origFile);
        return 0;
    }

    while ((c = fgetc(origFile)) != EOF)   // read the original file character by character until the end of the file
    {
        struct Node* n = SearchChar(root, c);   // find the leaf of this char in the tree, it has its code

        for (i = 0; n->code[i] != '\0'; i++)   // go on the code of the char, bit by bit
        {
            if (n->code[i] == '1')             // if the bit is 1 shift left and add 1
                number = number * 2 + 1;
            else                               // if the bit is 0 shift left only
                number = number * 2;

            count++;                           // one more bit in the byte

            if (count == 8)                    // the byte is full (8 bits), write it in the .com file and start a new one
            {
                fputc(number, CompFile);
                number = 0;
                count = 0;
            }
        }
    }


    if (count > 0) {                  // if the last byte is not full, fill it with zeros (padding)
        while (count < 8) {
            number = number * 2;
            count++;
        }
        fputc(number, CompFile);
    }

    fclose(origFile);
    fclose(CompFile);
    return 1;
}
// PART 6
// LoadTree bt2ra el .cod file we tebny el tree men el awal
struct Node* LoadTree(const char* codName, int* total) { //total pointer 3shan el func te3raf teghayar 2emto fel main
    int ch, i;
    char code[257];

    FILE* f = fopen(codName, "r");   // r bas msh rb 3shan el .cod file text 3ady
    if (f == NULL)                   // law el file mafta7sh neraga3 null
        return NULL;
    if (fscanf(f, "%d", total) != 1) {  // awel satr fel .cod howa el total, law mal2ahosh yb2a el file feh moshkela
        fclose(f);
        return NULL;
    }

    struct Node* root = createNode(0, 0);  // root fady nebda2 nebny 3aleh el tree
    while (fscanf(f, "%d %256s", &ch, code) == 2) {  // kol satr feh 7agten: rakam el char wel code bta3o
        struct Node* cur = root;                     // kol char nebda2 men el root men el awal
        for (i = 0; code[i] != '\0'; i++) {          // nemshy 3la el code rakam rakam
            if (code[i] == '0') {                    // 0 ya3ny left
                if (cur->left == NULL)               // law mafesh node hena ne3mel wa7da gdeda
                    cur->left = createNode(0, 0);
                cur = cur->left;
            }
            else {                                   // 1 ya3ny right
                if (cur->right == NULL)
                    cur->right = createNode(0, 0);
                cur = cur->right;
            }
        }
        cur->ch = ch;     // akher el tare2 heya el leaf fa ne7ot feha el char
    }
    fclose(f);
    return root;
}

// PART 7 : decompression 3aks part 5, benakhod el .cod wel .com we neraga3 el file el asly
// Decompress bt2ra el .com bit bit we temshy fel tree, we kol ma tewsal le leaf tekteb el char
int Decompress(const char* compName, const char* origName, struct Node* root, int total) {
    int number, i;
    int count = 0;       // 3dad el chars elly katabnaha le7ad delwa2ty

    FILE* compFile = fopen(compName, "rb");   // neftah el compressed file 3shan ne2ra meno bytes
    if (compFile == NULL)
        return 0;
    FILE* origFile = fopen(origName, "wb");   // el file elly hanekteb feh el asly
    if (origFile == NULL) {
        fclose(compFile);
        return 0;
    }

    struct Node* cur = root;     // nebda2 men el root
    while (count < total && (number = fgetc(compFile)) != EOF) {  // ne2ra byte byte le7ad ma nekteb kol el chars aw el file yekhlas
        for (i = 128; i > 0; i = i / 2) {     // ne tala3 el 8 bits men el byte: 128 64 32 16 8 4 2 1
            if (number >= i) {                // law el number akbar aw ysawy i yb2a el bit 1, nerou7 right
                cur = cur->right;
                number = number - i;          // neshel el bit dah 3shan neshof elly ba3do
            }
            else {                            // el bit 0, nerou7 left
                cur = cur->left;
            }

            if (cur == NULL)                  // tare2 msh mawgod fel tree yb2a el file bayez
                break;
            if (cur->left == NULL && cur->right == NULL) {  // weselna le leaf ya3ny la2ena char
                fputc(cur->ch, origFile);     // nekteb el char fel file
                count++;
                cur = root;                   // nerga3 lel root 3shan el code bta3 el char elly ba3do
                if (count == total)            // katabna kol el chars, no2af 3shan mane2rash asfar el padding
                    break;
            }
        }
        if (cur == NULL)
            break;
    }

    fclose(compFile);
    fclose(origFile);
    if (count == total)      // law katabna kol el chars yb2a el file rege3 sa7
        return 1;
    else
        return 0;
}

// temporary main to test part 7
int main() {
    int total = 0;
    char name[] = "C:\\Users\\user\\Downloads\\calc 2\\Calculus 2_partial fractions_sheet 5 _Fall 2026.pdf";
    char codName[300];
    char comName[300];
    char outName[300];

    strcpy(codName, name);
    strcat(codName, ".cod");
    strcpy(comName, name);
    strcat(comName, ".com");
    strcpy(outName, name);
    strcat(outName, ".back.pdf");

    struct Node* root = LoadTree(codName, &total);
    if (root == NULL) {
        printf("cannot open the cod file\n");
        return 1;
    }
    if (Decompress(comName, outName, root, total) == 1)
        printf("done, size = %d\n", total);
    else
        printf("error in the com file\n");
    freeTree(root);
    return 0;
}