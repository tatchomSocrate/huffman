#ifndef __DEBUG__
#define __DEBUG__
#include<stdlib.h>
#include<stdbool.h>
#include<stdint.h>


void printHuffmanNode(HuffmanNode* huffmanTree,int16_t addr);

void printHuffmanTree(HuffmanNode* huffmanNode, const int16_t size);

void printDict(Dict* dict, int size);

void affiche2(Node2* head);

size_t taille(Node* head);

size_t nbrNoeud2(Node2* head);

#endif