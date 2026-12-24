//Name: Ali Karim Hegazy /// ID:261006300
// Huffman file compression and decompression

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_NAME 1000  // akbar tool le esm el file

// PART 1
// node and sorted linked list
struct Node {
    // the character ehna estkhdmna unsigned char 3shan char el 3ady momken yakhod val bel negative
    // -128 to 127 lakn unsigend char 0 le 255 we da mohem 3shan ben3ed el horof fe array fe 256
    // slot we negative momken ybwazha
    unsigned char ch;
    int freq;            // 3dad el marat el char zahar feha fl file
    struct Node* left;   // pointer byshwer 3la child el shemal fl tree
    struct Node* right;  // pointer byshwer 3la child el ymen fl tree
    struct Node* next;   // pointer byshwer 3la el node el baado fl linked list
    char code[257];      // el code bta3 el char zay "010", bnemlah fe part 4
};

// func bt3ml node gdeda we bthot feha el harf we 3dad marto wel pointers kolha null
struct Node* createNode(unsigned char ch, int freq) {
    struct Node* n = (struct Node*)malloc(sizeof(struct Node));  // ne7gez makan fel memory lel node
    if (n == NULL) {  // mafesh memory
        printf("sorry there is no memory cant cont\n");
        exit(1);
    }
    n->ch = ch;
    n->freq = freq;
    n->left = NULL;
    n->right = NULL;
    n->next = NULL;
    n->code[0] = '\0';  // el code lesa fady
    return n;
}

// func bethot el node fe maknha fel list el asghar freq el awal lw el list fadya aw
// el node el gdeda asghar men awal wahda hotha fel awal
struct Node* insertSorted(struct Node* head, struct Node* n) {
    if (head == NULL || n->freq < head->freq) {
        n->next = head;       // the new node poitns to the old head
        return n;             // n is the new head, el node el gdeda ba2et heya el head
    }
    struct Node* cur = head;  // nebda2 men awel el list we nemshy
    // loop lehad matl2e el makan el sah lel el node el gdeda
    while (cur->next != NULL && cur->next->freq <= n->freq)
        cur = cur->next;
    // temp beyshel el address bt3 el node el baad cur 3shan manday3sh ba2y el list
    struct Node* temp = cur->next;
    // hena ehna benhshor el node el gdeda fel nos ben currant wel node wel node el baado
    cur->next = n;
    n->next = temp;
    return head;  // el head zy mahowa matghyarsh
}
//////////////////////////////////////////////////////////////////////////////////
// PART 2
// function counts every char in the file and returns the total number of chars

int countCharacters(const char* fileName, int freq[256]) {
    int i, c, total = 0;
    for (i = 0; i < 256; i++)         // set all 256 slots to 0 before counting
        freq[i] = 0;                  // we ehna ben3ml keda 3shan ne clear el memory garbage
    FILE* f = fopen(fileName, "rb");  // we used rb no r so windows dosent change the line ending
    // if the fie didnot open return -1 3shan keda ehna ben20l en el file da msh shghal 3shan
    // mostahel ykon fe file hagmo bel negative
    if (f == NULL)
        return -1;  // la2en el file mostahel ykon a2al men zero
    // loop betkra2 el file harf harf we kol harf betzwed khanto 1 we
    // betzwed lehad el end of the file
    while ((c = fgetc(f)) != EOF) {
        freq[c]++;
        total++;
    }
    fclose(f);     // close the file afteer finshing
    return total;  // betrga3 3dad el hrof kolo
}

// print every char zahar and it's count
void printTable(int freq[256]) {
    int i;
    printf("Char  Count\n");
    for (i = 0; i < 256; i++) {
        if (freq[i] > 0) {                         // netba3 el chars elly zaharet bas
            if (i > 32 && i < 127)                 // the ascii code 3shan de visbale char fel file
                printf("%-11c %d\n", i, freq[i]);  // print the char in 11 spaces so the count line up
            else  // othe codes like space dont show so we print there number
                printf("(code %3d)  %d\n", i, freq[i]);
        }
    }
}
//////////////////////////////////////////////////////////////////////////////////
// PART 3

// bthwel el sorted linked list le huffman tree wel for loop betmla el linked list node wahda le kol

// char el while loop btkhod asghar etnen we bt3ml parent node we btkhodhom tehthom 3al left we

// right wel freq heya el sum bt3 el left wel right we btkhod el parent thoto fel linked list btfdal

// t3ml keda bto2af lehad mabt2bl node wahda wel node de btb2a el root
struct Node* buildTree(int freq[256]) {  // make a node le kol char byzhar we byhoto fel sorted list
    struct Node* head = NULL;            // the linked list starts empty
    int i;
    
    for (i = 0; i < 256; i++)
        if (freq[i] > 0)
            // loop 3la el 256 slots lw la2a 3dad fo2 el 0 by3ml node we
            // yhotha fel sorted linked list
            head = insertSorted(head, createNode((unsigned char)i, freq[i]));
    while (head != NULL && head->next != NULL) {
        struct Node* a = head;        // asghar node
        struct Node* b = head->next;  // tany asghar node
        head = b->next;               // neshel el etnen men el list

        // el parent malosh char, el freq bta3o magmo3 el etnen
        struct Node* parent = createNode(0, a->freq + b->freq);
        parent->left = a;                   // el asghar shemal
        parent->right = b;                  // el tany ymen
        head = insertSorted(head, parent);  // neraga3 el parent lel list fe makano
    }
    return head;                            // el node elly fedlet heya el root
}

// fretree method free the childern first b3d keda el parents 3shan mankhsrsh
// el pointers to the childern
void freeTree(struct Node* root) {
    if (root == NULL)       // mafesh node ne2af
        return;
    freeTree(root->left);   // recursion: nemsa7 el shemal
    freeTree(root->right);  // recursion: nemsa7 el ymen
    free(root);             // ba3d el welad nemsa7 el node nafsaha
}
/////////////////////////////////////////////////////////////////////////////
// PART 4
// func recursion betemshy fel tree kolha we te7ot le kol leaf el code bta3ha
// root: el node el wa2fen 3leha dlw fel tree
// CurrentCode:lama byroh left benzwed fe "0" right "1"
// length: counter for left and right steps fe el tree
void GenerateCodes(struct Node* root, char CurrentCode[], int Length) {
    if (root == NULL)
        return;
    if (root->left == NULL && root->right == NULL) {  // benshof de leaf wla la
        // de if condation 3shan law el file fe harf 1 bs law mslan fe 'aaa'el code bet3o yb2a '0'
        if (Length == 0) {
            CurrentCode[0] = '0';
            Length = 1;
        }
        CurrentCode[Length] = '\0';       // ne2fel el string
        strcpy(root->code, CurrentCode);  // ne7faz el code gowa el leaf
        return;
    }
    CurrentCode[Length] = '0';                            // hanrou7 left fa nezawed 0
    GenerateCodes(root->left, CurrentCode, Length + 1);   // recursion 3la el shemal
    CurrentCode[Length] = '1';                            // nektb 1 makan el 0 3shan hanrou7 right
    GenerateCodes(root->right, CurrentCode, Length + 1);  // recursion 3la el ymen
}

// func recursion betdawar 3la el char fel tree we teraga3 el leaf bta3to, aw null law msh mawgod
struct Node* SearchChar(struct Node* root, int ch) {
    if (root == NULL)
        return NULL;  // el tree fadya
    if (root->left == NULL && root->right == NULL) {  // benshof de leaf wla la
        // be ne cheak el char el fel leaf howa howa el char el bendwar 3aleh
        if (root->ch == ch)
            return root;
        return NULL;  // leaf bas msh el char elly bendawar 3aleh
    }
    // ben3ml lama el root de matb2ash leaf bendwar fel left el awal law mal2nhosh we ndwar fel
    // right be ne return pointer lel node el feha el char aw null lw msh mawgod
    struct Node* found = SearchChar(root->left, ch);
    if (found != NULL)
        return found;                        // la2enah fel shemal
    else
        return SearchChar(root->right, ch);  // mal2enahosh fel shemal fa ndawar fel ymen
}

// loops on all 256 chars, and every char found in the tree,
// writes its number and its code in the .cod file
int SaveCodes(const char* codName, struct Node* root, int total) {
    int i;
    FILE* f = fopen(codName, "w");              // w 3shan nekteb file text
    if (f == NULL)                              // el file mafta7sh
        return 0;
    fprintf(f, "%d\n", total);                  // the first line is the total number of chars
    for (i = 0; i < 256; i++) {
        struct Node* n = SearchChar(root, i);   // el char dah mawgod fel tree wla la
        if (n != NULL)
            fprintf(f, "%d %s\n", i, n->code);  // kol satr: rakam el char we el code bta3o
    }
    fclose(f);
    return 1;
}

///////////////////////////////////////////////////////////////////////
// PART 5
// compression code: reads the original file char by char,
// puts the code of every char in a byte, and every 8 bits writes them in the .com file
// if the last byte is not full fill it with zeros
int Compress(const char* OrigName, const char* compName, struct Node* root) {
    int c, i;        // c el char elly bene2rah, i makanna fel code
    int number = 0;  // el byte elly benemlah
    int count = 0;   // 3dad el bits elly fel byte le7ad delwa2ty

    FILE* origFile = fopen(OrigName, "rb");  // opens the original file to read it as bytes
    if (origFile == NULL)                    // if the file cannot be opened, return 0
        return 0;
    FILE* CompFile = fopen(compName, "wb");  // opens the compressed file to write in it as bytes
    if (CompFile == NULL) {                  // if it cannot write in the file, return 0
        fclose(origFile);
        return 0;
    }

    // read the original file character by character until the end of the file
    while ((c = fgetc(origFile)) != EOF)
    {
        struct Node* n = SearchChar(root, c);  // find the leaf of this char in the tree, it has its code

        for (i = 0; n->code[i] != '\0'; i++)  // go on the code of the char, bit by bit
        {
            if (n->code[i] == '1')            // if the bit is 1 shift left and add 1
                number = number * 2 + 1;
            else  // if the bit is 0 shift left only
                number = number * 2;

            count++;  // one more bit in the byte

            // the byte is full (8 bits), write it in the .com file and start a new one
            if (count == 8)
            {
                fputc(number, CompFile);
                number = 0;  // byte gded
                count = 0;
            }
        }
    }

    if (count > 0) {              // if the last byte is not full, fill it with zeros (padding)
        while (count < 8) {
            number = number * 2;  // nezawed 0 fel akher
            count++;
        }
        fputc(number, CompFile);
    }

    fclose(origFile);
    fclose(CompFile);
    return 1;
}

/////////////////////////////////////////////////////////////////
// PART 6
// LoadTree bt2ra el .cod file we tebny el tree men el awal
// total pointer 3shan el func te3raf teghayar 2emto fel DecompressFile
struct Node* LoadTree(const char* codName, int* total) {
    int ch, i;       // ch rakam el char elly ma2ry men el file
    char code[257];  // el code elly ma2ry men el file

    FILE* f = fopen(codName, "r");  // r bas msh rb 3shan el .cod file text 3ady
    if (f == NULL)                  // law el file mafta7sh neraga3 null
        return NULL;
    // awel satr fel .cod howa el total, law mal2ahosh yb2a el file feh moshkela
    if (fscanf(f, "%d", total) != 1) {
        fclose(f);
        return NULL;
    }

    struct Node* root = createNode(0, 0);            // root fady nebda2 nebny 3aleh el tree
    while (fscanf(f, "%d %256s", &ch, code) == 2) {  // kol satr feh 7agten: rakam el char wel code bta3o
        struct Node* cur = root;                     // kol char nebda2 men el root men el awal
        for (i = 0; code[i] != '\0'; i++) {          // nemshy 3la el code rakam rakam
            if (code[i] == '0') {                    // 0 ya3ny left
                if (cur->left == NULL)               // law mafesh node hena ne3mel wa7da gdeda
                    cur->left = createNode(0, 0);
                cur = cur->left;                     // nenzel left
            }
            else {  // 1 ya3ny right
                if (cur->right == NULL)
                    cur->right = createNode(0, 0);
                cur = cur->right;  // nenzel right
            }
        }
        cur->ch = ch;  // akher el tare2 heya el leaf fa ne7ot feha el char
    }
    fclose(f);
    return root;
}

/////////////////////////////////////////////////////////////////////////////////////
// PART 7
// decompression 3aks part 5, benakhod el .cod wel .com we neraga3 el file el asly
// Decompress bt2ra el .com bit bit we temshy fel tree, we kol ma tewsal le leaf tekteb el char
int Decompress(const char* compName, const char* origName, struct Node* root, int total) {
    int number, i;  // number el byte elly 2arenah, i 2emt el bit: 128 64 32 ...
    int count = 0;  // 3dad el chars elly katabnaha le7ad delwa2ty

    FILE* compFile = fopen(compName, "rb");  // neftah el compressed file 3shan ne2ra meno bytes
    if (compFile == NULL)
        return 0;
    FILE* origFile = fopen(origName, "wb");  // el file elly hanekteb feh el asly
    if (origFile == NULL) {
        fclose(compFile);
        return 0;
    }

    struct Node* cur = root;  // nebda2 men el root
    // ne2ra byte byte le7ad ma nekteb kol el chars aw el file yekhlas
    while (count < total && (number = fgetc(compFile)) != EOF) {
        for (i = 128; i > 0; i = i / 2) {  // ne tala3 el 8 bits men el byte: 128 64 32 16 8 4 2 1
            if (number >= i) {             // law el number akbar aw ysawy i yb2a el bit 1, nerou7 right
                cur = cur->right;
                number = number - i;       // neshel el bit dah 3shan neshof elly ba3do
            }
            else {                         // el bit 0, nerou7 left
                cur = cur->left;
            }

            if (cur == NULL)  // tare2 msh mawgod fel tree yb2a el file bayez
                break;
            if (cur->left == NULL && cur->right == NULL) {  // weselna le leaf ya3ny la2ena char
                fputc(cur->ch, origFile);                   // nekteb el char fel file
                count++;
                cur = root;          // nerga3 lel root 3shan el code bta3 el char elly ba3do
                if (count == total)  // katabna kol el chars, no2af 3shan mane2rash asfar el padding
                    break;
            }
        }
        if (cur == NULL)
            break;
    }

    fclose(compFile);
    fclose(origFile);
    if (count == total)  // law katabna kol el chars yb2a el file rege3 sa7
        return 1;
    else
        return 0;
}

////////////////////////////////////////////////////////////////////////
// PART 8
// main orignal method for the program, menu aw -c we -d
// CompressFile btnady kol el func bel tarteeb: 3ad, tree, codes, .cod, .com
// law neg7et betraga3 1 we law feh moshkela betraga3 0
int CompressFile(char name[]) {
    int freq[256];                // 3dad marat kol char
    char code[257];               // el code we ehna mashyen fel tree
    char codName[MAX_NAME + 10];  // esm file el .cod
    char comName[MAX_NAME + 10];  // esm file el .com

    strcpy(codName, name);  // na5od esm el file we nezawed 3aleh .cod we .com
    strcat(codName, ".cod");
    strcpy(comName, name);
    strcat(comName, ".com");

    int total = countCharacters(name, freq);  // part 2: ne3ed el chars
    if (total == -1) {                        // -1 ya3ny el file mafta7sh
        printf("cannot open the file\n");
        return 0;
    }
    printTable(freq);  // netba3 kol char we 3dado

    struct Node* root = buildTree(freq);      // part 3: nebny el tree
    GenerateCodes(root, code, 0);             // part 4: kol leaf yb2a 3andaha el code bta3ha
    int a = SaveCodes(codName, root, total);  // nekteb file el .cod, a = 1 law neg7
    int b = Compress(name, comName, root);    // part 5: nekteb file el .com, b = 1 law neg7
    freeTree(root);                           // khalasna men el tree fa nemsa7ha men el memory

    if (a == 1 && b == 1) {  // lazem el etnen yenga7o
        printf("compress done\n");
        return 1;
    }
    else {
        printf("compress error\n");
        return 0;
    }
}

// DecompressFile btebny el tree men el .cod we teraga3 el file be esmo el asly
// law neg7et betraga3 1 we law feh moshkela betraga3 0
int DecompressFile(char comName[]) {
    int total = 0;                // 3dad el chars, LoadTree hatemlah men el .cod
    char name[MAX_NAME + 10];     // esm el file el asly
    char codName[MAX_NAME + 10];  // esm file el .cod
    int len = strlen(comName);    // tool el esm

    // lazem akher el esm yb2a .com
    if (len < 5 || strcmp(comName + len - 4, ".com") != 0) {  // comName + len - 4 ya3ny akher 4 7orof
        printf("choose a .com file\n");          // bnro7 le akher 4 horof fel esm we nshof homa ".com" wla la
        return 0;
    }
    strcpy(name, comName);
    name[len - 4] = '\0';   // neshel .com men el akher fa yerga3 el esm el asly
    strcpy(codName, name);  // el esm el asly + .cod
    strcat(codName, ".cod");

    // part 6: nebny el tree, &total 3shan LoadTree teghayar 2emto
    struct Node* root = LoadTree(codName, &total);
    if (root == NULL) {  // null ya3ny el .cod mafta7sh
        printf("cannot open the cod file\n");
        return 0;
    }
    int a = Decompress(comName, name, root, total);  // part 7: neraga3 el file el asly, a = 1 law neg7
    freeTree(root);  // nemsa7 el tree men el memory

    if (a == 1) {
        printf("decompress done\n");
        return 1;
    }
    else {
        printf("decompress error\n");
        return 0;
    }
}

// wordsCount 3dad el kelmat elly etkatabet, words el kelmat nafsaha
// words[0] esm el program, words[1] -c aw -d, words[2] esm el file
int main(int wordsCount, char* words[]) {
    char choice = '0';         // ekhteyar el user fel menu
    char name[MAX_NAME + 10];  // esm el file elly el user haykteboh
    int ok = 0;                // 1 law el shoghl neg7, 0 law la

    // awel tare2a: command line
    if (wordsCount == 3 && strlen(words[2]) <= MAX_NAME) {  // 3 kelmat: esm el program + -c aw -d + esm el file
        if (strcmp(words[1], "-c") == 0)                    // strcmp betraga3 0 law el kelmeten zay ba3d
            ok = CompressFile(words[2]);                    // -c ya3ny compress
        else if (strcmp(words[1], "-d") == 0)
            ok = DecompressFile(words[2]);                  // -d ya3ny decompress
        else
            printf("use -c or -d\n");                       // katab 7aga tanya ghalat

        if (ok == 1)  // return 0 ya3ny el program neg7, return 1 ya3ny feh error
            return 0;
        else
            return 1;
    }

    // tany tare2a: menu, law makatabsh 7aga fel command line
    while (choice != '3') {              // tefdal sha8ala le7ad ma yekhtar 3 exit
        printf("\n1 compress\n2 decompress\n3 exit\nchoice: ");
        if (scanf(" %c", &choice) != 1)  // ne2ra el ekhteyar, law mafesh 7aga tet2ery no2af
            break;

        if (choice == '1' || choice == '2') {
            printf("file name (without quotes): ");
            if (scanf(" %1000[^\n]", name) != 1)  // ne2ra el satr kolo 3shan esm el file momken yb2a feh spaces
                break;
            if (choice == '1')
                CompressFile(name);
            else
                DecompressFile(name);
        }
    }
    return 0;
}