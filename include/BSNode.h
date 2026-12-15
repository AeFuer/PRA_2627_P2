#ifndef BSNODE_H
#define BSNODE_H

#include <ostream>

template <typename T> 
class BSNode {
    public:
        T data;
		BSNode<T>* left
		BSNode<T>* right

		BSNode(T data, BSNode<T>* left = nullptr, BSNode<T>* right = nullptr){
			this->data = data;
			this->left=left;
			this->right=right;
		}
		
		friend std::ostream& operator<<(std::operator &out, const BSNode<T> &bsn){
			out << bsn.data << " => [" << bsn.left->data << "," << bsn.right->data << "]" << endl;
			return out;
		}
    
};

#endif
