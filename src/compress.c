#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/utils.h"
#include "../include/debug.h"

/**
* buffer: memoire tampon ou les bits seront ecrits
* nBit: nombre de bits a ecrire
* value: bits a ecrire ecrire 
*/
bool putBits(Buffer *buffer, Bits bits){
    if(buffer->cursor+bits.len>BITS_SIZE) // Verifier si c'est possible d'ecrire
        return false;
    for(byte i=0; i<bits.len; i++){
        int idx=buffer->cursor/8; // calcul l'index du tableau
        if(bitRead(bits, i))
            byteSet(buffer->data+idx, 7-buffer->cursor%8); // 0-7 1-6 2-5 3-4...7-0 | 7-cursor%8
        else
            byteClear(buffer->data+idx, 7-buffer->cursor%8); // 8-7 9-6 10-5 11-4...15-0 | 7-cursor%8
        buffer->cursor++;
    }
    return true;
}

/**
* symbols: Dictionnaire des symboles(cle, nbrBit, valeur)
* alreadyLinked: tableau indiquant les noueds deja lies
* range: indique jusqu' ou on doit s' arreter :exclusif
* Retourne l' index du plus petit element du tableau dont le champ alreadyLinked vaut false et le met a true
*/
uint16_t getSmallestIndex(SymbolNode* symbols, bool* alreadyLinked, int16_t range){
    int16_t i=0, idx;
    size_t min;
    for(; i<range; i++){
        if(alreadyLinked[i]==false){
            idx=i;
            min=symbols[i].occurence;
            break;
        }
    }
    for(; i<range; i++){
        if(alreadyLinked[i]==false){
            if(symbols[i].occurence < min){
                idx=i;
                min=symbols[i].occurence;
            }   
        }
    }
    alreadyLinked[idx]=true;
    return idx;
}

HuffmanNode* getHuffmanTree(SymbolNode* symbols, uint16_t nbrLeafs){
    uint16_t nbrNoeuds=2*nbrLeafs-1;
    bool* alreadyLinked=malloc(nbrNoeuds);
    HuffmanNode* result=malloc(nbrNoeuds*sizeof(HuffmanNode));

    int16_t i=0;
    // initialise les feuilles 
    for(; i<nbrLeafs; i++){
        result[i].key=symbols[i].key;
        result[i].left=result[i].right=-1;
        alreadyLinked[i]=false;
    }

    int16_t left, right;    
    for(; i<nbrNoeuds; i++){
        result[i].key=-1;
        left=getSmallestIndex(symbols, alreadyLinked, i);
        right=getSmallestIndex(symbols, alreadyLinked, i);
        result[i].left=left;
        result[i].right=right;
        symbols[i].occurence=symbols[left].occurence+symbols[right].occurence;
        alreadyLinked[i]=false;
    }

    free(alreadyLinked);
    return result;
}

Dict* getDict(HuffmanNode* huffmanNode, const uint16_t size){
    uint16_t length=(size+1)/2;
    Dict* result=malloc(sizeof(Dict)*length);

    // se deplacer vers la gauche tant que c'est possible
    int16_t prevIndex, pivot;
    bool left;
    byte idx=0;
    Bits bits;

    // recuperer la partie gauche
    while(huffmanNode[size-1].left!=-1){ // la partie gauche existe encore
        pivot=size-1; // l'index du dernier element
        bits.len=0;
        while (huffmanNode[pivot].left!=-1 || huffmanNode[pivot].right!=-1)
        {
            prevIndex=pivot; // l'index du dernier element 1
            if(huffmanNode[pivot].left!=-1){
                left=true;
                bitClear(&bits, bits.len);
                pivot=huffmanNode[pivot].left; //addr du suivant
            }else{
                left=false;
                bitSet(&bits, bits.len);
                pivot=huffmanNode[pivot].right; //addr du suivant
            }
            bits.len++;
        }
        if(huffmanNode[pivot].key!=-1){
            result[idx].key=huffmanNode[pivot].key;
            result[idx].value=bits;
            idx++;
        }
        if(left)
            huffmanNode[prevIndex].left=-1;
        else
            huffmanNode[prevIndex].right=-1;
    }

    // recuperer la partie droite
    while(huffmanNode[size-1].right!=-1){
        pivot=size-1; // l'index du dernier element
        bits.len=0;
        while (huffmanNode[pivot].left!=-1 || huffmanNode[pivot].right!=-1)
        {
            prevIndex=pivot;
            if(huffmanNode[pivot].right!=-1){
                left=false;
                bitSet(&bits, bits.len);
                pivot=huffmanNode[pivot].right;
            }else{
                left=true;
                bitClear(&bits, bits.len);
                pivot=huffmanNode[pivot].left;
            }
            bits.len++;
        }
        if(huffmanNode[pivot].key!=-1){
            result[idx].key=huffmanNode[pivot].key;
            result[idx].value=bits;
            idx++;
        }
        if(left)
            huffmanNode[prevIndex].left=-1;
        else
            huffmanNode[prevIndex].right=-1;
    }

    return result;
}

bool insert(Node **head, byte value){
    if(*head==NULL){
        Node* node=malloc(sizeof(Node));
        if(node==NULL) return -1;
        node->left=NULL;
        node->right=NULL;
        node->key=value;
        node->occurence=1;
        *head=node;
        return 0;
    }
    if((* head)->key==value){
        (* head)->occurence++;
        return 0;
    } 
    if(value<(* head)->key){
        insert(&(* head)->left, value);
    }else{
        insert(&(* head)->right, value);
    }
}

int binarySearch(Dict* dict, byte n, byte key){
    byte front=0, rear=n-1;
    while(front<rear){
        byte pivot=(rear+front)/2;
        if(key<dict[pivot].key){
            rear=pivot-1;
        }else if(key>dict[pivot].key){
            front=pivot+1;
        }else{
            return pivot;
        }
    }
    if(dict[rear].key==key)
        return rear;
    else
        return -1;
}

// in-order left-root-right en ordre croissant
void retrieveNodes(Node* head, SymbolNode* noeuds, int *index){
    if (head!=NULL)
    {
        retrieveNodes(head->left, noeuds, index);
        noeuds[*index].key=head->key;
        noeuds[*index].occurence=head->occurence;
        *index=*index+1;
        retrieveNodes(head->right, noeuds, index);
    }
}

size_t nbrNoeud(Node* head){
    if(head!=NULL){
        return 1+nbrNoeud(head->left)+nbrNoeud(head->right);
    }
}

// right-order left-right-root
void supprimer(Node* head){
    if (head!=NULL)
    {
        supprimer(head->left);
        supprimer(head->right);
        free(head);
    }
}

// trier le tableau dict par ordre de cle croissant: trie par insertion
void trierVecteurCle(Dict* dict, int taille){
    for(int i=1; i<taille; i++){
        Dict tmp=dict[i];
        while(dict[i-1].key>tmp.key && i>0){
            dict[i]=dict[i-1];
            i--;
        }
        dict[i]=tmp;
    }
}

void* compression_routine(void *args){
    ThreadData* params = (ThreadData*) args;
    Dict* dict;
    int nbrNoeuds;
    if(feof(params->fp)) return NULL;
    fseek(params->fp, 0, SEEK_END);
    if(ftell(params->fp)==1){ // Dans ce cas il est impossible de construire un arbre utile
        nbrNoeuds=1;
        dict=malloc(sizeof(Dict));
        fseek(params->fp, 0, SEEK_SET);
        dict[0].key=fgetc(params->fp);
        dict[0].value.len=1;
        dict[0].value.bits=0x01;
        goto end;
    }
    fseek(params->fp, 0, SEEK_SET);
    byte readBuffer[BUFFER_SIZE];
    size_t nread;
    Node* head=NULL;

    // compte l' occurence de chaque octet du fichier
    while(!feof(params->fp)){
        nread=fread(readBuffer, 1, BUFFER_SIZE, params->fp);
        for(int i=0; i<nread; i++){
            insert(&head, readBuffer[i]);
        }
    }

    // compte le nombre de noeuds
    nbrNoeuds=nbrNoeud(head);

    // Alloue de l'espace qui permettra de construire l'arbre de Huffman 
    SymbolNode *noeuds=malloc(sizeof(SymbolNode)*(2*nbrNoeuds-1));

    // index de remplissage du tableau
    int in=0;
    
    // recupere tous les symbols et leur occurence par ordre croissant de cle
    retrieveNodes(head, noeuds, &in);
    
    // supprimer l' arbre
    supprimer(head);
    
    // construire et retourne l' arbre de HuffMan
    HuffmanNode* huffmanTree=getHuffmanTree(noeuds, nbrNoeuds);
    free(noeuds);

    // Recupere les feuilles de l'arbre de Huffmann
    dict=getDict(huffmanTree, 2*nbrNoeuds-1);
    free(huffmanTree);

    // trier le tableau dict par ordre de cle croissant: trie par insertion
    trierVecteurCle(dict, nbrNoeuds);
    printDict(dict, nbrNoeuds);
end:
    // retireExtension(params->file_name);
    rendreRelatif(&(params->file_name));
    FILE* fout=fopen(strcat(params->file_name, ".huff"), "wb");
    if(fout==NULL) return NULL;
    
    // commence l'ecriture a partir du deuxieme octet
    fseek(fout, 1, SEEK_SET);

    // stocke le nombre de symbols : (-1) parceque max=255
    fputc(nbrNoeuds-1, fout);

    // stocke les symbols
    for(int i=0; i<nbrNoeuds; i++){
        fputc(dict[i].key, fout);
        fputc(dict[i].value.len, fout);
        byte byteLen=(dict[i].value.len-1)/8;
        byte* ptr=malloc(byteLen+1);
        for(byte j=0; j<=byteLen; j++){
            ptr[byteLen-j]=getNbyte(dict[i].value.bits, j);
        }
        fwrite(ptr, 1, 1+byteLen, fout);
        free(ptr);
    }

    Buffer buffer;
    buffer.cursor=0;
    fseek(params->fp, 0, SEEK_SET);

    while(!feof(params->fp)){
        nread=fread(readBuffer, 1, BUFFER_SIZE, params->fp);
        for(int i=0; i<nread; i++){
            byte searchIndex=binarySearch(dict, nbrNoeuds, readBuffer[i]);
            Bits value;
            value=dict[searchIndex].value;
            if(!putBits(&buffer, value)){ // le buffer est plein
                fwrite(buffer.data, 1, (buffer.cursor-1)/8, fout);

                buffer.data[0]=buffer.data[(buffer.cursor-1)/8];
                if(buffer.cursor%8==0)
                    buffer.cursor=8;
                else
                    buffer.cursor=buffer.cursor%8;
                putBits(&buffer, value); // ecrit ce qu'on devait ecrire
            
            }
        }
    }
    free(dict);
    
    // ecrit les donnees restantes
    fwrite(buffer.data, 1, 1+(buffer.cursor-1)/8, fout);
    
    fseek(fout, 0, SEEK_SET);
    
    // stocke la taille
    fputc(1+(buffer.cursor-1)%8, fout);
    
    fseek(params->fp, 0, SEEK_END);
    fseek(fout, 0, SEEK_END);
    printf("Compression du fichier %s terminee, taux de compression :%.2f %\n", 
                    params->file_name, 100*ftell(fout)/(double)ftell(params->fp));
    fclose(params->fp);
    fclose(fout);
    return NULL;
}