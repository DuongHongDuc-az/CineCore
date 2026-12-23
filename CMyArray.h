#ifndef C_MY_ARRAY_H
#define C_MY_ARRAY_H
#include<iostream>
#include<fstream>
#include <stdexcept>
using namespace std;
template <typename T>
class CMyArray{
private:
    T* m_pItems;
    int m_nSize;
    int m_nCapacity;
public:
    CMyArray(int capacity = 0): m_pItems(nullptr), m_nSize(0), m_nCapacity(capacity){
        if(capacity < 0){
            throw invalid_argument("CMyArray: Capacity cannot be negative");
        }
        if(m_nCapacity > 0){
            m_nCapacity = capacity;
            m_pItems = new T[m_nCapacity];
        }
    }
    CMyArray(const CMyArray& other){
        if(other.m_pItems != nullptr && other.m_nCapacity != 0){
            m_nSize = other.m_nSize;
            m_nCapacity = other.m_nCapacity;
            if(m_pItems != nullptr){
                delete[] m_pItems;
                m_pItems = nullptr;
            }
            m_pItems = new T[m_nCapacity];
            for(int i = 0; i < m_nSize; i++){
                m_pItems[i] = other.m_pItems[i];
            }
        }
    }
    ~CMyArray(){
        if(m_pItems != nullptr){
            delete[] m_pItems;
            m_pItems = nullptr;
        }
        m_nSize = 0;
        m_nCapacity = 0;
    }

    CMyArray<T>& operator=(const CMyArray<T>& other);
    T& operator[](const int& index) const;

    static void WriteList(const char* filePath, const CMyArray<T>& arr);

    void ResizeCapacity(int new_capacity);
    void PushBack(const T& item);
    void InsertAt(int index, const T& item);
    void RemoveAt(int index);
    void Clear();
    int GetSize() const;
    bool IsEmpty() const;
    void Sort(bool);
};
#endif