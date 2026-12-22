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

		int h(std::string key) const {
			int x = 13;
			int s = 0;
			for(int i = key.size()-1; i >= 0; i--){
				s = s*x + (int)key[i];
				s %= this->max;
			}
			return s;
		}

    public:
        HashTable(int size){
			table = new ListLinked<TableEntry<V>>[size];
			n = 0;
			max = size;
		}

		~HashTable(){
			delete[] table;
		}
		
		void insert(std::string key, V value) override {			
			int pos = h(key);
			if(table[pos].search(TableEntry<V>(key)) != -1){

				throw std::runtime_error("Key already exists in Dictionary");
			}
			table[pos].append(TableEntry<V>(key,value)); 
			n++;
		}

		V search(std::string key) const override {
			int pos = h(key);
			int pos2 = table[pos].search(TableEntry<V>(key));
			if(pos2 == -1){
				throw std::runtime_error("Key not found");
			}
			return table[pos][pos2].value;
		}


		V remove(std::string key) override {
			int pos = h(key);
			int pos2 = table[pos].search(TableEntry<V>(key));
			if(pos2 == -1){
				throw std::runtime_error("Not Removed: Key not found");
			}
			V out = table[pos][pos2].value;
			table[pos].remove(pos2);
			n--;
			return out;
		}

		int capacity() const {
			return max;
		}

        int entries() const override {
			return n;
		}

		V operator[](std::string key) const {
			V out = search(key);
			return out;
		}

		friend std::ostream& operator<<(std::ostream &out, const HashTable<V> &th){
			out << "Hash Table " << "(" << th.n << " entries, " << th.max << " max capacity):" << std::endl;
			for(int i = 0; i < th.max; i++){
				out << "Pos[" << i << "]:" << th.table[i] << std::endl;
			}
			out << "FIN" << std::endl;
			return out;
		}
};

#endif
