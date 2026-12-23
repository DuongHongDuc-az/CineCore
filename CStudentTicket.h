#ifndef C_STUDENT_TICKET_H
#define C_STUDENT_TICKET_H
#include "CTicket.h"

class CStudentTicket : public CTicket{
private:
    CMyString m_StudentId;
public:
    CStudentTicket();
    CStudentTicket(const CMyString& ticketId, const CMyString& showtimeId, const CMyString& movieId, const CMyString& movieTitle, const CMyString& customerId, const CMyString& seatCode, const CMyString& bookingDate, double basePrice, const CMyString& studentId);
    virtual ~CStudentTicket() = default;

    CMyString GetStudentID() const;
    void SetStudentId(const CMyString studentId);

    virtual double CalculatePrice() const override;
    virtual CMyString GetTicketType() const override;
    virtual CTicket* Clone() const override;

    virtual void PrintInfo() const override;
    virtual CMyString ToFileString() const override;
    virtual void FromFileString(const CMyString& line) override;
};

#endif