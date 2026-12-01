bin/testTableEntry: test/testTableEntry.cpp include/TableEntry.h
	mkdir -p bin
	g++ -o bin/testTableEntry test/testTableEntry.cpp -I include

bin/testHashTable: test/testHashTable.cpp include/HashTable.h include/Dict.h
	mkdir -p bin
	g++ -o bin/testHashTable test/testHashTable.cpp -I include -Wall

clean:
	rm -rf *.o *.gch *.pch bin
