#ifndef C_TICKET_H
#define C_TICKET_H
#include<iostream>
#include"Interfaces.h"
#include"CMyArray.h"
#include"CMyString.h"

using namespace std;
class CTicket : public IPrintable, public ISerializable{
protected:
    CMyString m_TicketId;
    CMyString m_ShowTimeId;
    CMyString m_MovieId;
    CMyString m_MovieTitle;
    CMyString m_CustomerId;
    CMyString m_SeatCode;
    CMyString m_BookingDate;
    double m_BasePrice;

    static bool IsValidDate(const CMyString& date);

public:
    CTicket();
    CTicket(const CMyString& ticketId, const CMyString& showtimeId, const CMyString& movieId, const CMyString& movieTitle, const CMyString& customerId, const CMyString& seatCode, const CMyString& bookingDate, double basePrice);
    virtual ~CTicket() = default;

    CMyString GetTicketId() const;
    CMyString GetShowTimeId() const;
    CMyString GetMovieId() const;
    CMyString GetMovieTitle() const;
    CMyString GetCustomerId() const;
    CMyString GetSeatCode() const;
    CMyString GetBookingDate() const;
    double GetBasePrice() const;

    void SetTicketId(const CMyString& ticketId);
    void SetShowTimeId(const CMyString& showTimeId);
    void SetMovieId(const CMyString& movieId);
    void SetMovieTitle(const CMyString& movieTitle);
    void SetCustomerId(const CMyString& customerId);
    void SetSeatCode(const CMyString& seatCode);
    void SetBookingDate(const CMyString& bookingDate);
    void SetBasePrice(double basePrice);

    virtual double CalculatePrice() const = 0;
    virtual CMyString GetTicketType() const = 0;
    virtual CTicket* Clone() const = 0;

    virtual void PrintInfo() const override;
    virtual CMyString ToFileString() const override;
    virtual void FromFileString(const CMyString& line) override;
};

#endif
