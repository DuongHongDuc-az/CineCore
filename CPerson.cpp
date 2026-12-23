#include "CPerson.h"
CMyString CPerson :: GetId() const{
    return m_Id;
}

CMyString  CPerson :: GetFullName() const{
    return m_FullName;
}

CMyString CPerson :: GetPhone() const{
    return m_Phone;
}

void  CPerson :: SetId(const CMyString& id){
    CMyString trimmed = id.Trim();
    if(trimmed.Length() == 0){
        throw invalid_argument("CPerson::SetId:: Invalid ID");
    }
    m_Id = trimmed;
}

void CPerson :: SetFullName(const CMyString& fullName){
    CMyString trimmed = fullName.Trim();
    if(trimmed.Length() == 0){
        throw invalid_argument("CPerson::SetId:: Invalid Full Name");
    }
    m_Id = trimmed;
}

void CPerson :: SetPhone(const CMyString& phone){
    CMyString trimmed = phone.Trim();
    int len = trimmed.Length();
    if(len < 9 || len > 11) throw invalid_argument("CMyPerson::SetPhone: Invalid phone");
    for(int i = 0; i < len; i++){
        if(trimmed[i] < '0' || trimmed[i] > '9'){
            throw invalid_argument("CMyPerson::SetPhone: Invalid phone");
        }
    }
    m_Phone = phone;
}

void CPerson :: PrintInfo() const{
    cout << "ID: " << m_Id << " | Full Name: " << m_FullName << " | Phone: " << m_Phone;
}

CMyString CPerson :: ToFileString() const{
    CMyString sep(",");
    return m_Id + sep + m_FullName + sep + m_Phone;
}

void CPerson :: FromFileString(const CMyString& line){
    CMyArray<CMyString> parts = line.Split(',');
    if(parts.GetSize() < 3){
        throw invalid_argument("CPerson::FromFileString: Not enough CSV fields");
    }

    SetId(parts[0]);
    SetFullName(parts[1]);
    SetPhone(parts[2]);
}