#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <ostream>
#include <stdexcept>
#include "Dict.h"
#include "TableEntry.h"

#include "../../pract1/PRA_2627_P1/include/ListLinked.h"  // ¡ADAPTA A TU RUTA!

template <typename V>
class HashTable: public Dict<V> {

    private:
        int n;
		int max;
		ListLinked<TableEntry<V>>* table;

		int h(std::string key){
			int x = 13;
			int s = 0;
			for(i = key.size()-1; i >= 0; i++){
				s = s*x + (int)key[i];
				s %= this->max;
			}
			return s;
		}

    public:
        HashTable(int size){
			table = new ListLinked();
			n = 0;
			max = size;
		}

		~HashTable(){
			delete table;
		}
		
		int capacity(){
			return max;
		}

        int entries(){
			return n;
		}
};

#endif
