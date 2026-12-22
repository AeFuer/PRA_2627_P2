#ifndef BSTREEDICT_H
#define BSTREEDICT_H

#include <ostream>
#include <stdexcept>
#include "Dict.h"
#include "BSTree.h"
#include "TableEntry.h"

template <typename V>
class BSTreeDict: public Dict<V> {

    private:
        BSTree<TableEntry<V>>* tree;

    public:
		
		BSTreeDict(){
			this->tree = new BSTree<TableEntry<V>>();
		}
		
		~BSTreeDict(){
			delete tree;
		}
		
		void insert(std::string key, V value) override {
			TableEntry<V> node = TableEntry<V>(key,value);
			tree->insert(node);
		}

		V search(std::string key) const override{
			TableEntry<V> node = TableEntry<V>(key);
			return tree->search(node).value;
		}
		
		V remove(std::string key) override{
			TableEntry<V> node = TableEntry<V>(key);
			V val = tree->search(node).value;
			tree->remove(node);
			return val;
		}
		
		int entries() const override{
			return tree->size();
		}

		V operator[](std::string key) const {
			return search(key);
		}

		friend std::ostream& operator<<(std::ostream& out, const BSTreeDict<V> &bs){
			out << *(bs.tree);
			return out;
		}
};

#endif
