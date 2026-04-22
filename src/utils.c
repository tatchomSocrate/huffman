#include "../include/utils.h"
#include <string.h>

void bitSet(Bits* a, byte n){
    a->bits |= (0x01 << n);
}

void bitClear(Bits* a, byte n){
    a->bits &= ~(0x01 << n);
}

byte bitRead(Bits a, byte n){
    return (a.bits >> n) & 0x01;
}

void byteSet(byte* a, byte n){
    *a |= (0x01 << n);
}

void byteClear(byte* a, byte n){
    *a &= ~(0x01 << n);
}

byte byteRead(byte a, byte n){
    return (a >> n) & 0x01;
}

byte getNbyte(__uint128_t bits, byte n){
    return (bits >> (n*8)) & 0xFF;
}

void insertByte(__uint128_t *bits, byte value){
    *bits= (*bits << 8) | value; 
}
/**
 * retire l' extension d' un fichier
 */
bool retireExtension(char* file_name){
    for(int i=strlen(file_name)-1; i>0; i--){
        if(file_name[i]=='.'){
            file_name[i]='\0';
            return true;
        }
    }
    return false;
}

bool rendreRelatif(char** file_name){
    for(int i=strlen(*file_name)-1; i>=0; i--){
        if((*file_name)[i]=='/'){
            (*file_name)=&((*file_name)[i])+sizeof(char);
            return true;
        }
    }
    return false;
}