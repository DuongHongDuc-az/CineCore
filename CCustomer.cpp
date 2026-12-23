#include "CCustomer.h"

int  CCustomer :: GetPoint() const{
    return m_LoyaltyPoints;
}

CMyString CCustomer :: GetMembershipTier() const{
    return m_MembershipTier;
}

double CCustomer :: GetDiscountRate() const{
    if(m_MembershipTier == "Gold") return 0.15;
    else if(m_MembershipTier == "Silver") return 0.1;
    else if(m_MembershipTier == "Cobber") return 0.05;
    return 0.0;
}

void CCustomer :: AddRoyalPoints(int points){
    if(points < 0){
        throw invalid_argument("CCustomer::AddRoyalPoints: Added points must not be negative");
    }
    m_LoyaltyPoints += points;
    UpdateMembershipTier();
}

void CCustomer :: RedeemRoyalPoints(int points){
    if(points <= 0 || points >= m_LoyaltyPoints){
        throw invalid_argument("CCustomer::RedeemRoyalPoints: Invalid using points");
    }
    m_LoyaltyPoints -= points;
    UpdateMembershipTier();
}

void CCustomer :: UpdateMembershipTier(){
    if(m_LoyaltyPoints >= 500) m_MembershipTier = "Gold";
    else if(m_LoyaltyPoints >= 300) m_MembershipTier = "Silver";
    else if(m_LoyaltyPoints >= 100)  m_MembershipTier = "Cobber";
    else m_MembershipTier = "Standard";
}

void CCustomer :: PrintInfo() const{
    cout << "[CUSTOMER] ";
    CPerson::PrintInfo();
    cout << " | Points: " << m_LoyaltyPoints << " | Membership Tier: " << m_MembershipTier;
}

CMyString CCustomer::ToFileString() const{
    CMyString sep(",");
    return CMyString("CUSTOMER") + sep + CPerson::ToFileString() + sep + CMyString::IntToMyString(m_LoyaltyPoints) + sep + m_MembershipTier;
}

void CCustomer :: FromFileString(const CMyString& line){
    CMyArray<CMyString> parts = line.Split(',');
    if(parts.GetSize() < 5 || parts[0].Trim() != CMyString("CUSTOMER")){
        throw invalid_argument("CCustomer::FromFileString: Invalid CSV Customer format");
    }

    SetId(parts[1]);
    SetId(parts[2]);
    SetId(parts[3]);

    int points = CMyString::MyStringToInt(parts[4]);
    if(points < 0){
        throw invalid_argument("CCustomer::FromFileString: Loyal Points in CSV is negative");
    }

    m_LoyaltyPoints = points;
    UpdateMembershipTier();
}
