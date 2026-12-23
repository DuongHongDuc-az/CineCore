#include "CCineCore.h"

bool CCineCore ::  ReadLine(istream& is, CMyString& outLine){
    int cap = 64;
    int len = 0;
    char* buf = new char[cap];
    bool readAny = false;
    char ch = '\0';

    while(is.get(ch)){
        readAny = true;
        if(ch == '\n') break;
        if(ch == '\r') continue;

        if(len + 1 >= cap){
            cap *= 2;
            char* newBuf = new char[cap];
            for(int i = 0; i < len; i++){
                newBuf[i] = buf[i];
            }
            delete[] buf;
            buf = newBuf;
        }
        buf[len++] = ch;
    }

    if(!readAny){
        delete[] buf;
        outLine = CMyString("");
        return false;
    }

    buf[len] = '\0';
    outLine = CMyString(buf);
    delete[] buf;
    return true;
}

int CCineCore :: ParseInt(const CMyString& str){
    CMyString trimmed = str.Trim();
    if(trimmed.Length() == 0){
        throw invalid_argument("Empty string");
    }

    int start = 0;
    bool isNegative = false;

    if(trimmed[0] == '-'){
        isNegative = true;
        start = 1;
    }
    else if(trimmed[0] == '+'){
        start = 1;
    }

    if(start >= trimmed.Length()){
        throw invalid_argument("Format is not valid");
    }

    int result = 0;
    for(int i = start; i < trimmed.Length(); i++){
        char ch = trimmed[i];
        if(ch < '0' || ch > '9'){
            throw invalid_argument("The string contains non-numeric characters");
        }
        int digit = ch - '0';
        result = result * 10 + digit;
    }

    return isNegative ? -result : result;
}

double CCineCore :: ParseDouble(const CMyString& str){
        CMyString trimmed = str.Trim();
    if(trimmed.Length() == 0){
        throw invalid_argument("Empty string");
    }

    int start = 0;
    bool isNegative = false;

    if(trimmed[0] == '-'){
        isNegative = true;
        start = 1;
    }
    else if(trimmed[0] == '+'){
        start = 1;
    }

    if(start >= trimmed.Length()){
        throw invalid_argument("Format is not valid");
    }

    double result = 0.0;
    double divisor = 1.0;
    bool hasDot = false;
    bool hasDigit = false;

    for(int i = start; i < trimmed.Length(); i++){
        char ch = trimmed[i];
        if(ch == '.'){
            if(hasDot){
                throw invalid_argument("Invalid Format");
            }
            hasDot = true;
        }
        else if(ch >= '0' && ch <= '9'){
            hasDigit = true;
            int digit = ch - '0';
            if(!hasDot){
                result = result * 10 + digit;
            }
            else{
                divisor *= 10;
                result += digit / divisor;
            }
        }
        else{
            throw invalid_argument("Real number sequence contains an invalid character");
        }
    }

    if(!hasDigit){
        throw invalid_argument("A sequence of real numbers has no owner");
    }

    return isNegative ? -result : result;
}

void CCineCore :: PrintMoney(double amount){
    cout << fixed  << setprecision(0) << amount << " VND";
}

CMyString CCineCore :: FormatTicketId(int seq){
    CMyString numStr = CMyString::IntToMyString(seq);
    while(numStr.Length() < 3){
        numStr = CMyString("0") + numStr;
    }
    return CMyString("TK") + numStr;
}

int CCineCore :: ExtractNumericSuffix(const CMyString& id, const CMyString prefix){
    CMyString trimmed = id.Trim().ToUpper();
    CMyString upPrefix = prefix.Trim().ToUpper();

    int num = 0;
    for(int i = upPrefix.Length(); i < trimmed.Length(); i++){
        char ch = trimmed[i];
        if(ch < '0' || ch > '9') return 0;
        num = num * 10 + (ch - '0');
    }
    return num;
}

int CCineCore :: DataToSortableKey(const CMyString& date){
    CMyString trimmed = date.Trim();
    if(trimmed.Length() != 10 || trimmed[2] != '/' || trimmed[5] != '/'){
        throw invalid_argument("The date must be in valid dd/mm/yy format.");
    }
    for(int i = 0; i < 8; i++){
        if(i == 2 || i == 5) continue;
        if(trimmed[i] < '0' || trimmed[i] > '9'){
            throw invalid_argument("Date contains invalid characters");
        }
    }

    int day   = (trimmed[0] - '0') * 10 + (trimmed[1] - '0');
    int month = (trimmed[3] - '0') * 10 + (trimmed[4] - '0');
    int year  = (trimmed[6] - '0') * 1000 + (trimmed[7] - '0') * 100
              + (trimmed[8] - '0') * 10 + (trimmed[9] - '0');

    if (year < 1900 || month < 1 || month > 12 || day < 1) {
        throw invalid_argument("The date (day/month/year) is outside the valid range.");
    }

    int maxDay = 31;
    if (month == 4 || month == 6 || month == 9 || month == 11) {
        maxDay = 30;
    } else if (month == 2) {
        bool isLeap = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
        maxDay = isLeap ? 29 : 28;
    }
    if (day > maxDay) {
        throw invalid_argument("Date exceeds the maximum number of days allowed by the scale");
    }

    return year * 10000 + month * 100 + day;

}

void CCineCore ::  SyncNextTicketSeq(){
    int maxSeq = 0;
    for(int i = 0; i < m_Tickets.GetSize(); i++){
        int val = ExtractNumericSuffix(m_Tickets[i]->GetTicketId(), CMyString("TK"));
        if(val > maxSeq) maxSeq = val;
    }
    m_NextTicketSeq = maxSeq + 1;
}

CMyString CCineCore :: GenerateNextTicketId() const{
    int seq = m_NextTicketSeq;
    CMyString candidate = FormatTicketId(seq);
    while(FindTicketIndexById(candidate) != -1){
        seq ++;
        candidate = FormatTicketId(seq);
    }
    return candidate;
}

void CCineCore :: DeleteMovieArray(CMyArray<CMovie*>& arr){
    for(int i = 0; i < arr.GetSize(); i++){
        delete arr[i];
        arr[i] = nullptr;
    }
    arr.Clear();
}

void CCineCore :: DeleteTicketArray(CMyArray<CTicket*>& arr){
    for(int i = 0; i < arr.GetSize(); i++){
        delete arr[i];
        arr[i] = nullptr;
    }
    arr.Clear();
}

void CCineCore :: ClearAll(){
    DeleteMovieArray(m_Movies);
    DeleteTicketArray(m_Tickets);
    m_Rooms.Clear();
    m_ShowTimes.Clear();
    m_Customers.Clear();
    m_Staffs.Clear();
    m_NextTicketSeq = 1;
}

void CCineCore :: CopyFrom(const CCineCore& other){
    try {
        for (int i = 0; i < other.m_Movies.GetSize(); i++) {
            m_Movies.PushBack(other.m_Movies[i]->Clone());
        }
        m_Rooms = other.m_Rooms;
        m_ShowTimes = other.m_ShowTimes;
        m_Customers = other.m_Customers;
        m_Staffs = other.m_Staffs;
        for (int i = 0; i < other.m_Tickets.GetSize(); i++) {
            m_Tickets.PushBack(other.m_Tickets[i]->Clone());
        }
        m_NextTicketSeq = other.m_NextTicketSeq;
    } catch (...) {
        ClearAll();
        throw;
    }
}

int CCineCore :: FindMovieIndexById(const CMyString& movieId) const{
    CMyString target = movieId.Trim().ToUpper();
    for(int i = 0; i < m_Movies.GetSize(); i++){
        if(m_Movies[i]->GetMovieId().ToUpper() == target) return i;
    }
    return -1;
}

int CCineCore :: FindRoomIndexById(const CMyString& roomId) const{
    CMyString target = roomId.Trim().ToUpper();
    for(int i = 0; i < m_Rooms.GetSize(); i++){
        if(m_Rooms[i].GetRoomId().ToUpper() == target) return i;
    }
    return -1;
}

int CCineCore :: FindShowTimeIndexById(const CMyString& showTimeId) const{
    CMyString target = showTimeId.Trim().ToUpper();
    for(int i = 0; i < m_ShowTimes.GetSize(); i++){
        if(m_ShowTimes[i].GetShowTimeId().ToUpper() == target) return i;
    }
    return -1;
}

int CCineCore :: FindCustomerIndexById(const CMyString& customerId) const{
    CMyString target = customerId.Trim().ToUpper();
    for(int i = 0; i < m_Customers.GetSize(); i++){
        if(m_Customers[i].GetId().ToUpper() == target) return i;
    }
    return -1;
}

int CCineCore :: FindStaffIndexById(const CMyString& staffId) const{
    CMyString target = staffId.Trim().ToUpper();
    for(int i = 0; i < m_Staffs.GetSize(); i++){
        if(m_Staffs[i].GetId().ToUpper() == target) return i;
    }
    return -1;
}

int CCineCore :: FindTicketIndexById(const CMyString& ticketId) const{
    CMyString target = ticketId.Trim().ToUpper();
    CMyArray<CTicket*>* tickets = const_cast<CMyArray<CTicket*>*>(&m_Tickets);
    for(int i = 0; i < tickets->GetSize(); i++){
        if((*tickets)[i]->GetTicketId().Trim().ToUpper() == target) return i;
    }
    return -1;
}

void CCineCore :: AddRoom(const CRoom& room){
    if(room.GetRows() <= 0 || room.GetCols() <= 0){
        throw invalid_argument("The room don't have suitainable size");
    }
    if(FindCustomerIndexById(room.GetRoomId()) != -1){
        throw invalid_argument("Room ID is exist in system");
    }
    m_Rooms.PushBack(room);
}

void CCineCore :: ResizeRoomTemplate(const CMyString& roomId, int newRows, int newCols){
    int idx = FindRoomIndexById(roomId);
    if(idx == -1){
        throw invalid_argument("Room ID is not exist");
    }
    m_Rooms[idx].ResizeRoom(newRows, newCols);
}

void CCineCore :: DisplayAllRooms() const{
    cout << "\n=== LIST ROOMS (" << m_Rooms.GetSize() << ") ===\n" << endl;
    if(m_Rooms.GetSize() == 0){
        cout << "Empty" << endl;
        return;
    }
    for(int i = 0; i < m_Rooms.GetSize(); i++){
        cout << i + 1 << ". ";
        m_Rooms[i].PrintInfo();
    }
}

void CCineCore :: DisplayRoomSeatMap(const CMyString& roomId) const{
    int idx = FindCustomerIndexById(roomId);
    if(idx == -1){
        throw invalid_argument("Cannot find the room");
    }
    m_Rooms[idx].DisplaySeatMap(); 
}

void CCineCore:: AddMovie(const CMovie& movie){
    if(FindMovieIndexById(movie.GetMovieId()) != -1){
        throw invalid_argument("Movie ID is exist in system");
    }

   CMovie* cloned = movie.Clone();
   try{
    m_Movies.PushBack(cloned);
   }
   catch(...){
    delete cloned;
    throw;
   }

} 

void CCineCore:: UpdateMovie(const CMyString& movieId, const CMyString& newTitle, const CMyString& newGenre, int newDuration,double newBasePrice, const CMyString& newAgeRating, const CMyString& extraText, double newGlassesFee = 0.0){
    int idx = FindMovieIndexById(movieId);
    if(idx == -1){
        throw invalid_argument("Cannot find Movie ID");
    }

    CMovie* temp = m_Movies[idx]->Clone();
    try{
        temp->SetTitle(newTitle);
        temp->SetGenre(newGenre);
        temp->SetDuration(newDuration);
        temp->SetBasePrice(newBasePrice);
        temp->SetAgeRating(newAgeRating);

        C2DMovie* p2D = dynamic_cast<C2DMovie*>(temp);
        if(p2D != nullptr){
            p2D->SetSubTitleType(extraText);
        }
        else{
            C3DMovie* p3D = dynamic_cast<C3DMovie*>(temp);
            if(p3D != nullptr){
                p3D->Set3DAudioFormat(extraText);
                p3D->Set3DGlassesFee(newGlassesFee);
            }
        }
    }
    catch(...){
        delete temp;
        throw;
    }

    delete m_Movies[idx];
    m_Movies[idx] = temp;
}

void CCineCore:: RemoveMovie(const CMyString& movieId){
    int idx = FindMovieIndexById(movieId);
    if(idx == -1){
        throw invalid_argument("Cannot find Movie ID");
    }
    CMyString targetId = m_Movies[idx]->GetMovieId().ToUpper();
    for(int i = 0; i < m_ShowTimes.GetSize(); i++){
        if(m_ShowTimes[i].GetMovieId().ToUpper() == targetId){
            throw runtime_error("Cannot delete movie which has show time");
        }
    }
    
    delete m_Movies[idx];
    m_Movies[idx] = nullptr;
    m_Movies.RemoveAt(idx);
}

void CCineCore:: DisplayAllMovies() const{
    cout << "\n=== LIST MOVIES (" << m_Movies.GetSize() << ") ===\n" << endl;
    if(m_Movies.GetSize() == 0){
        cout << "Empty" << endl;
        return;
    }
    for(int i = 0; i < m_Movies.GetSize(); i++){
        cout << i + 1 << " ";
        m_Movies[i]->PrintInfo();
    }
}

void CCineCore:: SearchMoviesByTitle(const CMyString& keyword) const{
    CMyString kw = keyword.Trim().ToLower();
    if(kw.Length() == 0){
        throw invalid_argument("Empty keyword");
    }

    cout << "\n=== RESULT ===\n" << endl;
    int found = 0;
    for(int i = 0; i < m_Movies.GetSize(); i++){
        if(m_Movies[i]->GetTitle().ToLower().Find(kw) != -1){
            found ++;
            cout << found << ". ";
            m_Movies[i]->PrintInfo();
        }
    }
    if(found==0){
        cout << "Empty" << endl;
    }
}

const CMovie* CCineCore:: GetMovieById(const CMyString& movieId) const{
    int idx = FindMovieIndexById(movieId);
    if(idx == -1) return nullptr;
    return m_Movies[idx];
}


void CCineCore :: AddShowTime(const CMyString& showtimeId, const CMyString& movieId, const CMyString& roomId, const CMyString& showDate, const CMyString& startTime){
    if(FindShowTimeIndexById(showtimeId) != -1){
        throw invalid_argument("Show Time is exist");
    }

    int mIdx = FindMovieIndexById(movieId);
    if(mIdx == -1){
        throw invalid_argument("Movie ID is not exist");
    }

    int rIdx = FindRoomIndexById(roomId);
    if(rIdx == -1){
        throw invalid_argument("Room ID is not exist");
    }

    CShowTime st(showtimeId.Trim(), m_Movies[mIdx]->GetMovieId(), m_Rooms[rIdx].GetRoomId(), showDate.Trim(), startTime.Trim(), m_Rooms[rIdx]);
    m_ShowTimes.PushBack(st);
}

void CCineCore :: RemoveShowTime(const CMyString& showTimeId){
    int idx = FindShowTimeIndexById(showTimeId);
    if(idx == -1){
        throw invalid_argument("Cannot find show time ID");
    }

    CMyString targetId = m_ShowTimes[idx].GetShowTimeId().ToUpper();
    for(int i = 0; i < m_Tickets.GetSize(); i++){
        if(m_Tickets[i]->GetShowTimeId().ToUpper() == targetId){
            throw runtime_error("It is not possible to cancel tickets that have already been issued.");
        }
    }
    m_ShowTimes.RemoveAt(idx);
}

void CCineCore :: DisplayAllShowTimes() const{
    cout << "\n=== LIST SHOW TIME (" << m_ShowTimes.GetSize() << ") ===" << endl;
    if(m_ShowTimes.GetSize() == 0){
        cout << "Empty" << endl;
        return;
    }

    for(int i = 0; i < m_ShowTimes.GetSize(); i++){
        cout << i + 1 << ". ";
        m_ShowTimes[i].PrintInfo();
        int mIdx = FindMovieIndexById(m_ShowTimes[i].GetMovieId());
        if(mIdx != -1){
            cout << "    -> Movie: " << m_Movies[mIdx]->GetTitle() << " [" << m_Movies[mIdx]->GetFormatType() << "] | Price: ";
            PrintMoney(m_Movies[mIdx]->GetEffectiveBasePrice());
            cout << endl;
        }
    }
}

void CCineCore :: DisplayShowTimeSeatMap(const CMyString& showTimeId) const{
    int idx = FindShowTimeIndexById(showTimeId);
    if(idx == -1){
        throw invalid_argument("Cannot find show time ID");
    }
    m_ShowTimes[idx].DisplaySeatMap();
}

void CCineCore :: AddCustomer(const CCustomer& customer){
    if(FindCustomerIndexById(customer.GetId()) != -1){
        throw invalid_argument("Customer ID is exist");
    }
    m_Customers.PushBack(customer);
}

void CCineCore :: AddStaff(const CStaff& staff){
    if(FindStaffIndexById(staff.GetStaffId()) != -1){
        throw invalid_argument("Staff ID is exist");
    }
    m_Staffs.PushBack(staff);
}

void CCineCore :: DisplayAllCustomers() const{
    cout << "\n=== LIST CUSTOMERS (" << m_Customers.GetSize() << ") ===" << endl;
    if(m_Customers.GetSize() == 0){
        cout <<  "Empty" << endl;
        return;
    }

    for(int i = 0; i < m_Customers.GetSize(); i++){
        cout << i + 1 << ". ";
        m_Customers[i].PrintInfo();
    }
}

void CCineCore :: DisplayAllStaffs() const{
    cout << "\n=== LIST STAFFS (" << m_Staffs.GetSize() << ") ===" << endl;
    if(m_Staffs.GetSize() == 0){
        cout <<  "Empty" << endl;
        return;
    }

    for(int i = 0; i < m_Staffs.GetSize(); i++){
        cout << i + 1 << ". ";
        m_Staffs[i].PrintInfo();
    }
}

void CCineCore :: SearchCustomerByKeyWord(const CMyString& keyword) const{
    CMyString kw = keyword.Trim().ToLower();
    if(kw.Length() == 0){
        throw invalid_argument("Empty keyword");
    }
    cout << "\n=== RESULT ===" << endl;
    int found = 0;
    for(int i = 0; i < m_Customers.GetSize(); i++){
        if(m_Customers[i].GetId().ToLower().Find(kw) != -1 || 
            m_Customers[i].GetFullName().ToLower().Find(kw) != -1 || 
            m_Customers[i].GetPhone().Find(kw) != -1){
                found ++;
                cout << found << ". ";
                m_Customers[i].PrintInfo();
            }
    }

    if(found == 0){
        cout << "Cannot find suitainable customer" << endl;
    }
}

CMyString CCineCore :: BookTicketBySeatCode(const CMyString& showtimeId, const CMyString& seatCode,const CMyString& customerId, const CMyString& ticketType, const CMyString& bookingDate, const CMyString& studentId = CMyString(""), double vipSurcharge = 25000.0){
    int sIdx = FindShowTimeIndexById(showtimeId);
    if(sIdx == -1){
        throw invalid_argument("Cannot find show time");
    }
    int r = -1, c = -1;
    if(!m_ShowTimes[sIdx].ParseSeatCode(seatCode, r, c)){
        throw out_of_range("Seat Code is invalid");
    }
    return BookTicketsByCoord(showtimeId, r, c, customerId, ticketType, bookingDate, studentId, vipSurcharge);
}

CMyString CCineCore :: BookTicketsByCoord(const CMyString& showtimeId, int row, int col, const CMyString& customerId, const CMyString& ticketType, const CMyString& bookingDate, const CMyString& studentId = CMyString(""), double vipSurcharge = 25000.0){
    int sIdx = FindShowTimeIndexById(showtimeId);
    if(sIdx == -1){
        throw invalid_argument("Cannot find show time ID");
    }

    CShowTime& st = m_ShowTimes[sIdx];
    int mIdx = FindMovieIndexById(st.GetMovieId());
    if(mIdx == -1){
        throw runtime_error("Movie of The Show Time is not exist");
    }

    CMyString seatCode = st.GetSeatCode(row, col);
    if(st.IsSeatBooked(row, col)){
        throw runtime_error("This seat has already been reserved; please choose another one.");
    }

    CMyString finalCustomerId("GUEST");
    int cIdx = -1;
    CMyString trimmedCustomer = customerId.Trim();
    if(trimmedCustomer.Length() > 0 && trimmedCustomer.ToUpper() != CMyString("GUEST")){
        cIdx = FindCustomerIndexById(trimmedCustomer);
        if(cIdx == -1){
            throw invalid_argument("Cannot find Customer ID");
        }
        finalCustomerId = m_Customers[cIdx].GetId();
    }

    CMyString type = ticketType.Trim().ToUpper();
    bool isVipSeat = st.IsSeatVip(row, col);
    if(isVipSeat && type != CMyString("VIP")){
        throw invalid_argument("This seat is in the VIP section [V]; please select a VIP ticket type.");
    }

    double effectiveBasePrice = m_Movies[mIdx]->GetEffectiveBasePrice();
    CMyString ticketId = GenerateNextTicketId();
    CMyString finalDate =(bookingDate.Trim().Length() == 0) ? st.GetShowDate() : bookingDate.Trim();

    CTicket* pTicket = nullptr;
    if(type == CMyString("STANDARD")){
        pTicket = new CStandardTicket(ticketId, st.GetShowTimeId(), m_Movies[mIdx]->GetMovieId(), m_Movies[mIdx]->GetTitle(), finalCustomerId, seatCode, finalDate, effectiveBasePrice);
    }
    else if(type == CMyString("VIP")){
        pTicket = new CVipTicket(ticketId, st.GetShowTimeId(), m_Movies[mIdx]->GetMovieId(), m_Movies[mIdx]->GetTitle(), finalCustomerId, seatCode, finalDate, effectiveBasePrice, vipSurcharge);
    }
    else if(type == CMyString("STUDENT")){
        pTicket = new CStudentTicket(ticketId, st.GetShowTimeId(), m_Movies[mIdx]->GetMovieId(), m_Movies[mIdx]->GetTitle(), finalCustomerId, seatCode, finalDate, effectiveBasePrice, studentId);
    }
    else{
        throw invalid_argument("Invalid ticket type (only STANDARD, VIP, and STUDENT are accepted)");
    }
    
    bool seatBooked = false;
    try{
        st.BookSeat(row, col);
        seatBooked = true;
        m_Tickets.PushBack(pTicket);
    }
    catch(...){
        if(seatBooked){
            st.CancelSeat(row, col);
        }
        delete pTicket;
        throw;
    }

    m_NextTicketSeq++;

    if(cIdx != -1){
        int earnedPoints = (pTicket->CalculatePrice() / 10000.0) * 5; 
        if(earnedPoints > 0){
            m_Customers[cIdx].AddRoyalPoints(earnedPoints);
        }
    }
    return ticketId;
}
void CCineCore :: CancelTicket(const CMyString& ticketId){
    int tIdx = FindTicketIndexById(ticketId);
    if(tIdx == -1){
        throw invalid_argument("Cannot find ticket ID");
    }

    CMyString showTimeId = m_Tickets[tIdx]->GetShowTimeId();
    CMyString seatCode = m_Tickets[tIdx]->GetSeatCode();

    int sIdx = FindShowTimeIndexById(showTimeId);
    if(sIdx != -1){
        int r = -1,  c = -1;
        if(m_ShowTimes[sIdx].ParseSeatCode(seatCode, r, c) && m_ShowTimes[sIdx].IsSeatBooked(r, c)){
            m_ShowTimes[sIdx].CancelSeat(r, c);
        }
    }
    delete m_Tickets[tIdx];
    m_Tickets[tIdx] = nullptr;
    m_Tickets.RemoveAt(tIdx);
}

void CCineCore :: DisplayAllTickets() const{
    cout << "\n=== LIST TICKETS HAVE BEEN SOLD (" << m_Tickets.GetSize() << ") ===" << endl;
    if(m_Tickets.GetSize() == 0){
        cout << "Empty" << endl;
        return;
    }

    for(int i = 0; i < m_Tickets.GetSize(); i++){
        cout << i + 1 << ". ";
        m_Tickets[i]->PrintInfo();
    }
}

void CCineCore :: PrintReceipt(const CMyString& ticketId) const{
    int tIdx = FindTicketIndexById(ticketId);
    if(tIdx == -1){
        throw invalid_argument("Cannot find ticket ID");
    }

    const CTicket* pTicket = m_Tickets[tIdx];
    int sIdx = FindShowTimeIndexById(pTicket->GetShowTimeId());
    int cIdx = FindCustomerIndexById(pTicket->GetShowTimeId()); 

    cout << "\n============== CINEMA RECEIPT =============" << endl;
    pTicket->PrintInfo();
    if(sIdx != -1){
        cout << "Room: " << m_ShowTimes[sIdx].GetRoomName()
             << " (" << m_ShowTimes[sIdx].GetRoomId() << ")"
             << " | Date: " << m_ShowTimes[sIdx].GetShowDate()
             << " | Time: " << m_ShowTimes[sIdx].GetStartTime() << endl;
    }
    if(cIdx != -1){
        cout << "Customer: " << m_Customers[cIdx].GetFullName()
             << " | Seat Class: " << m_Customers[cIdx].GetMembershipTier()
             << "| Loyal Points: " << m_Customers[cIdx].GetPoint() << endl;
    }
    cout << "Total Payment: ";
    PrintMoney(pTicket->CalculatePrice());
    cout << "\n===============================";
}

double CCineCore :: CalculateTotalRevenue() const{
    double total = 0.0;
    for(int i = 0; i < m_Tickets.GetSize(); i++){
        total += m_Tickets[i]->CalculatePrice();
    }
    return total;
}

void CCineCore :: ReportTotalRevenue() const{
    cout << "\n=== REPORT REVENUE OF SYSTEM ===" << endl;
    cout << "Total of ticket: " << m_Tickets.GetSize() << endl;
    cout << "Total revenue: ";
    PrintMoney(CalculateTotalRevenue());
    cout << endl;
}

void CCineCore :: ReportRevenueByMovie() const{
    CMyArray<CMyString> movieIds;
    CMyArray<CMyString> movieTitles;
    CMyArray<int> ticketCounts;
    CMyArray<double> revenues;

    for(int i = 0; i < m_Movies.GetSize(); i++){
        movieIds.PushBack(m_Movies[i]->GetMovieId());
        movieTitles.PushBack(m_Movies[i]->GetTitle());
        ticketCounts.PushBack(0);
        revenues.PushBack(0.0);
    }

    for(int i = 0; i < m_Tickets.GetSize(); i++){
        CMyString mid = m_Tickets[i]->GetMovieId();
        double price = m_Tickets[i]->GetBasePrice();

        int pos = -1;
        for(int  j = 0; j < movieIds.GetSize(); j++){
            if(movieIds[j].ToUpper() == mid.ToUpper()){
                pos = j;
                break;
            }
        }

        if(pos == -1){
            movieIds.PushBack(mid);
            movieTitles.PushBack(m_Tickets[i]->GetMovieTitle());
            ticketCounts.PushBack(1);
            revenues.PushBack(price);
        }
        else{
            ticketCounts[pos]++;
            revenues[pos] += price;
        }
    }

    cout << "\n=== REVENUE STATISTICS BY MOVIE ===" << endl;
    if(movieIds.GetSize() == 0){
        cout << "Empty" << endl;
        return;
    }

    for(int i = 0; i < movieIds.GetSize(); i++){
        cout << "- [" << movieIds[i] << "] " << movieTitles[i]
              << " | Ticket Number: " << ticketCounts[i]
               << " | Revenue: ";
        PrintMoney(revenues[i]);
        cout << endl;
    }
    cout << "TOTAL: ";
    PrintMoney(CalculateTotalRevenue());
    cout << endl;
}

void CCineCore :: ReportRevenueByTicketType() const{
    int stdCount = 0, vipCount = 0, stuCount = 0;
    double stdRev = 0.0, vipRev = 0.0, stuRev = 0.0;

    for(int i = 0; i < m_Tickets.GetSize(); i++){
        CMyString type = m_Tickets[i]->GetTicketType().ToUpper();
        double price = m_Tickets[i]->CalculatePrice();

        if(type == CMyString("STANDARD")){
            stdCount++;
            stdRev += price;
        }
        else if(type == CMyString("VIP")){
            vipCount++;
            vipRev += price;
        }
        else if(type == CMyString("STUDENT")){
            stuCount++;
            stuRev += price;
        }
    }

    cout << "\n=== REVENUE STATISTICS BY TICKET TYPE ===" << endl;
    cout << "- STANDARD TICKET: " << stdCount << " | Revenue: "; PrintMoney(stdRev);
    cout << "- VIP TICKET: " << vipCount << " | Revenue: "; PrintMoney(vipRev);
    cout << "- STUDENT TICKET: " << stuCount << " | Revenue: "; PrintMoney(stuRev);
    cout << "- TOTAL: " << m_Tickets.GetSize() << " tickets | Revenue: "; PrintMoney(stdRev + vipRev + stuRev);
    cout << endl;    
}

void CCineCore :: ReportRevenueByDateRange(const CMyString& fromDate, const CMyString& toDate) const{
    int fromKey = DataToSortableKey(fromDate);
    int toKey = DataToSortableKey(toDate);
    if(fromKey > toKey){
        throw invalid_argument("Invalid Date");
    }

    cout << "REVENUE STATISTICS FROM " << fromDate.Trim() << " TO" << toDate.Trim() << " ===" << endl;
    int count = 0;
    double total = 0;
    for(int i = 0; i < m_Tickets.GetSize(); i++){
        int ticketKey = DataToSortableKey(m_Tickets[i]->GetBookingDate());
        if(ticketKey >= fromKey && ticketKey <= toKey){
            count++;
            total  += m_Tickets[i]->CalculatePrice();
            cout << count << ". ";
            m_Tickets[i]->PrintInfo();
        }
    }

    if(count == 0){
        cout << "Empty" << endl;
    }
    cout << "Total Tickets: " << count << "| Total Revenue: ";
    PrintMoney(total);
    cout << endl;
}

void CCineCore ::  SaveMovies(const char* filePath) const {
    ofstream os(filePath);
    if(!os.is_open()) throw runtime_error("Cannot Open File");
    for(int i = 0; i <m_Movies.GetSize(); i++){
        os << m_Movies[i]->ToFileString() << "\n";
    }
    if(os.fail()) throw runtime_error("Error save file");
    os.close();
}

void CCineCore :: SaveRooms(const char* filePath) const {
    CMyArray<CRoom>::WriteList(filePath, m_Rooms);
}

void CCineCore :: SaveShowTimes(const char* filePath)const {
    CMyArray<CShowTime>::WriteList(filePath, m_ShowTimes);
}

void CCineCore :: SaveCustomers(const char* filePath)const {
    CMyArray<CCustomer>::WriteList(filePath, m_Customers);
}

void CCineCore :: SaveStaffs(const char* filePath)const {
    CMyArray<CStaff>::WriteList(filePath, m_Staffs);
}

void CCineCore :: SaveTickets(const char* filePath)const {
    ofstream os(filePath);
    if(!os.is_open()) throw runtime_error("Cannot Open File");
    for(int i = 0; i <m_Tickets.GetSize(); i++){
        os << m_Tickets[i]->ToFileString() << "\n";
    }
    if(os.fail()) throw runtime_error("Error save file");
    os.close();
}

bool CCineCore :: LoadMovies(const char* filePath){
    ifstream is(filePath);
    if(!is.is_open()) return false;

    CMyArray<CMovie*> tempMovies;
    CMyString line;
    int lineNo = 0;

    while(ReadLine(is, line)){
        lineNo++;
        CMyString trimmed = line.Trim();
        if(trimmed.Length() == 0) continue;

        CMovie* pMovie = nullptr;
        try{
            CMyArray<CMyString> parts = line.Split(',');
            if(parts.GetSize() < 1) throw invalid_argument("Empty Line");
            CMyString tag = parts[0].Trim().ToUpper();
            if(tag == CMyString("2D")){
                pMovie = new C2DMovie();
            }
            else if (tag == CMyString("3D")){
                pMovie = new C3DMovie();
            }
            else{
                throw invalid_argument("Invalid Movie Type");
            }
            
            pMovie->FromFileString(trimmed);
            
            for(int i = 0;i < tempMovies.GetSize(); i++){
                if(tempMovies[i]->GetMovieId().ToUpper() == pMovie->GetMovieId().ToUpper()){
                    throw invalid_argument("Duplicate Movie Code");
                }
            }
            tempMovies.PushBack(pMovie);
        }
        catch(...){
            delete pMovie;
            cout << "[WARNING] Skip line: " << lineNo;
        }
        is.close();
        DeleteMovieArray(m_Movies);
        m_Movies = tempMovies;
        return true;
    }
}

bool CCineCore :: LoadRooms(const char* filePath){
    ifstream is(filePath);
    if(!is.is_open()) return false;

    CMyArray<CRoom> tempRooms;
    CMyString line;
    int lineNo = 0;

    while(ReadLine(is, line)){
        lineNo++;
        CMyString trimmed = line.Trim();
        if(trimmed.Length() == 0) continue;

        try{
            CRoom room;
            room.FromFileString(trimmed);     
            for(int i = 0;i < tempRooms.GetSize(); i++){
                if(tempRooms[i].GetRoomId().ToUpper() == room.GetRoomId().ToUpper()){
                    throw invalid_argument("Duplicate Room Code");
                }
            }
            tempRooms.PushBack(room);
        }
        catch(...){
            cout << "[WARNING] Skip line: " << lineNo;
        }
    }

    is.close();

    m_Rooms = tempRooms;
    return true;
}

bool CCineCore :: LoadShowTimes(const char* filePath){
    ifstream is(filePath);
    if(!is.is_open()) return false;

    CMyArray<CShowTime> tempShowTimes;
    CMyString line;
    int lineNo = 0;

    while(ReadLine(is, line)){
        lineNo++;
        CMyString trimmed = line.Trim();
        if(trimmed.Length() == 0) continue;

        try{
            CShowTime showtime;
            showtime.FromFileString(trimmed);     
            for(int i = 0;i < tempShowTimes.GetSize(); i++){
                if(tempShowTimes[i].GetShowTimeId().ToUpper() == showtime.GetShowTimeId().ToUpper()){
                    throw invalid_argument("Duplicate Show Time Code");
                }
            }
            tempShowTimes.PushBack(showtime);
        }
        catch(...){
            cout << "[WARNING] Skip line: " << lineNo;
        }
    }

    is.close();

    m_ShowTimes = tempShowTimes;
    return true;
}

bool CCineCore :: LoadCustomers(const char* filePath){
    ifstream is(filePath);
    if(!is.is_open()) return false;

    CMyArray<CCustomer> tempCustomers;
    CMyString line;
    int lineNo = 0;

    while(ReadLine(is, line)){
        lineNo++;
        CMyString trimmed = line.Trim();
        if(trimmed.Length() == 0) continue;

        try{
            CCustomer customer;
            customer.FromFileString(trimmed);     
            for(int i = 0;i < tempCustomers.GetSize(); i++){
                if(tempCustomers[i].GetId().ToUpper() == customer.GetId().ToUpper()){
                    throw invalid_argument("Duplicate Customer Code");
                }
            }
            tempCustomers.PushBack(customer);
        }
        catch(...){
            cout << "[WARNING] Skip line: " << lineNo;
        }
    }

    is.close();

    m_Customers = tempCustomers;
    return true;
}

bool CCineCore :: LoadStaffs(const char* filePath){
    ifstream is(filePath);
    if(!is.is_open()) return false;

    CMyArray<CStaff> tempStaffs;
    CMyString line;
    int lineNo = 0;

    while(ReadLine(is, line)){
        lineNo++;
        CMyString trimmed = line.Trim();
        if(trimmed.Length() == 0) continue;

        try{
            CStaff staff;
            staff.FromFileString(trimmed);     
            for(int i = 0;i < tempStaffs.GetSize(); i++){
                if(tempStaffs[i].GetStaffId().ToUpper() == staff.GetStaffId().ToUpper()){
                    throw invalid_argument("Duplicate Staff Code");
                }
            }
            tempStaffs.PushBack(staff);
        }
        catch(...){
            cout << "[WARNING] Skip line: " << lineNo;
        }
    }

    is.close();

    m_Staffs = tempStaffs;
    return true;
}

bool CCineCore :: LoadTickets(const char* filePath){
    ifstream is(filePath);
    if(!is.is_open()) return false;

    CMyArray<CTicket*> tempTickets;
    CMyString line;
    int lineNo = 0;

    while(ReadLine(is, line)){
        lineNo++;
        CMyString trimmed = line.Trim();
        if(trimmed.Length() == 0) continue;

        CTicket* pTicket = nullptr;
        try{
            CMyArray<CMyString> parts = line.Split(',');
            if(parts.GetSize() < 1) throw invalid_argument("Empty Line");
            CMyString tag = parts[0].Trim().ToUpper();
            if(tag == CMyString("STANDARD")){
                pTicket = new CStandardTicket();
            }
            else if (tag == CMyString("VIP")){
                pTicket = new CVipTicket();
            }
            else if (tag == CMyString("STUDENT")){
                pTicket = new CStudentTicket();
            }
            else{
                throw invalid_argument("Invalid Movie Type");
            }
            
            pTicket->FromFileString(trimmed);
            
            for(int i = 0;i < tempTickets.GetSize(); i++){
                if(tempTickets[i]->GetTicketId().ToUpper() == pTicket->GetTicketId().ToUpper()){
                    throw invalid_argument("Duplicate Ticket Code");
                }
            }
            tempTickets.PushBack(pTicket);
        }
        catch(...){
            delete pTicket;
            cout << "[WARNING] Skip line: " << lineNo;
        }
    }

    is.close();

    DeleteTicketArray(m_Tickets);
    m_Tickets = tempTickets;
    return true;
}

void CCineCore :: SaveAllToFiles(const char* moviesFile, const char* roomsFile, const char* showtimesFile, const char* customersFile, const char* staffsFile, const char* ticketsFile) const{
    SaveMovies(moviesFile);
    SaveRooms(roomsFile);
    SaveShowTimes(showtimesFile);
    SaveCustomers(customersFile);
    SaveStaffs(staffsFile);
    SaveTickets(ticketsFile);
}

bool CCineCore :: LoadAllFromFiles(const char* moviesFile = "movies.csv", const char* roomsFile = "rooms.csv", const char* showtimesFile = "showtimes.csv",  const char* customersFile = "customers.csv", const char* staffsFile = "staffs.csv", const char* ticketsFile = "tickets.csv"){
    bool anyLoaded = false;
    if (LoadMovies(moviesFile)) anyLoaded = true;
    if (LoadRooms(roomsFile)) anyLoaded = true;
    if (LoadShowTimes(showtimesFile)) anyLoaded = true;
    if (LoadCustomers(customersFile)) anyLoaded = true;
    if (LoadStaffs(staffsFile)) anyLoaded = true;
    if (LoadTickets(ticketsFile)) anyLoaded = true;
    return anyLoaded;
}

void CCineCore :: SeedSampleData(){
    ClearAll();
    
    AddMovie(C2DMovie("MV001", "Dune Part Two", "Khoa hoc vien tuong", 166, 85000.0, "T13", "Phu de Viet"));
    AddMovie(C3DMovie("MV002", "Avatar The Way of Water", "Hanh dong", 192, 95000.0, "P", "Phu de Viet", 30000.0, "Dolby Atmos"));
    AddMovie(C2DMovie("MV003", "Mai", "Tam ly tinh cam", 131, 80000.0, "T18", "Long tieng Viet"));

    AddRoom(CRoom("RM001", "Phong 1 - IMAX", 10, 12, 4, 7));    
    AddRoom(CRoom("RM002", "Phong 2 - Standard", 8, 10, 3, 5));  

    AddShowTime("ST001", "MV001", "RM001", "17/12/26", "19:30:00");
    AddShowTime("ST002", "MV002", "RM001", "18/12/26", "20:15:00");
    AddShowTime("ST003", "MV003", "RM002", "19/12/26", "14:00:00");

    AddCustomer(CCustomer("KH001", "Nguyen Van An", "0901234567", 120));
    AddCustomer(CCustomer("KH002", "Tran Thi Binh", "0912345678", 350));
    AddStaff(CStaff("NV001", "Le Minh Quan", "0987654321", "Sang", "Quan ly"));
    AddStaff(CStaff("NV002", "Pham Thu Ha", "0976543210", "Toi", "Ban ve"));

    BookTicketBySeatCode("ST001", "B04", "KH001", "STANDARD", "17/12/26");
    BookTicketBySeatCode("ST001", "E06", "KH002", "VIP", "17/12/26", CMyString(""), 25000.0);
    BookTicketBySeatCode("ST002", "A02", "GUEST", "STUDENT", "18/12/26", CMyString("SV001234"));
}
