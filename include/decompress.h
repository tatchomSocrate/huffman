#ifndef __DECOMPRESS__
#define __DECOMPRESS__
#include<stdbool.h>
#include<stdint.h>
void constructTree(Node2* head,  byte key, Bits value);

void supprimer2(Node2* head);

int decode(Buffer* buffer, Node2** state, const size_t bitsLenght);

void* decompression_routine(void *args);

#endif