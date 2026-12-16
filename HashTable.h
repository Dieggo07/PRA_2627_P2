#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <ostream>
#include <stdexcept>
#include <string>
#include "Dict.h"
#include "TableEntry.h"

#include "../PRA_2627_P1/ListLinked.h"

using namespace std;
template <typename V>
class HashTable: public Dict<V> {

	private: 
		int n;
		int max;
		ListLinked<TableEntry<V>>* table;
	
	public:
		
		void insert(string key, V value) override{
			int pos = h(key);

			for (int i = 0; i < table[pos].size(); i++){
				if (table[pos][i].getKey() == key){
					throw runtime_error("ERROR. Clave ya existente.");
				}
			}

		table[pos].append(TableEntry<V>(key, value));
		n++;
		
		}

		V search(string key) override{
			int pos= h(key);
			
			for (int i = 0; i < table[pos].size(); i++){
                                if (table[pos][i].getKey() == key){
					return table[pos][i].getValue();
				}
			}

		throw runtime_error("ERROR. Clave no existente.");
		
		}

		V remove(string key) override{
			int pos = h(key);

			for (int i = 0; i < table[pos].size(); i++){
                                if (table[pos][i].getKey() == key){
                                        V value = table[pos][i].getValue();
			
				table[pos].remove(i);
				n--;

				return value;
			
				}
			}
		
		throw runtime_error("ERROR. Clave no existente.");

		}

		int entries() override{
			return n;
		}
		
		HashTable(int size){
			table = new ListLinked<TableEntry<V>> [size];
			n = 0;
			max = size;
		}

		~HashTable(){
			delete[] table;
		}

		int capacity(){
			return max;
		}
		
		V operator[](string key){
			int pos = h(key);
			
			for(int i = 0; i < table[pos].size(); i++){

				if(table[pos][i].getKey() == key){
					return table[pos][i].getValue();
				}
			}

			throw runtime_error("ERROR. Valor no existente.");	
		}

		friend ostream& operator<<(ostream &out, const HashTable<V> &th){
			out << "Numero de entradas: " << th.n << endl;
			out << "Cubetas: " << th.max << endl;

			for (int i = 0; i<th.max; i++){
				out << "Cubeta: " << i << ":" << th.table[i] << endl;
			}

			return out;
		}

		int h(string key){
			int suma = 0;

			for(int i = 0; i < key.length(); i++){
				suma = suma + (int)key[i];
			}

			return suma % max;
		}
};

#endif
