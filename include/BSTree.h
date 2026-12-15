#ifndef BSTREE_H
#define BSTREE_H

#include <ostream>
#include <stdexcept>
#include "BSNode.h"

template <typename T> 
class BSTree {
    private:
        int nelem;
		BSNode<T>* root;
		
		BSNode<T>* search(BSNode<T>* n, T e) const {
			if(n == nullptr){
				throw std::runtime_error("Node not Found");
			}
			if(n->elem == e){
				return n;
			} else if(e < n->elem){
				search(n->left);
			} else {
				search(n->right);
			}
		}

		BSNode<T>* insert(BSNode<T>* n, T e) const {
			if(n == nullptr){
				n = new BSNode<T>(e);
				return n;
			} else if(e < n->elem){
				n->left = insert(n->left, e);
			} else if(e > n->elem){
				n->right = insert(n->right, e);
			} else {
				throw std::runtime_error("Node Already exists");
			}
		}

        void printTree(Node* r, string& out, int space = 0) const {
            if(r == nullptr){
                out = "NULL";
                return;
            }

            for(int i = 0; i < space; i++){
                out += "-";
            }
            out += ">";
            out += r->data + " (" + to_string(r->x) + "," + to_string(r->y) + ") = (";
            if(r->left == nullptr){
                out += "NULL, ";
            } else {
                out += r->left->data + ", ";
            }
            if(r->right == nullptr){
                out += "NULL)\n";
            } else {
                out += r->right->data + ")\n";
            }
            if(r->left != nullptr){
                printTree(r->left,out,space+1);
            }
            if(r->right != nullptr){
                printTree(r->right,out,space+1);
            }
        }			
		
		BSNode<T>* remove(BSNode<T>* n, T e){
			if(n == nullptr){
				throw std::runtime_error("Node not Found");
			}
			if(n->elem < e){
				n->right = remove(n->right, e);
			} else if(n->elem > e){
				n->left = remove(n->left, e);
			} else {
				if(n->left != nullptr && n->right != nullptr){
					n->elem = max(n->left);
					n->right = remove_max(n->left);
				}else{
					n = (n->left != nullptr) ? n->left : n->right;
				}
			}
			return n;
		}

		T max(BSNode<T>* n) const {
			if(n == nullptr){
				throw std::runtime_error("Node not Found");
			}
			if(n->right != nullptr){
				return max(n->right);
			else{
				return n->elem;
			}
		}

		BSNode<T>* remove_max(BSNode<T>* n){
			if(n->right == nullptr){
				return n->left;
			else{
				n->right = remove_max(n->right);
				return n;
			}
		}

		void destroyer(Node* node){
            if(node != nullptr){
                destroyer(node->left);
                destroyer(node->right);
                delete node;
            }
        }

    public:
		BSTree(){
			this->root = nullptr;
			this->nelem = 0;
		}
		
		~BSTree(){
			destroyer(root);
		}

		int size() const {
			return nelem;
		}

		T search(T e) const {
			BSNode<T>* node = search(root,e);
			return node->elem;
		}

		T operator[](T e) const {
			return search(e);
		}

		void insert(T e) const{
			insert(e);
		}

		friend std::ostream& operator<<(std::ostream &out, const BST &tree){
            return out << tree.printTree();
        }

		void remove(T e){
			root = remove(root, e);
		}
};

#endif
