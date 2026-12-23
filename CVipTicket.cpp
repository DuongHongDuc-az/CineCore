#include "CVipTicket.h"

double CVipTicket :: GetVipCSurcharge() const{return m_VipSurcharge;}
void CVipTicket :: SetVipSurcharge(double vipSurcharge){
    if(vipSurcharge < 0.0){
        throw invalid_argument("CVipTicket::SetVipSurcharge: Invalid Vip Surcharge");
    }
    m_VipSurcharge = vipSurcharge;
}

double CVipTicket :: CalculatePrice() const{
    return CTicket::GetBasePrice() + m_VipSurcharge;
}
CMyString CVipTicket :: GetTicketType() const{
    return CMyString("VIP");
}
CTicket* CVipTicket :: Clone() const {
    return new CVipTicket(*this);
}

void CVipTicket :: PrintInfo() const{
    cout << "[VIP]";
    CTicket::PrintInfo();
    cout << " | Surcharge: " << m_VipSurcharge;
}

CMyString CVipTicket :: ToFileString() const{
    CMyString sep(",");
    return CMyString("VIP") + sep + CMyString::DoubleToMyString(m_VipSurcharge);
}

void CVipTicket :: FromFileString(const CMyString& line){
    CMyArray<CMyString> parts = line.Split(',');
    if(parts.GetSize() <= 0 || parts[0].Trim().ToUpper() != "VIP"){
        throw invalid_argument("Invalid CSV line");
    }
    CTicket::FromFileString(line);
}
