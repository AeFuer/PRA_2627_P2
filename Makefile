.PHONY: clean
.PHONY: TableEntry
.PHONY: Hash
.PHONY: BST

all: TableEntry Hash BST

bin/testTableEntry: test/testTableEntry.cpp include/TableEntry.h
	mkdir -p bin
	g++ -o bin/testTableEntry test/testTableEntry.cpp -I include

TableEntry: bin/testTableEntry

bin/testHashTable: test/testHashTable.cpp include/HashTable.h include/Dict.h
	mkdir -p bin
	g++ -o bin/testHashTable test/testHashTable.cpp -I include -Wall

Hash: bin/testHashTable

bin/testBSTree: test/testBSTree.cpp
	mkdir -p bin
	g++ -o bin/testBSTree.cpp test/testBSTree.cpp -I include -Wall -Wextra

BST: bin/testBSTree

clean:
	rm -rf *.o *.gch *.pch bin
