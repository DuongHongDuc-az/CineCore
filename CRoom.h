#ifndef C_ROOM_H
#define C_ROOM_H
#include "CSeat.h"

class CRoom : public IPrintable, public ISerializable{
private:
    CMyString m_RoomId;
    CMyString m_RoomName;
    CMyMatrix<CSeat> m_SeatGrid;
    int m_VipStartRow;
    int m_VipEndRow;

    void InitializeGrid(int rows, int cols, int vipStarRow, int vipEndRow);
public:
    CRoom() : m_RoomId(""), m_RoomName(""), m_VipStartRow(-1), m_VipEndRow(-1) {}
    CRoom(const CMyString& roomId, const CMyString& roomName, int rows, int cols, int vipStartRow = -1, int vipEndRow  = -1) :
    m_RoomId(roomId), m_RoomName(roomName), m_VipStartRow(vipStartRow), m_VipEndRow(vipEndRow) {
        SetRoomId(roomId);
        SetRoomName(roomName);
        InitializeGrid(rows, cols, vipStartRow, vipEndRow);
    }
    virtual ~CRoom() = default;

    CMyString GetRoomId() const;
    CMyString GetRoomName() const;
    int GetRows() const;
    int GetCols() const;
    int GetVipStartRow() const;
    int GetVipEndRow() const;
    int GetTotalSeats() const;
    int GetBookedSeatCount() const;
    int GetAvailableSeatCount() const;
    int GetAvailableVIPSeatCount() const;

    const CMyMatrix<CSeat>& GetSeatGrid() const;
    const CSeat& GetSeatAt(int r, int c) const;
    CMyString GetSeatCode(int r, int c) const;
    bool IsSeatBooked(int r, int c) const;
    bool IsSeatVIP(int r, int c) const;
    CMyArray<CMyString> GetBookedSeatCodes() const;

    void SetRoomId(const CMyString& roomId);
    void SetRoomName(const CMyString& roomName);
    void SetVIPRowRange(int vipStartRow, int vipEndRow);
    void SetSeatVIP(int r, int c, bool isVIP);
    void ResizeRoom(int newRows, int newCols);

    bool ParseSeatCode(const CMyString& seatCode, int& outRow, int& outCol) const;
    void BookSeat(int r, int c);
    void CancelSeat(int r, int c);
    void BookSeatByCode(const CMyString& seatCode);
    void CancelSeatByCode(const CMyString& seatCode);
    void ResetAllBookings();

    void DisplaySeatMap() const;

    virtual void PrintInfo() const override;
    virtual CMyString ToFileString() const override;
    virtual void FromFileString(const CMyString& line) override;
}; 

#endif