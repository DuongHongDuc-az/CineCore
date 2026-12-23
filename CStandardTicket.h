#ifndef C_STANDARD_TICKET_H
#define C_STANDARD_TICKET_H
#include "CTicket.h"

class CStandardTicket: public CTicket{
public:
    CStandardTicket();
    CStandardTicket(const CMyString& ticketId, const CMyString& showtimeId, const CMyString& movieId, const CMyString& movieTitle, const CMyString& customerId, const CMyString& seatCode, const CMyString& bookingDate, double basePrice);
    virtual ~CStandardTicket() = default;

    virtual double CalculatePrice() const override;
    virtual CMyString GetTicketType() const override;
    virtual CTicket* Clone() const override;

    virtual void PrintInfo() const override;
    virtual CMyString ToFileString() const override;
    virtual void FromFileString(const CMyString& line) override;
};
#endif