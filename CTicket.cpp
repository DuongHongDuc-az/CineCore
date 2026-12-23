#include "CTicket.h"

bool CTicket :: IsValidDate(const CMyString& date){
    CMyString trimmed = date.Trim();
    if(trimmed.Length() != 10) return false;
    
    for(int i = 0; i < 10; i++){
        if(i == 2 || i == 5) continue;
        if(trimmed[i] < '0' || trimmed[i] > '9') return false;
    }

    int day = (trimmed[0] - '0') * 10 + (trimmed[1] - '0');
    int month = (trimmed[3] - '0') * 10 + (trimmed[4] - '0');
    int year = (trimmed[6] - '0') * 1000 + (trimmed[7] - '0') * 100
              + (trimmed[8] - '0') * 10 + (trimmed[9] - '0');
    
    if(year < 1900 || month < 1 || month  > 12 | day < 1) return false;

    int maxDay = 31;
    if(month == 4 || month == 6 || month == 9 || month == 11){
        maxDay = 30;
    }
    else if(month == 2){
        bool isLeap = (year % 4 == 0 && year % 100 != 0) || (year % 400 ==0);
        maxDay = isLeap ? 29 : 28;
    }
    return day <= maxDay;
}

CMyString CTicket:: GetTicketId() const{return m_TicketId;}
CMyString CTicket :: GetShowTimeId() const{return m_ShowTimeId;}
CMyString CTicket :: GetMovieId() const{return m_MovieId;}
CMyString CTicket :: GetMovieTitle() const{return m_MovieTitle;}
CMyString CTicket :: GetCustomerId() const{return m_CustomerId;}
CMyString CTicket :: GetSeatCode() const{return m_SeatCode;}
CMyString CTicket :: GetBookingDate() const{return m_BookingDate;}
double CTicket :: GetBasePrice() const{return m_BasePrice;}

void CTicket :: SetTicketId(const CMyString& ticketId){
    CMyString trimmed = ticketId.Trim();
    if(trimmed.Length() <= 0){
        throw invalid_argument("CTicket::SetTicketId: Invalid Ticket ID");
    }
    m_TicketId = trimmed;
}

void CTicket :: SetShowTimeId(const CMyString& showTimeId){
    CMyString trimmed = showTimeId.Trim();
    if(trimmed.Length() <= 0){
        throw invalid_argument("CTicket::SetShowTimeId: Invalid Show Time ID");
    }
    m_ShowTimeId = trimmed;
}

void CTicket :: SetMovieId(const CMyString& movieId){
    CMyString trimmed = movieId.Trim();
    if(trimmed.Length() <= 0){
        throw invalid_argument("CTicket::SetMovieId: Invalid Movie ID");
    }
    m_MovieId = trimmed;
}

void CTicket ::  SetMovieTitle(const CMyString& movieTitle){
    CMyString trimmed = movieTitle.Trim();
    if(trimmed.Length() <= 0){
        throw invalid_argument("CTicket::SetMovieTitle: Invalid Show Time ID");
    }
    m_MovieTitle = trimmed;
}

void CTicket :: SetCustomerId(const CMyString& customerId){
    CMyString trimmed = customerId.Trim();
    if(trimmed.Length() <= 0){
        throw invalid_argument("CTicket::SetCustomerId: Invalid Customer ID");
    }
    m_CustomerId = trimmed;
}

void CTicket :: SetSeatCode(const CMyString& seatCode){
    CMyString trimmed = seatCode.Trim();
    if(trimmed.Length() <= 0){
        throw invalid_argument("CTicket::SetSeatCode: Invalid Seat Code");
    }
    m_SeatCode = trimmed;
}

void CTicket :: SetBookingDate(const CMyString& bookingDate){
    CMyString trimmed = bookingDate.Trim();
    if(!IsValidDate(trimmed)){
        throw invalid_argument("CTicket::SetBookingDate: Invalid Booking Date");
    }
    m_BookingDate = trimmed;
}

void CTicket :: SetBasePrice(double basePrice){
    if(basePrice <= 0){
        throw invalid_argument("CMovie::SetBasePrice: Invalid Base Price");
    }
    m_BasePrice = basePrice;
}

void CTicket :: PrintInfo() const{
    cout << "Ticket ID: " << m_TicketId << " | Show Time ID: " << m_ShowTimeId << " | Movie ID: " << m_MovieId << " | Movie Title: " << m_MovieTitle
    << " | Customer ID: " << m_CustomerId << " | Seat Code: " << m_SeatCode << " | Booking Date: " << m_BookingDate << " | Base Price" << m_BasePrice;  
}

CMyString CTicket :: ToFileString() const{
    CMyString sep(",");
    return m_TicketId + sep + m_ShowTimeId + sep + m_MovieId + m_MovieTitle + m_CustomerId + m_SeatCode + m_BookingDate + CMyString::DoubleToMyString(m_BasePrice);
}

void CTicket :: FromFileString(const CMyString& line) {
    CMyArray<CMyString> parts = line.Split(',');
    if(parts.GetSize() < 9){
        throw invalid_argument("CTicket::FromFileString: Do not enough field");
    }

    SetTicketId(parts[1]);
    SetShowTimeId(parts[2]);
    SetMovieId(parts[3]);
    SetMovieTitle(parts[4]);
    SetCustomerId(parts[5]);
    SetSeatCode(parts[6]);
    SetBookingDate(parts[7]);
    SetBasePrice(CMyString::MyStringtoDouble(parts[8]));
}