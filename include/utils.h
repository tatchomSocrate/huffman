#ifndef __UTILS__
#define __UTILS__

#include<stdlib.h>
#include<stdbool.h>
#include<stdint.h>
#include<stdio.h>
#define BUFFER_SIZE 4096
#define BITS_SIZE BUFFER_SIZE*8

typedef unsigned char byte;
typedef struct{
    __uint128_t bits;
    byte len;
}Bits;

// Pour construire l' arbre de compression 
typedef struct{
    int16_t key;
    int16_t left;
    int16_t right;
}HuffmanNode;

typedef struct{
    byte key;
    size_t occurence;
}SymbolNode;

// Pour compter l' occurence de chaque octet
typedef struct Node{
    byte key;           // l' octect
    size_t occurence;   // son occurence
    struct Node* left;
    struct Node* right;
}Node;

typedef struct{
    byte key;
    Bits value;
}Dict;

typedef struct{
    size_t cursor;
    byte data[BUFFER_SIZE];
}Buffer;

// Pour construire l' arbre de decompression
typedef struct Node2{
    byte key;
    struct Node2* left;
    struct Node2* right;
}Node2;

typedef struct{
    FILE* fp;
    char* file_name;
}ThreadData;


void bitSet(Bits* a, byte n);

void bitClear(Bits* a, byte n);

byte bitRead(Bits a, byte n);

void byteSet(byte* a, byte n);

void byteClear(byte* a, byte n);

byte byteRead(byte a, byte n);

byte getNbyte(__uint128_t bits, byte n);

void insertByte(__uint128_t *bits, byte value);

bool retireExtension(char* file_name);

bool rendreRelatif(char** file_name);

#endif