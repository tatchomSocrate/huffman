all:huffman

# creation de l' executable (compression)
huffman:compress.o debug.o decompress.o main.o utils.o
	gcc compress.o debug.o decompress.o main.o utils.o -o huffman

compress.o:src/compress.c
	gcc -c src/compress.c -o compress.o

decompress.o:src/decompress.c
	gcc -c src/decompress.c -o decompress.o

debug.o:src/debug.c
	gcc -c src/debug.c -o debug.o

utils.o:src/utils.c
	gcc -c src/utils.c -o utils.o

main.o:src/main.c
	gcc -c src/main.c -o main.o

clean:
	rm -f compress.o decompress.o debug.o main.o utils.o

test1:src/decompress.c
	./huffman -c src/decompress.c

test2:decompress.c.huff
	./huffman -d decompress.c.huff

cleanTest:
	rm -f decompress.c.huff decompress.c