#include "CStudentTicket.h"

CMyString CStudentTicket :: GetStudentID() const{return m_StudentId;};
void  CStudentTicket :: SetStudentId(const CMyString studentId){   
    CMyString trimmed = studentId.Trim();
    if(trimmed.Length() <= 0){
        throw invalid_argument("CStudentTicket::SetStudentId: Invalid Student ID");
    }
    m_StudentId = trimmed;
}

double CStudentTicket :: CalculatePrice() const{
    return m_BasePrice*0.8;
}

CMyString CStudentTicket :: GetTicketType() const{
    return CMyString("STUDENT");
}

CTicket* CStudentTicket :: Clone() const{
    return new CStudentTicket(*this);
}

void CStudentTicket :: PrintInfo() const{
    cout << CMyString("[STUDENT]");
    CTicket::PrintInfo();
    cout << CMyString(" | Student ID: ") << m_StudentId;
}

CMyString CStudentTicket :: ToFileString() const{
    CMyString sep(",");
    return CMyString("STUDENT") + sep + CTicket::ToFileString() + sep + m_StudentId;
}

void  CStudentTicket :: FromFileString(const CMyString& line){
    CMyArray<CMyString> parts = line.Split(',');
    if(parts.GetSize() <= 0 || parts[0].Trim().ToUpper() != "STUDENT"){
        throw invalid_argument("Invalid CSV line");
    }
    CTicket::FromFileString(line);
}