#ifndef TABLEENTRY_H
#define TABLEENTRY_H

#include <string>
#include <ostream>

using namespace std;
template <typename V>
class TableEntry {
    public:
	string getKey() const{
		return key;
	}

	V getValue() const{
		return value;
	}

	    TableEntry() {}

	    TableEntry(string key) : key(key), value() {}

	    TableEntry(string key, V value):key(key), value (value){}

	    friend bool operator==(const TableEntry<V> &a, const TableEntry<V> &b){
		return a.getKey() == b.getKey();
            }

	    friend bool operator<(const TableEntry<V> &a, const TableEntry<V> &b){
                return a.getKey() < b.getKey();
            }

	    friend bool operator>(const TableEntry<V> &a, const TableEntry<V> &b){
		return a.getKey() > b.getKey();
	    }

	    friend ostream& operator<<(ostream &out, const TableEntry<V> &te){
		out << te.key << " " << te.value;
	    	return out;
		}

    private:
	    string key;
	    V value;
};

#endif
