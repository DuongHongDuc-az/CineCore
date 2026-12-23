#ifndef C_VIP_TICKET_H
#define C_VIP_TICKET_H
#include "CTicket.h"
class CVipTicket : public CTicket{
private:
    double m_VipSurcharge;
public:
    CVipTicket();
    CVipTicket(const CMyString& ticketId, const CMyString& showtimeId, const CMyString& movieId, const CMyString& movieTitle, const CMyString& customerId, const CMyString& seatCode, const CMyString& bookingDate, double basePrice, double vipSurcharge);
    virtual ~CVipTicket() = default;

    double GetVipCSurcharge() const;
    void SetVipSurcharge(double vipSurcharge);
    
    virtual double CalculatePrice() const override;
    virtual CMyString GetTicketType() const override;
    virtual CTicket* Clone() const override;

    virtual void PrintInfo() const override;
    virtual CMyString ToFileString() const override;
    virtual void FromFileString(const CMyString& line) override;

};
#endif