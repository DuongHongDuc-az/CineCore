#ifndef C_SHOW_TIME_H
#define C_SHOW_TIME_H
#include "CSeat.h"
#include "CRoom.h"

class CShowTime : public IPrintable, public ISerializable{
private:
    CMyString m_ShowTimeId;
    CMyString m_MovieId;
    CMyString m_RoomId;
    CMyString m_ShowDate;
    CMyString m_StartTime;
    CRoom m_Room;
    
    static bool IsValidDate(const CMyString& date);
    static bool IsValidTime(const CMyString& time);
public:
    CShowTime() : m_ShowTimeId(""), m_MovieId(""), m_RoomId(""), m_ShowDate("01/01/2026"), m_StartTime("00:00:00"), m_Room(){}
    CShowTime(const CMyString& showTimeId, const CMyString& movieId, const CMyString& roomId,
    const CMyString& showDate, const CMyString& startTime, const CRoom& roomTemplate):
    m_ShowTimeId(showTimeId), m_MovieId(movieId), m_RoomId(roomId), m_ShowDate(showDate), m_StartTime(startTime), m_Room(roomTemplate) {}
    virtual ~CShowTime() {}

    CMyString GetShowTimeId() const;
    CMyString GetMovieId() const;
    CMyString GetRoomId() const;
    CMyString GetRoomName() const;
    CMyString GetShowDate() const;
    CMyString GetStartTime() const;
    const CRoom& GetRoom() const;

    int GetRoomRows() const;
    int GetRoomCols() const;
    int GetTotalSeats() const;
    int GetBookedSeatCount() const;
    int GetAvailableSeatCount() const;

    void SetShowTimeId(const CMyString& showTimeId);
    void SetMovieId(const CMyString& movieId);
    void SetShowDate(const CMyString& showDate);
    void SetStartTime(const CMyString& startTime);

    bool ParseSeatCode(const CMyString& seatCode, int& outRow, int& outCol) const;
    CMyString GetSeatCode(int r, int c) const;
    bool IsSeatBooked(int r, int c) const;
    bool IsSeatVip(int r, int c) const;
    void BookSeat(int r, int c);
    void CancelSeat(int r, int c);
    void BookSeatByCode(const CMyString& seatCode);
    void CancelSeatByCode(const CMyString& seatCode);
    
    void DisplaySeatMap() const;

    virtual void PrintInfo() const override;
    virtual CMyString ToFileString() const override;
    virtual void FromFileString(const CMyString& line) override;
};

#endif