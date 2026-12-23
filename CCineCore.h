#ifndef C_CINE_CORE_H
#define C_CINE_CORE_H

#include "Interfaces.h"
#include "CMyString.h"
#include "CMyArray.h"
#include "CMyMatrix.h"
#include "CCustomer.h"
#include "CStaff.h"
#include "CMovie.h"
#include "C2DMovie.h"
#include "C3DMovie.h"
#include "CTicket.h"
#include "CStandardTicket.h"
#include "CVipTicket.h"
#include "CStudentTicket.h"
#include "CSeat.h"
#include "CRoom.h"
#include "CShowTime.h"
#include<fstream>
#include<iomanip>

class CCineCore{
private:
   CMyArray<CMovie*> m_Movies;
   CMyArray<CRoom> m_Rooms;
   CMyArray<CShowTime> m_ShowTimes;
   CMyArray<CCustomer> m_Customers;
   CMyArray<CStaff> m_Staffs;
   CMyArray<CTicket*> m_Tickets;
   int m_NextTicketSeq;

   static void DeleteMovieArray(CMyArray<CMovie*>& arr);
   static void DeleteTicketArray(CMyArray<CTicket*>& arr);
   void ClearAll();
   void CopyFrom(const CCineCore& other);

   static CMyString FormatTicketId(int seq);
   static int ExtractNumericSuffix(const CMyString& id, const CMyString prefix);
   static int DataToSortableKey(const CMyString& date);
   void SyncNextTicketSeq();
   CMyString GenerateNextTicketId() const;

   void SaveMovies(const char* filePath) const;
   void SaveRooms(const char* filePath) const;
   void SaveShowTimes(const char* filePath) const;
   void SaveCustomers(const char* filePath) const;
   void SaveStaffs(const char* filePath) const;
   void SaveTickets(const char* filePath) const;

   bool LoadMovies(const char* filePath);
   bool LoadRooms(const char* filePath);
   bool LoadShowTimes(const char* filePath);
   bool LoadCustomers(const char* filePath);
   bool LoadStaffs(const char* filePath);
   bool LoadTickets(const char* filePath);
public:
   static bool ReadLine(istream& is, CMyString& outLine);
   static int ParseInt(const CMyString& str);
   static double ParseDouble(const CMyString& str);
   static void PrintMoney(double amount);

   CCineCore() : m_NextTicketSeq(1) {}
   CCineCore(const CCineCore& other) : m_NextTicketSeq(1) {
      CopyFrom(other);
   }
   CCineCore operator=(const CCineCore& other){
      if(this == &other) return *this;
      ClearAll();
      CopyFrom(other);
      return* this;
   }
   ~CCineCore(){
      ClearAll();
   }

   int FindMovieIndexById(const CMyString& movieId) const;
   int FindRoomIndexById(const CMyString& roomId) const;
   int FindShowTimeIndexById(const CMyString& showTimeId) const;
   int FindCustomerIndexById(const CMyString& customerId) const;
   int FindStaffIndexById(const CMyString& staffId) const;
   int FindTicketIndexById(const CMyString& ticketId) const;

   void AddRoom(const CRoom& room);
   void ResizeRoomTemplate(const CMyString& roomId, int newRows, int newCols);
   void DisplayAllRooms() const;
   void DisplayRoomSeatMap(const CMyString& roomId) const;

   void AddMovie(const CMovie& movie);
   void UpdateMovie(const CMyString& movieId, const CMyString& newTitle, const CMyString& newGenre, int newDuration,
                   double newBasePrice, const CMyString& newAgeRating, const CMyString& extraText,
                  double newGlassesFee = 0.0);
    void RemoveMovie(const CMyString& movieId);
    void DisplayAllMovies() const;
    void SearchMoviesByTitle(const CMyString& keyword) const;
    const CMovie* GetMovieById(const CMyString& movieId) const;

    void AddShowTime(const CMyString& showtimeId, const CMyString& movieId,
                     const CMyString& roomId, const CMyString& showDate,
                     const CMyString& startTime);
    void RemoveShowTime(const CMyString& showTimeId);
    void DisplayAllShowTimes() const;
    void DisplayShowTimeSeatMap(const CMyString& showTimeId) const;

    void AddCustomer(const CCustomer& customer);
    void AddStaff(const CStaff& staff);
    void DisplayAllCustomers() const;
    void DisplayAllStaffs() const;
    void SearchCustomerByKeyWord(const CMyString& keyword) const;
    
    CMyString BookTicketBySeatCode(const CMyString& showtimeId, const CMyString& seatCode,
                                   const CMyString& customerId, const CMyString& ticketType,
                                   const CMyString& bookingDate,
                                   const CMyString& studentId = CMyString(""),
                                   double vipSurcharge = 25000.0);
    CMyString BookTicketsByCoord(const CMyString& showtimeId, int row, int col,
                                const CMyString& customerId, const CMyString& ticketType,
                                const CMyString& bookingDate,
                                const CMyString& studentId = CMyString(""),
                                double vipSurcharge = 25000.0);
    void CancelTicket(const CMyString& ticketId);
    void DisplayAllTickets() const;
    void PrintReceipt(const CMyString& ticketId) const;

    double CalculateTotalRevenue() const;
    void ReportTotalRevenue() const;
    void ReportRevenueByMovie() const;
    void ReportRevenueByTicketType() const;
    void ReportRevenueByDateRange(const CMyString& fromDate, const CMyString& toDate) const;

   void SaveAllToFiles(const char* moviesFile = "movies.csv", const char* roomsFile = "rooms.csv", const char* showtimesFile = "showtimes.csv", const char* customersFile = "customers.csv", const char* staffsFile = "staffs.csv", const char* ticketsFile = "tickets.csv") const;
   bool LoadAllFromFiles(const char* moviesFile = "movies.csv", const char* roomsFile = "rooms.csv", const char* showtimesFile = "showtimes.csv",  const char* customersFile = "customers.csv", const char* staffsFile = "staffs.csv", const char* ticketsFile = "tickets.csv");

   void SeedSampleDate();
};

#endif