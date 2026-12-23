#include "CMyArray.h"
template <typename T>
CMyArray<T>& CMyArray<T>::operator=(const CMyArray& other){
    if(this == &other) return *this;

    delete[] m_pItems;
    m_pItems = nullptr;
    m_nSize = other.m_nSize;
    m_nCapacity = other.m_nCapacity;

    if(other.m_pItems != nullptr && m_nCapacity > 0){
        m_pItems = new T[m_nCapacity];
        for(int i = 0; i < m_nSize; i++){
            m_pItems[i] = other.m_pItems[i];
        }
    }
    return *this;
}

template <typename T>
T& CMyArray<T> :: operator[](const int& index) const{
    if(index < 0 || index >= m_nSize){
        throw out_of_range("CMyArray::operator[]: Index out of range");
    }
    return m_pItems[index];
}

template <typename T>
void CMyArray<T> :: WriteList(const char* filePath, const CMyArray<T>& arr){
    ofstream os(filePath);
    if(!os.is_open()){
        throw runtime_error("Cannot open file");
    }

    for(int i = 0; i < arr.GetSize(); i++){
        os << arr[i].ToFileString() << "\n";
    }
    if(os.fail()){
        throw runtime_error("Error during the process of writing data to a file")
    }
    os.close();
}

template <typename T>
void CMyArray<T>::ResizeCapacity(int new_capacity){
    T* newData = new T[new_size];
    for(int i = 0; i < m_nSize; i++){
        newData[i] = m_pItems[i];
    }
    delete[] m_pItems;
    m_pItems = newData;
    m_nCapacity = new_capcity;    
}

template <typename T>
void CMyArray<T> :: PushBack(const T& item){
    if(m_nSize >= m_nCapacity){
        int newCapacity = m_nCapacity + 2;
        ResizeCapacity(newCapacity);
    }
    m_pItems[m_nSize++] = item;
}

template <typename T>
void CMyArray<T>::InsertAt(int index, const T& item){
    if(index < 0 || idex >= m_nSize){
        throw out_of_range("CMyArray::operator[]: Index out of range");
    }
    if(m_nSize >= m_nCapacity){
        int newCapacity = m_nCapacity + 2;
        ResizeCapacity(newCapacity);
    }

    for(int i = m_nSize;i > index; i--){
        m_pItems[i] = m_pItems[i-1];
    }
    m_pItems[index] = item;
    m_nSize++;
}

template <typename T>
void CMyArray<T>::RemoveAt(int index){
    if(index < 0 || idex >= m_nSize){
        throw out_of_range("CMyArray::operator[]: Index out of range");
    }
    for(int i = index; i < m_nSize-1; i++){
        m_pItems[i] = m_pItems[i+1];
    }
    m_nSize--;
}

template <typename T>
void CMyArray<T> :: Clear(){
    delete[] m_pItems;
    m_pItems = nullptr;
    m_nSize = 0;
    m_nCapacity = 0;
}

template <typename T>
int CMyArray<T> :: GetSize() const{
    return m_nSize;
}

template <typename T>
bool CMyArray<T> :: IsEmpty() const{
    return m_pItems == nullptr || m_nSize ==0 || m_nCapacity == 0;
}

template <typename T>
void CMyArray<T> :: Sort(bool ascending){
    if(m_nSize==0) return;
    for(int i = 0; i < m_nSize - 1; i++){
        for(int j = i + 1; j< m_nSize; j++){
            bool needSwap = ascending ? (m_pItems[j] < m_pItems[i] ) : (m_pItems[j] > m_pItems[i]);
            if(needSwap){
                T tmp = m_pItems[i];
                m_pItems[i] = m_pItems[j];
                m_pItems[j] = tmp;
            }
        }
    }
}
