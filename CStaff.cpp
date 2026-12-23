#include "CStaff.h"
CMyString  CStaff :: GetStaffId() const{return m_Id;}

CMyString  CStaff :: GetShift() const{return m_Shift;}

CMyString  CStaff  :: GetRole() const{return m_Role;}

void CStaff :: SetShift(const CMyString& shift){
    CMyString trimmed = shift.Trim();
    if(trimmed.Length() <= 0){
        throw invalid_argument("CStaff::SetShift: Invalid shift");
    }
    m_Shift = shift;
}

void CStaff :: SetRole(const CMyString& role){
    CMyString trimmed = role.Trim();
    if(trimmed.Length() <= 0){
        throw invalid_argument("CStaff::SetShift: Invalid role");
    }
    m_Role = role;
}

void CStaff :: PrintInfo() const{
    cout << "[STAFF]";
    CPerson::PrintInfo();
    cout << "Shift: " << m_Shift << " | Role: " << m_Role; 
}

CMyString CStaff :: ToFileString() const{
    CMyString sep(",");
    return CMyString("STAFF") + sep + CPerson::ToFileString() + sep + m_Shift + sep + m_Role;
}

void CStaff :: FromFileString(const CMyString& line){
    CMyArray<CMyString> parts = line.Split(',');
    if(parts.GetSize() < 6 || parts[0].Trim() != CMyString("STAFF")){
        throw invalid_argument("CStaff::FromFileString: Invalid CSV Staff format");
    }

    SetId(parts[1]);
    SetFullName(parts[2]);
    SetPhone(parts[3]);
    SetShift(parts[4]);
    SetRole(parts[5]);
}
