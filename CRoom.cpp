#include "CRoom.h"

void CRoom :: InitializeGrid(int rows, int cols, int vipStartRow, int vipEndRow){
    if(rows < 1 || rows > 26 || cols < 1 || cols > 99){
        throw invalid_argument("CRoom: The rows must be in [1..26] and the cols must be in [1..99]");
    }

    if(vipStartRow != -1 || vipEndRow != -1){
        if(vipStartRow < 0 || vipEndRow < vipStartRow || vipEndRow >= rows){
            throw invalid_argument("CRoom:Invalid range of VIP items");
        }
    }

    CMyMatrix<CSeat> newGrid(rows, cols);

    for(int r = 0; r < rows; r++){
        bool isVipRow (vipStartRow >= 0 && vipEndRow >= 0 && r>= vipStartRow && r <= vipEndRow);
        for(int c = 0; c < cols; c++){
            newGrid.SetAt(r, c, CSeat(r, c, isVipRow, false));
        }
    }

    m_SeatGrid = newGrid;
    m_VipStartRow = vipStartRow;
    m_VipEndRow = vipEndRow;
}

CMyString CRoom :: GetRoomId() const{return m_RoomId;}
CMyString CRoom :: GetRoomName() const{return m_RoomName;}
int CRoom :: GetRows() const{return m_SeatGrid.GetRows();}
int CRoom :: GetCols() const{return m_SeatGrid.GetCols();}
int CRoom :: GetVipStartRow() const{return m_VipStartRow;}
int CRoom :: GetVipEndRow() const{return m_VipEndRow;}
int CRoom :: GetTotalSeats() const{return m_SeatGrid.GetSize();}

int CRoom :: GetBookedSeatCount() const{
    int count = 0;
    for(int r = 0; r < m_SeatGrid.GetRows(); r++){
        for(int c = 0; c < m_SeatGrid.GetCols(); c++){
            if(m_SeatGrid.GetAt(r, c).isBooked()) count++;
        }
    }
    return count;
}
int CRoom ::GetAvailableSeatCount() const{
    return GetTotalSeats() - GetBookedSeatCount();
}
int CRoom :: GetAvailableVIPSeatCount() const{
       int count = 0;
    for(int r = 0; r < m_SeatGrid.GetRows(); r++){
        for(int c = 0; c < m_SeatGrid.GetCols(); c++){
            if(m_SeatGrid.GetAt(r, c).IsVip() && !m_SeatGrid.GetAt(r, c).isBooked()) count++;
        }
    }
    return count;
}

const CMyMatrix<CSeat>& CRoom :: GetSeatGrid() const{return m_SeatGrid;}
const CSeat& CRoom :: GetSeatAt(int r, int c) const{return m_SeatGrid.GetAt(r, c);}
CMyString CRoom :: GetSeatCode(int r, int c) const{return m_SeatGrid.GetAt(r, c).GetSeatCode();}
bool  CRoom :: IsSeatBooked(int r, int c) const{return m_SeatGrid.GetAt(r, c).isBooked();}
bool CRoom :: IsSeatVIP(int r, int c) const{return m_SeatGrid.GetAt(r, c).IsVip();}

CMyArray<CMyString> CRoom :: GetBookedSeatCodes() const{
    CMyArray<CMyString> booked;
    for(int r = 0; r < m_SeatGrid.GetRows(); r++){
        for(int c = 0; c < m_SeatGrid.GetCols(); c++){
            if(m_SeatGrid.GetAt(r, c).isBooked()) booked.PushBack(m_SeatGrid.GetAt(r, c).GetSeatCode());
        }
    }
    return booked;
}

void CRoom :: SetRoomId(const CMyString& roomId){
    CMyString trimmed = roomId.Trim();
    if(trimmed.Length() <= 0){
        throw invalid_argument("CRoom::SetRoomId: Invalid Room's ID");
    }
    m_RoomId = trimmed;
}

void CRoom :: SetRoomName(const CMyString& roomName){
    CMyString trimmed = roomName.Trim();
    if(trimmed.Length() <= 0){
        throw invalid_argument("CRoom::SetRoomId: Invalid Room's Name");
    }
    m_RoomName = trimmed;
}

void CRoom :: SetVIPRowRange(int vipStartRow, int vipEndRow){
    int rows = m_SeatGrid.GetRows();
    int cols = m_SeatGrid.GetCols();
    if(vipStartRow != -1 || vipEndRow != -1){
        if(vipStartRow < 0 || vipEndRow < vipStartRow || vipEndRow >= rows){
            throw invalid_argument("CRoom::SetVupRowRange: Row's range is invalid");
        }
    }

    m_VipStartRow = vipStartRow;
    m_VipEndRow = vipEndRow;

    for(int r = 0; r < rows; r++){
        bool isVipRow = (m_VipStartRow >=0 && m_VipEndRow >= 0 || r >= m_VipStartRow || r >= m_VipEndRow);
        for(int c = 0; c < cols; c++){
            m_SeatGrid.GetAt(r, c).SetVip(isVipRow);
        }
    }
}

void CRoom ::  SetSeatVIP(int r, int c, bool isVIP){
    m_SeatGrid.GetAt(r, c).SetVip(isVIP);
}

void CRoom :: ResizeRoom(int newRows, int newCols){
    if(newRows < 1 || newRows > 26 || newCols < 1 || newCols > 99){
        throw invalid_argument("CRoom:: ResizeRoom: The size must be in [1..26] x [1..99 ");
    }

    int oldRows = m_SeatGrid.GetRows();
    int oldCols = m_SeatGrid.GetCols();

    if(m_VipStartRow >= newRows){
        m_VipStartRow = -1; m_VipEndRow = -1;
    }
    else if(m_VipEndRow >= newRows){
        m_VipEndRow = newRows -1;
    }

    m_SeatGrid.Resize(newRows, newCols);

    for(int r = 0; r < newRows; r++){
        bool isVipRow = (m_VipStartRow >=0 && m_VipEndRow >= 0 || r >= m_VipStartRow || r >= m_VipEndRow);
        for(int c = 0; c < newCols; c++){
            m_SeatGrid.SetAt(r, c, CSeat(r, c, isVipRow, false));
        }
    }

}

bool CRoom :: ParseSeatCode(const CMyString& seatCode, int& outRow, int& outCol) const{
    CMyString trimmed = seatCode.Trim().ToUpper();
    if(trimmed.Length() < 2) return false;

    char rowChar = trimmed[0];
    if(rowChar < 'A' || rowChar > 'Z') return false;
    int r = rowChar - 'A';

    CMyString colPart = trimmed.SubString(1, trimmed.Length() - 1);
    int colNum = 0;
    for(int i = 0; i < colPart.Length(); i++){
        char ch = colPart[i];
        if(ch < '0' || ch > '9') return false;
        colNum = colNum * 10 + (ch - '0');
        if(colNum > 99) return false;
    }
    if(colNum < 1) return false;

    int c = colNum - 1;
    if(r < 0 || r >= m_SeatGrid.GetRows() || c < 0 || c >= m_SeatGrid.GetCols()){
        return false;
    }

    outRow = r;
    outCol = c;
    return true;
}

void CRoom :: BookSeat(int r, int c){
    m_SeatGrid.GetAt(r, c).Book();
}

void CRoom :: CancelSeat(int r, int c){
    m_SeatGrid.GetAt(r, c).Cancel();
}

void CRoom :: BookSeatByCode(const CMyString& seatCode){
    int r = -1, c = -1;
    if(!ParseSeatCode(seatCode, r, c)){
        throw out_of_range("CRoom::BookSeatByCode: The seat is invalid or above the limit");
    }
    BookSeat(r, c);
}

void CRoom :: CancelSeatByCode(const CMyString& seatCode){
    int r = -1, c = -1;
    if(!ParseSeatCode(seatCode, r, c)){
        throw out_of_range("CRoom::CancelSeatByCode: The seat is invalid or above the limit");
    }
    CancelSeat(r, c);
}

void CRoom :: ResetAllBookings(){
    for(int r = 0; r < m_SeatGrid.GetRows(); r++){
        for(int c = 0; c < m_SeatGrid.GetCols(); c++){
            m_SeatGrid.GetAt(r, c).Reset();
        }
    }
}

void CRoom :: DisplaySeatMap() const{
    int rows = m_SeatGrid.GetRows();
    int cols = m_SeatGrid.GetCols();

    if(rows == 0 || cols == 0){
        cout << "Room: " << m_RoomId << " have been not create.";
        return;
    }

    cout << "\n--- Seating Chart: " << m_RoomName << " (" << m_RoomId << " ) ---" << endl;
    cout << "   ";
    for(int c = 0; c < cols ; c++){
        cout << "==";
        if(c < cols - 1) cout << "==";
    }
    cout << endl;
    cout << "    [ SCREEN ]" << endl;
    cout << "   ";
    for(int c = 0; c < cols; c++){
        int colNum = c + 1;
        cout << " ";
        if (colNum < 10) cout << "0";
        cout << colNum << " ";
    }
    cout << endl;

    for(int r = 0; r < rows; r++){
        cout << CMyString::RowIndexToLetter(r) << " ";
        for(int c = 0; c < cols; c++){
            cout << m_SeatGrid.GetAt(r, c).GetDisplaySymbol() << " ";
        }
        cout << endl;
    }

    cout << "[0]: Empty Seat | [V] Vip Seat | [X] Booked Seat" << endl;
    cout << "Empty Seats: " << GetAvailableSeatCount() << " / " << GetTotalSeats() << " seat (Seat Vip: " << GetAvailableVIPSeatCount() << " )" << endl;
}

void CRoom :: PrintInfo() const{
    cout << "[SCREENING ROOM] Room ID: " << m_RoomId
    << " | Room Name: " << m_RoomName
    << " | Size: " << m_SeatGrid.GetRows() << "x" <<m_SeatGrid.GetCols()
    << " |Vip Rows: "; 

    if(m_VipStartRow >= 0 && m_VipEndRow >= 0){
        cout << CMyString::RowIndexToLetter(m_VipStartRow) << "-" << CMyString::RowIndexToLetter(m_VipEndRow);
    }
    else{
        cout << "Empty";
    }
    cout << " | Empty: " << GetAvailableSeatCount() << "/" << GetTotalSeats() << endl; 
}

CMyString CRoom :: ToFileString() const{
    CMyString sep(",");
    return CMyString("ROOM") + sep + m_RoomId + sep + m_RoomName + sep
    + CMyString::IntToMyString(m_SeatGrid.GetRows()) + sep + CMyString::IntToMyString(m_SeatGrid.GetCols()) + sep
    + CMyString::IntToMyString(m_VipStartRow) + sep + CMyString::IntToMyString(m_VipEndRow);
}

void CRoom ::  FromFileString(const CMyString& line){
    CMyArray<CMyString> parts = line.Split(',');
    if(parts.GetSize() < 7 || parts[0].Trim().ToUpper() != CMyString("ROOM")){
        throw invalid_argument("CRoom::FromFileSTring: Invalid Screening Room CSV");
    }

    CMyString roomId = parts[1].Trim();
    CMyString roomName = parts[2].Trim();
    int rows = CMyString::MyStringToInt(parts[3]);
    int cols =  CMyString::MyStringToInt(parts[4]);
    int vipStart =  CMyString::MyStringToInt(parts[5]);
    int vipEnd =  CMyString::MyStringToInt(parts[6]);

    CRoom temp(roomId, roomName, rows, cols, vipStart, vipEnd);
    *this = temp;

}