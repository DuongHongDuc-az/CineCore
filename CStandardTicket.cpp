#include "CStandardTicket.h"

double CStandardTicket :: CalculatePrice() const{
    return m_BasePrice;
}

CMyString CStandardTicket :: GetTicketType() const{
    return CMyString("STANDARD");
}

CTicket* CStandardTicket :: Clone() const{
    return new CStandardTicket(*this);
}

void CStandardTicket :: PrintInfo() const {
    cout << CMyString("[Standard Ticket]");
    CTicket::PrintInfo();
}
CMyString CStandardTicket :: ToFileString() const {
    CMyString sep(",");
    return CMyString("STARDARD") + sep + CTicket::ToFileString();
}
void CStandardTicket :: FromFileString(const CMyString& line) {
    CMyArray<CMyString> parts = line.Split(',');
    if(parts.GetSize() <= 0 || parts[0].Trim().ToUpper() != "STANDARD"){
        throw invalid_argument("Invalid CSV line");
    }
    CTicket::FromFileString(line);
}