#ifndef C_MY_MATRIX_H
#define C_MY_MATRIX_H
#include<iostream>
#include <stdexcept>
using namespace std;

template <typename T>
class CMyMatrix{
private:
    T** m_pGrid;
    int m_nRows;
    int m_nCols;
public:
    CMyMatrix(int rows = 0, int cols = 0) : m_pGrid(nullptr), m_nCols(0), m_nRows(0) {
        if(rows < 0 || cols < 0){
            throw invalid_argument("CMyMatrix: Dimensions cannot be negative");
        }
        if(rows > 0 && cols >0){
            m_nCols = cols;
            m_nRows = rows;
            m_pGrid = new T*[m_nRows];
            for(int i = 0; i < m_nRows; i++){
                m_pGrid[i] = new T[m_nCols];
            }
        }
    }
    CMyMatrix(const CMyMatrix& other): m_pGrid(nullptr), m_nCols(0), m_nRows(0){
        if(other.m_pGrid != nullptr && other.m_nRows > 0 && other.m_nCols > 0){
            m_nCols = other.m_nCols;
            m_nRows = other.m_nRows;
            for(int i = 0; i < m_nRows; i++){
                m_pGrid[i] = new T[m_nCols];
                for(int j = 0; j < m_nCols; j++){
                    m_pGrid[i][j] = other.m_pGrid[i][j];
                }
            }
        }
        
    }
    ~CMyMatrix(){
        if(m_pGrid != nullptr){
            for(int i = 0; i < m_nRows; i++){
                delete[] m_pGrid[i];
            }
            delete[] m_pGrid;
            m_pGrid = nullptr;
        }
        m_nRows = 0;
        m_nCols = 0;
    }

    CMyMatrix<T>& operator=(const CMyMatrix& other);
    T& GetAt(int r, int c) const;
    void SetAt(int r, int c, const T& val);
    int GetRows() const;
    int GetCols() const;
    int GetSize() const;

    void Resize(int newRows, int newCols);
};

#endif