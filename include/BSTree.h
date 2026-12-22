#ifndef BSTREE_H
#define BSTREE_H

#include <ostream>
#include <stdexcept>
#include <string>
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
			if(e < n->elem){
				return search(n->left,e);
			} else if(e > n->elem){
				return search(n->right,e);
			}
			return n;
		}

		BSNode<T>* insert(BSNode<T>* n, T e){
			if(n == nullptr){
				n = new BSNode<T>(e);
				return n;
			} else if(e < n->elem){
				n->left = insert(n->left, e);
				return n;
			} else if(e > n->elem){
				n->right = insert(n->right, e);
				return n;
			} else {
				throw std::runtime_error("Node Already exists");
			}
		}

		std::ostream& printTree(BSNode<T>* r, std::ostream& out, int space = 0) const {
            if(r == nullptr){
                out << "NULL";
                return out;
            }

            for(int i = 0; i < space; i++){
                out << "-";
            }
            out << ">";
            out << r->elem << "=> (";
            if(r->left == nullptr){
                out << "NULL, ";
            } else {
                out << r->left->elem << ", ";
            }
            if(r->right == nullptr){
                out << "NULL)" << std::endl;
            } else {
                out << r->right->elem << ")" << std::endl;
            }
            if(r->left != nullptr){
               printTree(r->left,out,space+1);
            }
            if(r->right != nullptr){
                printTree(r->right,out,space+1);
            }
			return out;
        }			
		
		void print_inorder(std::ostream &out, BSNode<T>* r) const {
			if(r != nullptr){
				print_inorder(out, r->left);
				out << r->elem << " ";
				print_inorder(out, r->right);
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
					n->left = remove_max(n->left);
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
			}else{
				return n->elem;
			}
		}

		BSNode<T>* remove_max(BSNode<T>* n){
			if(n->right == nullptr){
				return n->left;
			}else{
				n->right = remove_max(n->right);
				return n;
			}
		}

		void destroyer(BSNode<T>* node){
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

		void insert(T e){
			root = insert(root,e);
			nelem++;
		}

		friend std::ostream& operator<<(std::ostream &out, const BSTree &tree){
			out << "In Order: ";
			tree.print_inorder(out,tree.root); 
			out << std::endl;
			tree.printTree(tree.root, out);
			return out;
        }

		void remove(T e){
			root = remove(root, e);
			nelem--;
		}
};

#endif
