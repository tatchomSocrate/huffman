#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/utils.h"

void constructTree(Node2* head,  byte key, Bits value){
    Node2* node;
    for(byte i=0; i<value.len; i++){
        if(bitRead(value, i)){
            if(head->right==NULL){
                node=malloc(sizeof(Node2));
                node->key=key;
                node->left=NULL;
                node->right=NULL;
                head->right=node;
            }
            head=head->right;
        } else {
            if(head->left==NULL){
                node=malloc(sizeof(Node2));
                node->key=key;
                node->left=NULL;
                node->right=NULL;
                head->left=node;
            }
            head=head->left;
        }
    }
}

// right-order left-right-root
void supprimer2(Node2* head){
    if (head!=NULL){
        supprimer2(head->left);
        supprimer2(head->right);
        free(head);
    }
}

/**
 * buffer : memoire tampon contenant les donnees compressees
 * state : Noeud de l'arbre correspondant au bit courant du fichier a decompresser 
 * bitsLenght : nombre de bits contenus dans buffer.data
 * retourne l'octet correspondant a la cle ou -1 si la fin du buffer atteint
*/
int decode(Buffer* buffer, Node2** state, const size_t bitsLenght){
    while((* state)->left!=NULL || ( *state)->right!=NULL){
        if(buffer->cursor >= bitsLenght) // tous les bits du tampon ont ete lus
            return -1;
        if(byteRead(buffer->data[buffer->cursor/8], 7-buffer->cursor%8))
            *state=(* state)->right;    
        else
            *state=(* state)->left;
        buffer->cursor++;
    }
    return ( *state)->key;
}

void* decompression_routine(void *args){
    ThreadData* params = (ThreadData*) args;
    Node2 huffmanTree;
    huffmanTree.left=NULL;
    huffmanTree.right=NULL;
    byte lastLenght=fgetc(params->fp);
    if(lastLenght>8) return NULL;
    int nbKeys=fgetc(params->fp)+1;
    for(int i=0; i<nbKeys; i++){
        byte key=fgetc(params->fp);
        Bits value;
        value.len=fgetc(params->fp);
        if(value.len > 128) return NULL;
        value.bits=0;
        byte byteLen=(value.len-1)/8;
        for(byte j=0; j<=byteLen; j++){
            insertByte(&value.bits, fgetc(params->fp));
        }
        constructTree(&huffmanTree, key, value);
    }
    FILE* fout;
    rendreRelatif(&params->file_name);
    if(retireExtension(params->file_name))
        fout=fopen(params->file_name, "wb");
    else
        fout=fopen(strcat(params->file_name ,"1"), "wb");
    byte writeBuffer[BUFFER_SIZE]; // pour ecrire les bits
    Buffer buffer; // pour lire les donnees du fichier
    int index;
    while(!feof(params->fp)){
        int key;
        size_t nread=fread(buffer.data, 1, BUFFER_SIZE, params->fp);
        size_t limit;
        if(feof(params->fp)) // dernier block atteint
            limit=(nread-1)*8+lastLenght;
        else
            limit=nread*8;
        buffer.cursor=0;
        index=0;
        Node2* state=&huffmanTree;
        while (buffer.cursor < limit){
            key=decode(&buffer, &state, limit);
            if(key!=-1){
                state=&huffmanTree;
                writeBuffer[index]=key;
                index++;
                if(index>=BUFFER_SIZE){
                    fwrite(writeBuffer, 1, BUFFER_SIZE, fout);
                    buffer.cursor=0;
                    index=0;
                }
            }
        }    
    }
    fwrite(writeBuffer, 1, index, fout);   // Ecrit les donnees restantes
    supprimer2(huffmanTree.left);
    supprimer2(huffmanTree.right);
    fclose(params->fp);
    fclose(fout);
    return NULL;
}
