#ifndef C_SEAT_H
#define C_SEAT_H
#include "Interfaces.h"
#include "CMyArray.h"
#include "CMyString.h"
#include "CMyMatrix.h"

class CSeat : public IPrintable{
private:
    int m_Row;
    int m_Col;
    CMyString m_SeatCode;
    bool m_IsVip;
    bool m_IsBooked;
public:


    CSeat() : m_Row(0), m_Col(0), m_SeatCode("A01"), m_IsVip(false), m_IsBooked(false){}
    CSeat(int row = 0, int col = 0, bool isVip = false, bool isBooked = false) :
    m_Row(row), m_Col(col), m_SeatCode(BuildSeatCode(row, col)), m_IsVip(isVip), m_IsBooked(isBooked) { SetPosition(row, col);}
    virtual ~CSeat() = default;

    static CMyString BuildSeatCode(int row, int col);

    int GetRow() const;
    int GetCol() const;
    CMyString GetSeatCode() const;
    bool IsVip() const;
    bool isBooked() const;
    CMyString GetDisplaySymbol() const;

    void SetPosition(int row, int col);
    void SetVip(bool isVip);
    void Book();
    void Cancel();
    void Reset();
    
    virtual void PrintInfo() const override;
};
    
#endif