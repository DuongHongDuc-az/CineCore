#ifndef C_CUSTOMER_H
#define C_CUSTOMER_H

#include "CPerson.h"
#include "CMyString.h"

class CCustomer: public CPerson{
private:
    int m_LoyaltyPoints;
    CMyString m_MembershipTier;
public:
    CCustomer(const CMyString& id = "", const CMyString& fullname = "", const CMyString& phone = "", const int& loyalPoints = 0): CPerson(id, fullname, phone), m_LoyaltyPoints(loyalPoints), m_MembershipTier() {}
    virtual ~CCustomer() = default;

    int GetPoint() const;
    CMyString GetMembershipTier() const;
    double GetDiscountRate() const;

    void AddRoyalPoints(int points);
    void RedeemRoyalPoints(int points);
    void UpdateMembershipTier();

    virtual void PrintInfo() const override;
    virtual CMyString ToFileString() const override;
    virtual void FromFileString(const CMyString& line) override;
};
#endif