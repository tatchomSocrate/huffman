#include "../include/utils.h"
#include "../include/debug.h"

void printHuffmanNode(HuffmanNode* huffmanTree,int16_t addr){
    printf("ADDR=%d DATA=%d :left %d: right %d\n", addr, huffmanTree[addr].key, 
                        huffmanTree[addr].left, huffmanTree[addr].right);
}

// huffmanNode contient l'addresse du premier element
void printHuffmanTree(HuffmanNode* huffmanNode, const int16_t size){
    // se deplacer vers la gauche tant que c'est possible
    int16_t prevIndex, pivot, nextIndex;
    bool left;
   
    int count=0;
    Bits bits;
    // Afficher la partie gauche
    while(huffmanNode[size-1].left!=-1){ //true
        pivot=size-1; // l'index du dernier element 1
        nextIndex=size-1;
        bits.len=0;
        while (!(huffmanNode[pivot].left==-1 && huffmanNode[pivot].right==-1))
        {
            prevIndex=nextIndex; // l'index du dernier element 1
            if(huffmanNode[pivot].left!=-1){
                left=true;
                bitClear(&bits, bits.len);
                bits.len++;
                nextIndex=huffmanNode[pivot].left; //addr du dernier
            }else{
                left=false;
                bitSet(&bits, bits.len);
                bits.len++;
                nextIndex=huffmanNode[pivot].right;
            }
            pivot=nextIndex; //addr du dernier
        }
        count++;
        if(huffmanNode[nextIndex].key!=-1){
            printf("b%d:", huffmanNode[nextIndex].key);
            for(int i=0; i<bits.len; i++){
                printf("%d", bitRead(bits, i));
            }
            printf("\n");
        }
        // printf(":b%d         %d\n", huffmanNode[nextIndex].key, count);
        if(left)
            huffmanNode[prevIndex].left=-1;
        else
            huffmanNode[prevIndex].right=-1;
    }
    // Afficher la partie droite
    while(huffmanNode[size-1].right!=-1){
        pivot=size-1; // l'index du dernier element 1
        nextIndex=size-1;
        bits.len=0;
        while (!(huffmanNode[pivot].left==-1 && huffmanNode[pivot].right==-1))
        {
            prevIndex=nextIndex;
            if(huffmanNode[pivot].right!=-1){
                left=false;
                bitSet(&bits, bits.len);
                bits.len++;
                nextIndex=huffmanNode[pivot].right;
            }else{
                left=true;
                bitClear(&bits, bits.len);
                bits.len++;
                nextIndex=huffmanNode[pivot].left;
            }
            pivot=nextIndex;
        }
        count++;
        if(huffmanNode[nextIndex].key!=-1){
            printf("b%d:", huffmanNode[nextIndex].key);
            for(int i=0; i<bits.len; i++){
                printf("%d", bitRead(bits, i));
            }
            printf("\n");
        }
        if(left)
            huffmanNode[prevIndex].left=-1;
        else
            huffmanNode[prevIndex].right=-1;
    }

}

void printDict(Dict* dict, int size){
    for(int i=0; i<size; i++){
        Bits bits;
        bits=dict[i].value;
        printf("b%d:", dict[i].key);
        for(byte j=0; j<bits.len; j++){
            printf("%d", bitRead(bits, j));
        }
        printf("\n");
    }
}

void affiche2(Node2* head){
    if (head!=NULL){
        affiche2(head->left);
        if(head->left==NULL)
            printf("%d\n", head->key);
        affiche2(head->right);
    }
}

size_t taille(Node* head){
    if(head!=NULL){
        return head->occurence+taille(head->left)+taille(head->right);
    }
}

size_t nbrNoeud2(Node2* head){
    if(head!=NULL){
        return 1+nbrNoeud2(head->left)+nbrNoeud2(head->right);
    }
}