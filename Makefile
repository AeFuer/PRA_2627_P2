.PHONY: clean
.PHONY: TableEntry
.PHONY: Hash
.PHONY: BST
.PHONY: BSTDict

all: TableEntry Hash BST BSTDict

bin/testTableEntry: test/testTableEntry.cpp
	mkdir -p bin
	g++ -o bin/testTableEntry test/testTableEntry.cpp -I include -Wall -Wextra

TableEntry: bin/testTableEntry

bin/testHashTable: test/testHashTable.cpp
	mkdir -p bin
	g++ -o bin/testHashTable test/testHashTable.cpp -I include -Wall -Wextra

Hash: bin/testHashTable

bin/testBSTree: test/testBSTree.cpp
	mkdir -p bin
	g++ -o bin/testBSTree test/testBSTree.cpp -I include -Wall -Wextra

BST: bin/testBSTree

bin/testBSTreeDict: test/testBSTreeDict.cpp
	mkdir -p bin
	g++ -o bin/testBSTreeDict test/testBSTreeDict.cpp -I include -Wall -Wextra

BSTDict: bin/testBSTreeDict

clean:
	rm -rf *.o *.gch *.pch bin
