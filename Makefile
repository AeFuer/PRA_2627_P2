bin/testTableEntry: test/testTableEntry.cpp include/TableEntry.h
	mkdir -p bin
	g++ -o bin/testTableEntry test/testTableEntry.cpp -I include

clean:
	rm -rf *.o *.gch *.pch bin
