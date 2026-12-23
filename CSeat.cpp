#include "CSeat.h"

CMyString CSeat :: BuildSeatCode(int row, int col){
    if(row < 0 || row > 26 || col < 0 || col >= 99){
        throw out_of_range("CSeat::BuildSeatCode:: Position above the limt (A01 - Z99)");
    }
    CMyString rowStr = CMyString::RowIndexToLetter(row);
    int colNum = col + 1;
    CMyString colStr = (colNum < 10) ? (CMyString("0") + CMyString::IntToMyString(colNum)) : CMyString::IntToMyString(colNum);
    return rowStr + colStr;
}

int CSeat :: GetRow() const{return m_Row;}
int CSeat :: GetCol() const{return m_Col;}
CMyString CSeat :: GetSeatCode() const{return m_SeatCode;}
bool CSeat :: IsVip() const{return m_IsVip;}
bool CSeat :: isBooked() const{return m_IsBooked;}

CMyString  CSeat :: GetDisplaySymbol() const{
    if(m_IsBooked) return CMyString("[X]");
    if(m_IsVip) return CMyString("[V]");
    return CMyString("[0]");
}

void CSeat :: SetPosition(int row, int col){
    m_SeatCode = BuildSeatCode(row, col);
    m_Row = row;
    m_Col = col;
}

void CSeat :: SetVip(bool isVip){
    m_IsVip = isVip;
}
void CSeat :: Book(){
    if(m_IsBooked){
        throw runtime_error("CSeat::Book: The seat was booked");
    }
    m_IsBooked = true;
}

void CSeat :: Cancel(){
    if(!m_IsBooked){
        throw runtime_error("CSeat::Cancel: The seat is empty, cannot cancel");
    }
    m_IsBooked = false;
}

void CSeat :: Reset(){
    m_IsBooked = false;
}

void CSeat :: PrintInfo() const{
    cout << "Seat" << m_SeatCode
         << " | Type: "  << (m_IsVip ? CMyString("VIP") : CMyString("Standard"))
         << " | Status: " << (m_IsBooked ? CMyString("Booked") : CMyString("Empty"))
         << " " << GetDisplaySymbol();
}