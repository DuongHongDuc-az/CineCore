#include "CShowTime.h"

bool CShowTime :: IsValidDate(const CMyString& date){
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

bool CShowTime :: IsValidTime(const CMyString& time){
    CMyString trimmed = time.Trim();
    if(trimmed.Length() != 8) return false;
    if(trimmed[2] != ':' || trimmed[5] != ':') return false;

        for(int i = 0; i < 8; i++){
        if(i == 2 || i == 5) continue;
        if(trimmed[i] < '0' || trimmed[i] > '9') return false;
    }

    
    int hour = (trimmed[0] - '0') * 10 + (trimmed[1] - '0');
    int minute = (trimmed[3] - '0') * 10 + (trimmed[4] - '0');
    int second = 2000 + (trimmed[6] - '0') * 10 + (trimmed[7] - '0');

    return hour >= 0 && hour <= 23 && minute >= 0 && minute <= 59 && second >= 0 && second <= 59;
}

CMyString CShowTime :: GetShowTimeId() const{return m_ShowTimeId;}
CMyString CShowTime :: GetMovieId() const{return m_MovieId;}
CMyString CShowTime :: GetRoomId() const{return m_RoomId;}
CMyString CShowTime :: GetRoomName() const{return m_Room.GetRoomName();}
CMyString CShowTime :: GetShowDate() const{return m_ShowDate;}
CMyString CShowTime :: GetStartTime() const{return m_StartTime;}
const CRoom& CShowTime :: GetRoom() const{return m_Room;}

int CShowTime :: GetRoomRows() const{return m_Room.GetRows();}
int CShowTime :: GetRoomCols() const{return m_Room.GetCols();}
int CShowTime :: GetTotalSeats() const{return m_Room.GetTotalSeats();}
int CShowTime :: GetBookedSeatCount() const{return m_Room.GetBookedSeatCount();}
int CShowTime :: GetAvailableSeatCount() const{return m_Room.GetAvailableSeatCount();}

void CShowTime :: SetShowTimeId(const CMyString& showTimeId){
    CMyString trimmed = showTimeId.Trim();
    if(trimmed.Length() <= 0){
        throw invalid_argument("CShowTime::SetShowTimeId: Invalid Show Time ID");
    }
}

void CShowTime :: SetMovieId(const CMyString& movieId){
    CMyString trimmed = movieId.Trim();
    if(trimmed.Length() <= 0){
        throw invalid_argument("CShowTime::SetMovieId: Invalid Movie ID");
    }
}

void CShowTime :: SetShowDate(const CMyString& showDate){
    CMyString trimmed = showDate.Trim();
    if(!IsValidDate(trimmed)){
        throw invalid_argument("CShowTime::SetShowDate: Invalid Date");
    }
    m_ShowDate = trimmed;
}

void CShowTime :: SetStartTime(const CMyString& startTime){
    CMyString trimmed = startTime.Trim();
    if(!IsValidTime(trimmed)){
        throw invalid_argument("CShowTime::SetStartTime: Invalid Start Time");
    }
}

bool CShowTime :: ParseSeatCode(const CMyString& seatCode, int& outRow, int& outCol) const{
    return m_Room.ParseSeatCode(seatCode, outRow, outCol);
}

CMyString CShowTime :: GetSeatCode(int r, int c) const{
    return m_Room.GetSeatCode(r, c);
}

bool CShowTime :: IsSeatBooked(int r, int c) const{
    return m_Room.IsSeatBooked(r, c);
}

bool CShowTime :: IsSeatVip(int r, int c) const{
    return m_Room.IsSeatVIP(r, c);
}

void CShowTime :: BookSeat(int r, int c){
    return m_Room.BookSeat(r, c);
}

void CShowTime :: CancelSeat(int r, int c){
    return m_Room.CancelSeat(r, c);
}

void CShowTime :: BookSeatByCode(const CMyString& seatCode){
    return m_Room.BookSeatByCode(seatCode);
}

void CShowTime :: CancelSeatByCode(const CMyString& seatCode){
    return m_Room.CancelSeatByCode(seatCode);
}

void CShowTime :: DisplaySeatMap() const {
    cout << "\n[SCREENING: " << m_ShowTimeId << "] Film: " << m_MovieId
    << " | Date: " << m_ShowDate << " | Start Time: " << m_StartTime;
    m_Room.DisplaySeatMap();  
}

void CShowTime :: PrintInfo() const{
    cout << "[SCREENING] ID: " << m_ShowTimeId
         << " | Film: " << m_MovieId
         << " | Room: " <<  m_Room.GetRoomName() << " (" << m_RoomId << " )"
         << " | Date: " << m_ShowDate << " " << m_StartTime << " | Empty Seat: " << GetAvailableSeatCount() << "/" << GetTotalSeats(); 
}

CMyString CShowTime :: ToFileString() const{
    CMyArray<CMyString> booked = m_Room.GetBookedSeatCodes();
    CMyString BookedStr("");
    if(booked.GetSize() == 0){
        BookedStr = CMyString("NONE");
    }
    else{
        for(int i = 0; i < booked.GetSize(); i++){
            if ( i > 0) BookedStr += (";");
            BookedStr += booked[i];
        }
    }

    CMyString sep(",");
    return CMyString("SHOWTIME") + sep + m_ShowTimeId + sep + m_MovieId + sep 
    + m_RoomId + sep + m_ShowDate + sep + m_StartTime  + sep
    + m_Room.GetRoomName() + sep + CMyString::IntToMyString(m_Room.GetRows()) + sep
    + CMyString::IntToMyString(m_Room.GetCols()) + sep
    + CMyString::IntToMyString(m_Room.GetVipStartRow()) + sep + CMyString::IntToMyString(m_Room.GetVipEndRow()) + sep
    + BookedStr;
}

void CShowTime :: FromFileString(const CMyString& line){
    CMyArray<CMyString> parts = line.Split(',');
    if(parts.GetSize() < 12 || parts[0].Trim().ToUpper() != CMyString("SHOWTIME")){
        throw invalid_argument("CShowTime::FromFileString: CSV Screening Format is invalid");
    }

    CMyString showTimeId = parts[1].Trim();
    CMyString movieId = parts[2].Trim();
    CMyString roomId = parts[3].Trim();
    CMyString showDate = parts[4].Trim();
    CMyString startTime = parts[5].Trim();
    CMyString roomName = parts[6].Trim();
    int rows = CMyString::MyStringToInt(parts[7]);
    int cols = CMyString::MyStringToInt(parts[8]);
    int vipStart = CMyString::MyStringToInt(parts[9]);
    int vipEnd = CMyString::MyStringToInt(parts[10]);
    CMyString bookedField = parts[11].Trim();

    CRoom tempRoom(roomId, roomName, rows, cols, vipStart, vipEnd);
    if(bookedField.Length() > 0 && bookedField.ToUpper() != CMyString("NONE")){
        CMyArray<CMyString> codes = bookedField.Split(';');
        for(int i = 0; i < codes.GetSize(); i++){
            CMyString code = codes[i].Trim();
            if(code.Length() > 0){
                tempRoom.BookSeatByCode(code);
            }
        }
    }

    CShowTime temp;
    temp.SetShowTimeId(showTimeId);
    temp.SetMovieId(movieId);
    temp.SetShowDate(showDate);
    temp.SetStartTime(startTime);
    temp.m_RoomId = roomId;
    temp.m_Room = tempRoom;

    *this = temp;
}