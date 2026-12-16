#ifndef BSTREE_H
#define BSTREE_H

#include <ostream>
#include <stdexcept>
#include "BSNode.h"

using namespace std;
template <typename T> 
class BSTree {
    private:
        int nelem;
	BSNode<T>* root;
    	BSNode<T>* search(BSNode<T>* n, T e) const {
		if (n == nullptr){
	
			throw runtime_error("Elemento no encontrado.");
		}
		
		if(n->elem == e){
			return n;
		}

		if(n->elem > e){
			return search(n->left, e);
		} else {
			return search(n->right, e);
		}
		return n;
	}	
		
	BSNode<T>* insert(BSNode<T>* n, T e){
		if(n == nullptr){
			return new BSNode<T>(e);
			}

		if(n->elem == e){
			throw runtime_error("El elemento que se busca insertar ya existe.");

			} else if (n->elem > e){
				n->left = insert(n->left, e);
			} else {
				n->right = insert(n->right, e);
			}
			return n;
		}
	
		void print_inorder(ostream& out, BSNode<T>* n) const{
			if(n == nullptr)
				return;

			print_inorder(out, n->left);
			out << n->elem << " ";
			print_inorder(out, n->right);
		}

		BSNode<T>* remove(BSNode<T>* n, T e){
			if(n == nullptr){
				throw runtime_error("El elemento no existe.");
			} 

			if(n->elem > e){
				n->left = remove(n->left, e);

			} else if(n->elem < e){
				n->right = remove(n->right, e);
			
			} else {
				if(n->left == nullptr && n->right == nullptr){
					delete n;
					return nullptr;
			
				} else if(n->left == nullptr){
					BSNode<T>* aux = n->right;
					delete n;
					return aux;
				
				} else if(n->right == nullptr){
					BSNode<T>* aux = n->left;
					delete n;
					return aux;

				} else {
					n->elem = max(n->left);
					n->left = remove_max(n->left);
				}
			}
			
			return n;
		}		
				
		T max(BSNode<T>* n) const{
			if(n->right == nullptr){
			return n->elem;
			}
			
			return max(n->right);
		}

		BSNode<T>* remove_max(BSNode<T>* n){
			if(n->right == nullptr){
				BSNode<T>* aux = n->left;
				delete n;
				return aux;
			}

			n->right = remove_max(n->right);
			return n;
		}

		void delete_cascade(BSNode<T>* n){
			if(n == nullptr){
				return;
			}
			
			delete_cascade(n->left);
			delete_cascade(n->right);
			delete n;
		}


    public:
        BSTree(){
		nelem = 0;
    		root = nullptr;
	}

	int size() const{
		return nelem;
	}

	T search(T e) const{
		return search(root, e)->elem;
	}

	T operator[](T e) const{
		return search(e);
	}

	void insert(T e){
		root = insert(root, e);
		nelem++;
	}

	friend ostream& operator<<(ostream& out, const BSTree<T> &bst){
		bst.print_inorder(out, bst.root);
		return out;
	}	
	
	void remove(T e){
		root = remove(root, e);
		nelem--;
	}

	~BSTree(){
		delete_cascade(root);
	}

};

#endif
