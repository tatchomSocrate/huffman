#ifndef __COMPRESS__
#define __COMPRESS__
#include<stdbool.h>
#include<stdint.h>
bool putBits(Buffer *buffer, Bits value);

uint16_t getSmallestIndex(SymbolNode* symbols, bool* alreadyLinked, int16_t range);

HuffmanNode* getHuffmanTree(SymbolNode* symbols, uint16_t nbrLeafs);

Dict* getDict(HuffmanNode* huffmanNode, const uint16_t size);

bool insert(Node **head, byte value);

int binarySearch(Dict* dict, byte n, byte key);

void retrieveNodes(Node* head, SymbolNode* noeuds, int *index);

size_t nbrNoeud(Node* head);

void supprimer(Node* head);

void trierVecteurCle(Dict* dict, int taille);

void* compression_routine(void *args);

#endif