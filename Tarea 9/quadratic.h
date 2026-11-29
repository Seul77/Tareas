#ifndef QUADRATIC_H_
#define QUADRATIC_H_

#include <string>
#include <sstream>

template <class Key, class Value>
class Quadratic{
    private: 
        unsigned int (*func) (const Key);
        unsigned int size;
        unsigned int count;

        Key *keys;
        Key initialValue;
        Value *values;
        long indexOf(const Key) const;

    public:
        Quadratic(unsigned int, Key, unsigned int (*f) (const Key));
        ~Quadratic();
        bool put(Key, Value);
        Value get(const Key);
	    std::string toString() const;

};

template <class Key, class Value>
Quadratic<Key, Value>::Quadratic(unsigned int sze, Key initi, unsigned int (*f) (const Key)){
    size = sze;
    keys = new Key[size];
    initialValue = initi;
    for (unsigned int i = 0; i<sze; i++){
        keys[i] = initi;
    }
    values = new Value[size];
    for (unsigned int i = 0; i<sze; i++){
        values[i] = 0;
    }
    func = f;
    count = 0;
}

template <class Key, class Value>
Quadratic<Key, Value>::~Quadratic(){
    size = 0;
    delete [] keys;
    keys = 0;
    delete [] values;
    values = 0;
    func = 0;
    count = 0;
}

template <class Key, class Value>
long Quadratic<Key, Value>::indexOf(const Key k) const{
    unsigned int start;
    start = func(k) % size;
    for (unsigned int j = 0; j <size; j++){
        unsigned int i = (start + j*j) % size;
        if (keys[i] == k){
            return i;
        }            
        if (keys[i] == initialValue){
            return -1;
        }    
    }
    return -1;
}

template <class Key, class Value>
bool Quadratic<Key, Value>::put(Key k, Value v){
    unsigned int start;
    long pos;
    pos = indexOf(k);
    if (pos != -1){
        values[pos] = v;
        return true;
    }
    start = func(k) % size;
	for (unsigned int j = 0; j< size; j++){
        unsigned int i = (start + j*j) % size;
        if (keys[i] == initialValue){
            keys[i] = k;
            values[i] = v;
            count++;
            return true;
        }
    }
    return false;
}

template <class Key, class Value>
Value Quadratic<Key, Value>::get(const Key k){
    long pos = indexOf(k);
    if (pos != -1){
        return values[pos];
    }
}

template <class Key, class Value>
std::string Quadratic<Key, Value>::toString() const {
	std::stringstream aux;

	for (unsigned int i = 0; i < size; i++) {
        if (keys[i] !=initialValue){
		aux << "(" << i << " " <<  keys[i] << " : " << values[i] << ") ";
	}
}
	return aux.str();
}

#endif 