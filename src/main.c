#include<string.h>
#include<stdio.h>
#include<stdlib.h>
#include<stdint.h>
#include "../include/utils.h"
#include "../include/decompress.h"
#include "../include/compress.h"
#include <stdbool.h>
#include<pthread.h>

void printMan(){
    printf("\n\nhuffman v1.0.0 par tatchom socrate\n");
    printf("(c) 2024 Douala-Cameroun.\n");
    printf("\nNOM\n");
    printf("\thuffman\n");
    printf("\nDESCRIPTION\n");
    printf("\t-c [ fic ][ fic ][ fic ]...  : compresser des fichiers\n");
    printf("\t-d [ fic ][ fic ][ fic ]...  : decompresser des fichiers\n");
    exit(EXIT_SUCCESS);
}

int main(int argc, char** argv){
    if(argc==1)
        printMan();

    // aucune option n'a ete specifiee
    bool option=false;
    int i;
    for(i=1; i<argc; i++){
        if(strcmp(argv[i], "-c")==0 || strcmp(argv[i], "-d")==0){
            option=true;
            break;
        }
    }
    if(!option)
        printMan();
       
    bool compression=strcmp(argv[i], "-c")==0;
    int nbFiles=argc-1;
    ThreadData* thread_data=malloc(sizeof(ThreadData)*nbFiles);
    pthread_t* threads=malloc(sizeof(pthread_t)*nbFiles);
    for(i=1; i<=nbFiles; i++){
        thread_data[i-1].fp=fopen(argv[i], "rb");
        thread_data[i-1].file_name=argv[i];
    }
    if(compression){
        for(i=0; i<nbFiles; i++){
            if(thread_data[i].fp!=NULL)
                pthread_create(threads+i, NULL, compression_routine, thread_data+i);
        }
    }else{
        for(i=0; i<nbFiles; i++){
            if(thread_data[i].fp!=NULL)
                pthread_create(threads+i, NULL, decompression_routine, thread_data+i);
        }
    }
    for(i=0; i<nbFiles; i++){
        if(thread_data[i].fp!=NULL)
            pthread_join(threads[i], NULL);
    }
    for(i=0; i<nbFiles; i++){
        if(thread_data[i].fp!=NULL)
            fclose(thread_data[i].fp);
    }
    free(thread_data);
    free(threads);
    exit(EXIT_SUCCESS);
}