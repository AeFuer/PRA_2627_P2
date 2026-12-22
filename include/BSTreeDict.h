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
			this->tree = new BSTree<V>();
		}
		
		~BSTreeDict(){
			delete tree;
		}

		V operator[](std::string key){
			return tree->search(key);
		}

		fried std::ostream& operator<<(std::ostream& out, const BSTreeDict<V> &bs){
			out << bs;
			return out;
		}
};

#endif
