#ifndef BSTREEDICT_H
#define BSTREEDICT_H

#include <ostream>
#include <stdexcept>
#include "Dict.h"
#include "BSTree.h"
#include "TableEntry.h"

using namespace std;
template <typename V>
class BSTreeDict: public Dict<V> {

    private:
	BSTree<TableEntry<V>>* tree;

    public:
	void insert(string key, V value) override{
                       tree->insert(TableEntry<V>(key, value));
                }

                V search(string key) override{
                        TableEntry<V> entry = tree->search(TableEntry<V>(key));
			return entry.getValue();
	}

                V remove(string key) override{
			TableEntry<V> entry = tree->search(TableEntry<V>(key));
                        V value = entry.getValue();

			tree->remove(entry);

			return value;
                }

                int entries() override{
                        return tree->size();
                }

	BSTreeDict(){
		tree = new BSTree<TableEntry<V>>();
	}
	
	~BSTreeDict(){
		delete tree;
	}

	V operator[](string key){
		return search(key);
	}

	friend ostream& operator<<(ostream &out, const BSTreeDict<V> &bs){
		out << *(bs.tree);
		return out;
	}

};

#endif
