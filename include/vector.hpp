#pragma once

#include <algorithm>  // std::max
#include <utility>    // std::move
#include <stdexcept>  // std::out_of_range

namespace dsa{

template <typename T>
class Vector {

private:
    int cap{0};       // capacity of the array
    int sz{0};        // number of actual entries
    T* data{nullptr}; // pointer to array of elements'

    // reallocate backing store to exactly new_cap (>= sz), moving elements
    void reallocate_(int new_cap) {
        if (new_cap == cap) return;
        if (new_cap < sz) sz = new_cap;

        T* new_data = (new_cap > 0) ? new T[new_cap] : nullptr;
        for (int i = 0; i < sz; ++i) new_data[i] = std::move(data[i]);
        delete[] data;
        data = new_data;
        cap  = new_cap;
    }

    void ensure_capacity_for_push_() {
        if (sz == cap) {
            int new_cap = (cap == 0) ? 1 : cap * 2;
            reallocate_(new_cap);
        }
    }

public:
    //empty
    Vector() = default;

    //capacity
    int capacity() const { return cap; }

    //elements stored
    int size() const { return sz; }
    
    // True is empty
    bool empty() const { return (sz == 0); }
    
    //element at index when vector is const
    const T& operator[](int i) const { return data[i]; }
    
    //element at index when vector is non-const
    T& operator[](int i) { return data[i]; }
    
    // at function for const
    const T& at(int i) const {
        if (i < 0 || i >= sz) throw std::out_of_range("Invalid Index");
        return data[i];
    }
    
    // at function for non const
    T& at(int i) {
        if (i < 0 || i >= sz) throw std::out_of_range("Invalid Index");
        return data[i];
    }
    
    // first element
    const T& front() const { return data[0]; }

    // first element
    T& front() { return data[0]; }
    
    // last element
    const T& back() const { return data[sz - 1]; }

    // last element
    T& back() { return data[sz - 1]; }
    
    // insert at end
    void push_back(const T& elem) {
        if (sz == cap) reserve(std::max(1, 2 * cap));
        data[sz] = elem;
        ++sz;
    }

    // remove from end
    void pop_back(){
        --sz;
        shrink();
    }

    // insert at index
    void insert(int i, const T& elem) { 
        if (i < 0 || i > sz) throw std::out_of_range("Invalid Index");
        if (sz == cap) reserve(std::max(1, 2 * cap));
        for (int k = sz - 1; k >= i; --k) data[k + 1] = data[k];
        data[i] = elem;
        ++sz;
    }

    // removes at index
    void erase(int i) {
        if (i < 0 || i >= sz) throw std::out_of_range("Invalid Index");
        for (int k = i + 1; k < sz; ++k) data[k - 1] = data[k];
        --sz;
        shrink();
    }

    //capacity >= minimum
    void reserve(int minimum) {
        if (cap < minimum) reallocate(minimum);
    }
    
    // explicitly reduce the cap to sz and keep at least 1 slot
    void shrink_to_fit()
    {
        if (cap > sz) {
            int new_cap = std::max(1, sz);
            reallocate(new_cap);
        }
    }

    // nested iterator class
    class iterator {
        // needed by Vector's insert and erase
        friend class Vector;
        
        private:
            Vector* vec;
            int ind;   // index within the vector
        public:
            // constructor
            iterator(Vector* v=nullptr, int i=-1){ vec=v; ind=i; }

            //return this->vec->[this->ind];
            T& operator*() const { return vec->data[ind]; }

            // return address of this->vec->[this->ind];
            T* operator->() const { return &(vec->data[ind]); }

            //pre increment overloaded without param
            //ind++; return *this
            iterator& operator++(){ ++ind; return *this; }

            //post increment overloaded with parameter
            //old=*this; ind++; return old
            iterator operator++(int){ iterator old = *this; ++ind; return old; }

            //pre decrementr overloaded without param
            //ind--; return *this
            iterator& operator--(){ --ind; return *this; }
            
            //post decrement overloaded with parameter
            //old=*this; ind--; return old
            iterator operator--(int){ iterator old = *this; --ind; return old; }

            //return vec==rhs.vec && ind==rhs.ind
            bool operator==(iterator rhs) const{ return vec==rhs.vec && ind==rhs.ind; }

            //return !(*this == rhs)
            bool operator!=(iterator rhs) const{ return !(*this == rhs); }
    };

    // nested const_iterator class
    class const_iterator {
        private:
            const Vector* vec;
            int ind;   // index within the vector
        
        public:
            const_iterator(const Vector* v=nullptr, int i=-1){ vec = v; ind=i; }

            //return vec->data[ind]
            const T& operator*() const { return vec->data[ind]; }
            
            //return &vec->data[ind]
            const T* operator->() const { return &(vec->data[ind]); }

            //pre
            //ind++; return *this
            const_iterator& operator++(){ ++ind; return *this; }

            //post
            //old=*this; ind++; return old
            const_iterator operator++(int){ const_iterator old = *this; ++ind; return old; }

            //pre
            //ind--; return *this
            const_iterator& operator--(){ --ind; return *this; }

            //post
            //old=*this; ind--; return old
            const_iterator operator--(int){ const_iterator old = *this; --ind; return old; }

            //return vec==rhs.vec && ind==rhs.ind
            bool operator==(const_iterator rhs) const{ return vec==rhs.vec && ind==rhs.ind; }

            //return !(*this == rhs)
            bool operator!=(const_iterator rhs) const{ return !(*this == rhs); }
    };
public:
    // additional functions of Vector class
    
    //return iterator(this, 0)
    iterator begin(){ return iterator(this, 0); }

    //return iterator(this, sz)
    iterator end(){ return iterator(this, sz); }

    //return const_iterator(this, 0)
    const_iterator begin() const{ return const_iterator(this, 0); }

    //return const_iterator(this, sz)
    const_iterator end() const{ return const_iterator(this, sz); }

    // Inserts an element immediately before iterator position
    //insert(it.ind, elem); return it;
    iterator insert(iterator it, const T& elem){
        insert(it.ind, elem);
        return it;
    }

    // Removes the element at the given iterator position
    //erase(it.ind); return it;
    iterator erase(iterator it){
        erase(it.ind);
        return it; 
    }
    

    // Rule of Five
private:
    // helper to reset storage by moving elements (used by reserve/shrink)
    void reallocate(int new_cap){
        if (new_cap < sz) new_cap = sz;
        reallocate_(new_cap);
    }

    void shrink(){
        if (sz == 0) {
            if (cap != 1) reallocate(1);
        } else if (sz * 4 <= cap && cap > 1) {
            reallocate(std::max(1, cap / 2));
        }
    }

    //sz=other.sz; cap=other.cap
    //if cap==0: data=nullptr
    //else: data=new T[cap]; copy [0..sz)
    void clone(const Vector& other){
        sz = other.sz;
        cap = other.cap;
        if (cap == 0) {
            data = nullptr;
        } else {
            data = new T[cap];
            for (int i = 0; i < sz; ++i) data[i] = other.data[i];
        }
    }

    // non-member swap is used in the slides; we can also provide a member clear
    void clear(){
        // raw array of T: just reset size; elements are trivially left in place
        // (No destructors are invoked since we’re keeping this aligned to the slides)
        sz = 0;
    }

public:
    /// non-member function to swap two vectors (pattern from slides)
    friend void swap(Vector& a, Vector& b){
        using std::swap;
        swap(a.sz,   b.sz);
        swap(a.cap,  b.cap);
        swap(a.data, b.data);
    }

    // Copy constructor
    Vector(const Vector& other){ clone(other); }

    // Copy assignment
    Vector& operator=(const Vector& other){
        if (this != &other) {
            delete[] data;    // clean old state (slides: clear/reset then copy)
            clone(other);     // then copy
        }
        return *this;
    }

    // Move constructor
    Vector(Vector&& other){ swap(*this, other); }

    // Move assignment
    Vector& operator=(Vector&& other){
        if (this != &other) {
            swap(*this, other);
        }
        return *this;
    }

    // deallocate
    ~Vector(){
        delete[] this->data; 
    }

}; //end class Vector
}//end namespace dsa
