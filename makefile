JerryBoree: LinkedList.o KeyValuePair.o HashTable.o MultiValueHashTable.o Jerry.o JerryBoreeMain.o 
	gcc LinkedList.o KeyValuePair.o HashTable.o MultiValueHashTable.o Jerry.o JerryBoreeMain.o  -o JerryBoree

LinkedList.o: LinkedList.c LinkedList.h Defs.h
	gcc -c LinkedList.c

KeyValuePair.o: KeyValuePair.c KeyValuePair.h Defs.h
	gcc -c KeyValuePair.c

HashTable.o: HashTable.c HashTable.h KeyValuePair.h LinkedList.h Defs.h
	gcc -c HashTable.c

MultiValueHashTable.o: MultiValueHashTable.c MultiValueHashTable.h HashTable.h  KeyValuePair.h LinkedList.h Defs.h
	gcc -c MultiValueHashTable.c

Jerry.o: Jerry.c Jerry.h Defs.h
	gcc -c Jerry.c

JerryBoreeMain.o: JerryBoreeMain.c LinkedList.h HashTable.h MultiValueHashTable.h KeyValuePair.h Jerry.h Defs.h
	gcc -c JerryBoreeMain.c


clean:
	rm -f *.o JerryBoree
