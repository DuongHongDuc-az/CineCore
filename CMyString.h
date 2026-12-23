#ifndef C_MY_STRING_H
#define C_MY_STRING_H
#include<iostream>
#include <stdexcept>
#include "CMyArray.h"
using namespace std;
class CMyString{
private:
    char* m_pData;
    int m_nLength;
public:
    CMyString() : m_pData(nullptr), m_nLength(0){}
    CMyString(const char* str);
    CMyString(const CMyString& other);
    ~CMyString();

    static int CMyStrLen(const char* s) ;
    static void CMyStrCpy(char* dest, const char* src);
    static int CMyStrCmp(const char* s1, const char* s2);
    static void CMyStrCat(char* dest, const char* src);
    static CMyString IntToMyString(int value);
    static int MyStringToInt(const CMyString& str);
    static CMyString DoubleToMyString(double value);
    static double MyStringtoDouble(const CMyString& str);
    static CMyString RowIndexToLetter(int row){
        CMyString alphabet("ABCDEFGHIJKMNOPQTUVWXYZ");
        if(row < 0 || row >= alphabet.Length()){
            throw out_of_range("Index's row above the limt A-Z");
        }
        return alphabet.SubString(row, 1);
    }

    CMyString& operator =(const CMyString& other);
    CMyString operator +(const CMyString& other) const;
    CMyString& operator +=(const CMyString& other);
    char& operator [](const int& index) const;
    bool operator ==(const CMyString& other) const;
    bool operator !=(const CMyString& other) const;
    bool operator <(const CMyString& other) const;
    bool operator >(const CMyString& other) const;
    friend istream& operator >>(istream& is, CMyString& s);
    friend ostream& operator <<(ostream& os, const CMyString& s);

    int Length() const;
    CMyString SubString(int start, int count) const;
    CMyString ToUpper() const;
    CMyString ToLower() const;
    CMyString Trim() const;
    int Find(const CMyString& sub) const;
    CMyArray<CMyString> Split(char delimiter) const;
};

#endif