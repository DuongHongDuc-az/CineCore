#include "CMyMatrix.h"

template <typename T>
CMyMatrix<T>& CMyMatrix<T> :: operator=(const CMyMatrix& other){
    if(this == &other){
        return *this;
    }
    
    if(m_pGrid != nullptr && m_nRows > 0 && m_nCols > 0){
        for(int i = 0; i < m_nRows; i++){
            delete[] m_pGrid[i];
        }
        delete[] m_pGrid;
        m_nCols = other.m_nCols;
        m_nRows = other.m_nRows;
    }

    if(other.m_pGrid != nullptr && m_nRows > 0 && m_nCols > 0){
        m_pGrid = new T*[m_nRows];
        for(int i = 0; i < m_nRows; i++){
            m_pGrid[i] = new T[m_nCols];
            for(int j = 0; j < m_nCols; j++){
                m_pGrid[i][j] = other.m_pGrid[i][j];
            }
        }
    }
    return *this;
}

template <typename T>
T& CMyMatrix<T> :: GetAt(int r, int c) const{
    if(r < 0 || r >= m_nRows || c < 0 || c >= m_nCols){
        throw out_of_range("CMyMatrix::array[]: Index out of range");
    }
    return m_pGrid[r][c];
}

template <typename T>
void CMyMatrix<T> :: SetAt(int r, int c, const T& val){
    if(r < 0 || r >= m_nRows || c < 0 || c >= m_nCols){
        throw out_of_range("CMyMatrix::array[]: Index out of range");
    }
    m_pGrid[r][c] = val;
}

template <typename T>
void CMyMatrix<T>::Resize(int newRows, int newCols){
    if(newRows < 0 || newCols < 0){
        throw invalid_argument("CMyMatrix::Resize: Dimensions cannot be negative");
        return;
    }

    if(newRows == m_nRows && newCols == m_nCols) return;
    if(newRows == 0 || newCols == 0){
        for(int i = 0; i < m_nRows; i++){
            delete[] m_pGrid[i];
        }
        delete[] m_pGrid;
        m_pGrid = nullptr;
        m_nRows = 0;
        m_nCols = 0;
    }

    T** newGrid = new T*[newRows];
    for(int i = 0; i < newRows; i++){
        newGrid[i] = new T[newCols];
    }

    int copyRows = min(m_nRows, newRows);
    int copyCols = min(m_nCols, newCols);

    if(m_pGrid != nullptr){
        for(int i = 0; i < copyRows; i++){
            for(int j = 0; j < copyCols; j++){
                newGrid[i][j] = m_pGrid[i][j];
            }
        }
    }

    for(int i = 0; i < m_nRows; i++){
        delete[] m_pGrid[i];
    }
    delete[] m_pGrid;
    m_pGrid = nullptr;
    m_nRows = 0;
    m_nCols = 0;
    
    m_pGrid = newGrid;
    m_nRows = newRows;
    m_nCols = newCols;
}

template <typename T>
int CMyMatrix<T> :: GetRows() const {return m_nRows;}

template <typename T>
int CMyMatrix<T> :: GetCols() const {return m_nCols;}

template <typename T>
int CMyMatrix<T> :: GetSize() const {return m_nRows * m_nCols;}