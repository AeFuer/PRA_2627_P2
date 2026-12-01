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
		
		void insert(std::string key, V value) override {
			TableEntry<V> e = new TableEntry(key,value);
			
			int pos = h(key);
			if(table[pos].search(e) != -1){
				throw std::runtime_error("Key already exists in Dictionary");
			}
			table[pos].append = e; 
			n++;
		}

		V search(std::string key) override {
			int pos = h(key);
			int pos2 = table[pos].search(TableEntry<V>(key));
			if(pos2 == -1){
				throw std::runtime_error("Key not found");
			}
			return table[pos][pos2].value;
		}


		V remove(std::string key) override {
			int pos = h(key);
			int pos2 = table[pos].search(Tablentry<V>(key));
			if(pos2 == -1){
				throw std::runtime_error("Not Removed: Key not found");
			}
			V out = table[pos][pos2].value;
			table[pos].remove[pos2];
			n--;
			return V;
		}

		int capacity(){
			return max;
		}

        int entries() override {
			return n;
		}

		V operator[](std::string key){
			search(key);
		}

		friend std::ostream& operator<<(std::ostream out&, const HashTable<V> &th){
			out << "Hash Table " << "(" << th.entries << " entries, " << th.capacity << " max capacity):" << endl;
			for(int i = 0; i < th.capacity; i++){
				out << th[i];
			}
			return out;
		}
};

#endif
