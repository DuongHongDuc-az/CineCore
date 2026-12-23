#ifndef INTERFACES_H
#define INTERFACES_H
#include<iostream>
#include "CMyString.h"
using namespace std;
class IPrintable{
public:
    virtual void PrintInfo() const  = 0;
    virtual ~IPrintable() = default;    
};
class ISerializable{
public:
    virtual CMyString ToFileString() const = 0;
    virtual void FromFileString(const CMyString& line) = 0;
    virtual ~ISerializable() = default;
};
#endif