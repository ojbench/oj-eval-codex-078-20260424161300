// evil.hpp - Implementation of Evil class per problem statement
#ifndef EVIL_HPP
#define EVIL_HPP

#include <iostream>
using namespace std;

class Evil{
private:
    int st, ed, val;
    int *data;

public:
    // Default constructor: st, ed, val = 0; data initialized to zeros
    Evil() : st(0), ed(0), val(0), data(nullptr) {
        // when st==ed==0, length should be 1 (day 0)
        int len = ed - st + 1; // 1
        data = new int[len];
        for (int i = 0; i < len; ++i) data[i] = 0;
    }

    // Parameterized constructor
    Evil(int st_, int ed_, int val_) : st(st_), ed(ed_), val(val_), data(nullptr) {
        if (ed < st) {
            // Normalize to empty range by making single element
            // but per problem, likely st<=ed in inputs; still guard.
            ed = st;
        }
        int len = ed - st + 1;
        data = new int[len];
        for (int i = 0; i < len; ++i) data[i] = 0;
    }

    // Copy constructor
    Evil(const Evil &other) : st(other.st), ed(other.ed), val(other.val), data(nullptr) {
        int len = ed - st + 1;
        data = new int[len];
        for (int i = 0; i < len; ++i) data[i] = other.data[i];
    }

    // Assignment operator overload
    Evil& operator=(const Evil &other) {
        if (this == &other) return *this;
        // Allocate new array for other's size
        int newLen = other.ed - other.st + 1;
        int *newData = new int[newLen];
        for (int i = 0; i < newLen; ++i) newData[i] = other.data[i];
        // Release old data and assign
        delete [] data;
        st = other.st;
        ed = other.ed;
        val = other.val; // val only increases externally; assignment copies value
        data = newData;
        return *this;
    }

    // Index operator: return reference to data[i] if st<=i<=ed; otherwise data[0] (day st)
    int& operator[](int i) {
        if (i < st || i > ed) {
            return data[0];
        }
        return data[i - st];
    }
    // Const version for reading
    const int& operator[](int i) const {
        if (i < st || i > ed) {
            return data[0];
        }
        return data[i - st];
    }

    // Prefix ++: increment val by 1 and return reference
    Evil& operator++() {
        ++val;
        return *this;
    }
    // Postfix ++: increment val by 1 and return copy before increment
    Evil operator++(int) {
        Evil tmp(*this);
        ++val;
        return tmp;
    }

    // Output operator
    friend ostream& operator<<(ostream &os, const Evil &e) {
        os << e.val << " ";
        int len = e.ed - e.st + 1;
        for (int i = 0; i < len; ++i) {
            os << e.data[i] << " ";
        }
        os << '\n';
        return os;
    }

    void Print(){
        cout << val << " ";
        for(int i = 0;i < ed-st+1;++i)
            cout << data[i] <<" ";
        cout << endl;
    }

    // Destructor
    ~Evil(){
        delete [] data;
        data = nullptr;
    }
};

#endif//EVIL_HPP

