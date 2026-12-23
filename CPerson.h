#ifndef C_PERSON_H
#define C_PERSON_H
#include<iostream>
#include "CMyString.h"
#include "Interfaces.h"
using namespace std;

class CPerson: public IPrintable, public ISerializable{ 
protected:
    CMyString m_Id;
    CMyString m_FullName;
    CMyString m_Phone;
public:
    CPerson();
    CPerson(const CMyString& id, const CMyString& fullName, const CMyString& phone): m_Id(id), m_FullName(fullName), m_Phone(phone){}
    virtual ~CPerson() = default;

    CMyString GetId() const;
    CMyString GetFullName() const;
    CMyString GetPhone() const;

    void SetId(const CMyString& id);
    void SetFullName(const CMyString& fullName);
    void SetPhone(const CMyString& phone);

    virtual void PrintInfo() const override;
    virtual CMyString ToFileString() const override;
    virtual void FromFileString(const CMyString& line) override;
};

#endif