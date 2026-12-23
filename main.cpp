#include "CCineCore.h"

CMyString PromptText(const char* label){
    cout << label;
    CMyString line;
    if(!CCineCore::ReadLine(cin, line)){
        throw runtime_error("The Input Line is Closed (EOF)");
    }
    return line.Trim();
}

int PromptInt(const char* label){
    CMyString line = PromptText(label);
    return CCineCore::ParseInt(line);
}

double PromptDouble(const char* label){
    CMyString line = PromptText(label);
    return CCineCore::ParseDouble(line);
}

void Pause(){
    cout << "Press Enter to continue...";
    CMyString dummy;
    CCineCore::ReadLine(cin, dummy);
}

void MenuMovies(CCineCore& core){
    while(true){
        cout << "\n=== MOVIE MANAGER ---" << endl;
        cout << "1.LIST MOVIE" << endl;
        cout << "2. ADD 2D MOVIE" << endl;
        cout << "3. ADD 3D MOVIE" << endl;
        cout << "4. CHANGE INFORMATION'S MOVIES" << endl;
        cout << "5. DELETE MOVIES" << endl;
        cout << "6. FIND MOVIE BY NAME" << endl;
        cout << "0. BACK" << endl;

        try{
            int choice = PromptInt("Choose feature: ");
            if(choice == 0) return;

            switch(choice){
                case 1:
                    core.DisplayAllMovies();
                    break;
                case 2: {
                    CMyString id = PromptText("MOVIE ID (EX: MV005): ");
                    CMyString title = PromptText("Title: ");
                    CMyString genre = PromptText("Genre: ");
                    int duration = PromptInt("Duration (minutes): ");
                    double basePrice = PromptDouble("Base Price (VND): ");
                    CMyString rating = PromptText("(P/T13/T16/T18): ");
                    CMyString subTitle = PromptText("Sub Title: ");
                    core.AddMovie(C2DMovie(id, title, genre, duration, basePrice, rating, subTitle));
                    cout << "ADD 2D MOVIE SUCCESSFUL!";
                    break;
                }
                case 3: {
                    CMyString id = PromptText("MOVIE ID (EX: MV005): ");
                    CMyString title = PromptText("Title: ");
                    CMyString genre = PromptText("Genre: ");
                    int duration = PromptInt("Duration (minutes): ");
                    double basePrice = PromptDouble("Base Price (VND): ");
                    CMyString rating = PromptText("(P/T13/T16/T18): ");
                    double glassFee = PromptDouble("Sub Fee For 3D Glasses (VND): ");
                    CMyString audio = PromptText("Format audio: ");
                    CMyString subTitle = PromptText("Sub Title: ");
                    core.AddMovie(C3DMovie(id, title, genre, duration, basePrice, rating, subTitle, glassFee, audio));
                    cout << "ADD 3D MOVIE SUCCESSFUL!";
                    break;
                }
                case 4: {
                    core.DisplayAllMovies();
                    CMyString id = PromptText("Enter movie ID that need be changed: ");
                    const CMovie* existing = core.GetMovieById(id);
                    if(existing == nullptr){
                        throw invalid_argument("Cannot find movie ID");
                    }
                    CMyString title = PromptText("New Movie Title: ");
                    CMyString genre = PromptText("New Movie Genre: ");
                    int duration = PromptInt("Duration (minutes): ");
                    double basePrice = PromptDouble("Base Price (VND): ");
                    CMyString age_rating = PromptText("(P/T13/T16/T18): ");
                    
                    if(existing->GetFormatType() == CMyString("2D")){
                        CMyString sub = PromptText("Sub Title: ");
                        core.UpdateMovie(id, title, genre, duration, basePrice, age_rating, sub, 0.0);
                    }
                    else{
                        double glassFee = PromptDouble("Sub Fee for 3D Glasses: ");
                        CMyString audio = PromptText("Audio Format: ");
                        core.UpdateMovie(id, title, genre, duration, basePrice, age_rating, audio, glassFee);
                    }
                    cout << "Successful Update" << endl;
                    break;
                }
                case 5:{
                    core.DisplayAllMovies();
                    CMyString id = PromptText("Enter movie ID that need be deleted");
                    core.RemoveMovie(id);
                    cout << "Successful Delete" << endl;
                    break;
                }
                case 6:{
                    CMyString kw = PromptText("Enter Movie Title: ");
                    core.SearchMoviesByTitle(kw);
                    break;
                }
                default:
                    cout << "Invalid choice" << endl;
            }
        }
        catch(const exception& ex){
            cout << "ERROR: " << ex.what() << endl;
        }
    }
}

void MenuRoomsAndShowTimes(CCineCore& core){
    while(true){
        cout << "\n=== ROOMS & SHOWTIMES MANAGER ===" << endl;
        cout << "1. LIST ROOMS" << endl;
        cout << "2. ADD NEW ROOMS" << endl;
        cout << "3. RESIZE ROOMS" << endl;
        cout << "4. WATCH A ROOM MAP" << endl;
        cout << "5. LIST SHOWTIMES" << endl;
        cout << "6. ADD NEW SHOWTIMES" << endl;
        cout << "7. DELETE SHOWTIMES" << endl;
        cout << "8. WATCH SHOWTIMES MAP" << endl;
        cout << "0. BACK" << endl;

        try{
            int choice = PromptInt("Choice feature: ");
            if(choice == 0) return;

            switch (choice) {
                case 1:{
                    core.DisplayAllRooms();
                    break;
                }
                case 2:{
                    CMyString id = PromptText("Room ID (EX: RM003): ");
                    CMyString name = PromptText("Room's Name: ");
                    int rows = PromptInt("Number of Row (1-26): ");
                    int cols = PromptInt("Number of Col (1-99): ");
                    int vipStart = PromptInt("VIP starting row (0 units, -1 unallocated/available unit): ");
                    int vipEnd = PromptInt("VIP ending rơ (0 units, -1 unallocated/available unit): ");
                    core.AddRoom(CRoom(id, name, rows, cols, vipStart, vipEnd));
                    cout << "Adding Room Is Success!";
                    break;
                }
                case 3:{
                    core.DisplayAllRooms();
                    CMyString id = PromptText("Room code requiring resize: ");
                    int newRows = PromptInt("New Rows: ");
                    int newCols = PromptInt("New Cols: ");
                    core.ResizeRoomTemplate(id, newRows, newCols);
                    cout << "Successful Resize!" << endl;
                    break;
                }
                case 4: {
                    core.DisplayAllRooms();
                    CMyString id = PromptText("Room ID: ");
                    core.DisplayRoomSeatMap(id);
                    break;
                }
                case 5:{
                    core.DisplayAllShowTimes();
                    break;
                }
                case 6:{
                    core.DisplayAllMovies();
                    core.DisplayAllRooms();
                    CMyString stId = PromptText("ShowTimes ID (EX: ST004): ");
                    CMyString mvId = PromptText("Movie ID: ");
                    CMyString rmId = PromptText("Room ID: ");
                    CMyString showDate = PromptText("Date (dd/mm/yyyy): ");
                    CMyString startTime = PromptText("Time (ss:mm:hh): ");
                    core.AddShowTime(stId, mvId, rmId, showDate, startTime);
                    cout << "Adding ShowTimes is Success!";
                    break;
                }
                case 7:{
                    core.DisplayAllShowTimes();
                    CMyString id = PromptText("The ShowTimes ID must be removed");
                    core.RemoveShowTime(id);
                    cout << "Successful Delete" << endl;
                    break;
                }
                case 8:{
                    core.DisplayAllShowTimes();
                    CMyString id = PromptText("ShowTimes ID: ");
                    core.DisplayShowTimeSeatMap(id);
                    break;
                }
                default:
                    cout << "Invalid choice" << endl;
            }
        }
        catch(const exception& ex){
            cout << "ERROR: " << ex.what() << endl;
        }
    }
}

void MenuPeople(CCineCore& core){
    while(true){
        cout << "\n=== CUSTOMER & STAFF MANAGER ===" << endl;
        cout << "1. LIST CUSTOMERS" << endl;
        cout << "2. ADD CUSTOMER" << endl;
        cout << "3. SEARCH CUSTOMER (ID / NAME / PHONE)" << endl;
        cout << "4. LIST STAFFS" << endl;
        cout << "5. ADD STAFF" << endl;
        cout << "0.BACK" << endl;
    }

    try{
        int choice = PromptInt("Choose feature: ");
        if(choice == 0) return;

        switch(choice){
            case 1:{
                core.DisplayAllCustomers();
                break;
            }
            case 2:{
                CMyString id = PromptText("Customer ID (VD: CS003): ");
                CMyString name = PromptText("Name: ");
                CMyString phone = PromptText("Phone (9-11 digits): ");
                core.AddCustomer(CCustomer(id, name, phone, 0));
                cout << "Adding Customer is Success!" << endl;
                break;
            }
            case 3:{
                CMyString kw = PromptText("Search Keyword: ");
                core.SearchCustomerByKeyWord(kw);
                break;
            }
            case 4:{
                core.DisplayAllStaffs();
                break;
            }
            case 5:{
                CMyString id = PromptText("Staff ID (VD: ST003): ");
                CMyString name = PromptText("Name: ");
                CMyString phone = PromptText("Phone (9-11 digits): ");
                CMyString shift = PromptText("Shift (Morning / Afternoon / Night) ");
                CMyString role  = PromptText("Role: ");
                core.AddStaff(CStaff(id, name, phone, shift, role));
                cout << "Adding Staff is Success!";
                break;
            }
            default:
                cout << "Invalid choice" << endl;
        }

    }
    catch(const exception& ex){
        cout << "ERROR: " << ex.what() << endl;
    }
}

void HandleBookTicket(CCineCore& core){
    core.DisplayAllShowTimes();
    CMyString stId = PromptText("Enter ShowTime ID what you want book: ");
    core.DisplayShowTimeSeatMap(stId);

    int mode = PromptInt("Choose (1. Seat ID (EX: E07) | 2. Position 0-based): ");
    CMyString seatCode;
    int row = -1, col = -1;
    if(mode == 1){
        seatCode = PromptText("Seat Code: ");

    }
    else if(mode == 2){
        row = PromptInt("Row index (0 = A): ");
        col = PromptInt("Col index (0 = 01): ");
    }
    else{
        throw invalid_argument("Invalid Choice");
    }

    core.DisplayAllCustomers();
    CMyString custId = PromptText("Custoemr ID (ENTER=GUEST): ");
    cout << "Choose type ticket: 1. STANDARD | 2.VIP | 3.STUDENT" << endl;
    int typeChoice = PromptInt("Choose: ");
    CMyString ticketType;
    CMyString studentId("");
    double vipSurcharge = 25000.0;

    if(typeChoice == 1){
        ticketType = CMyString("STANDARD");
    }
    else if(typeChoice == 2){
        ticketType = CMyString("VIP");
        CMyString feeStr = PromptText("VIP Fee (ENTER = 25000 VND): ");
        if(feeStr.Length() > 0){
            vipSurcharge = CCineCore::ParseDouble(feeStr);
        }
    }
    else if (typeChoice == 3){
        ticketType =CMyString("STUDENT");
        studentId = PromptText("Enter Student ID: ");
    }
    else{
        throw invalid_argument("Invalid ticket");
    }

    CMyString bookingDate = PromptText("Date (dd/mm/yyyy), (Enter = Release Date): ");

    CMyString ticketId;
    if(mode == 1){
        ticketId = core.BookTicketBySeatCode(stId, seatCode, custId, ticketType, bookingDate, studentId, vipSurcharge);
    }
    else{
        ticketId = core.BookTicketsByCoord(stId, row, col, custId, ticketType, bookingDate, studentId, vipSurcharge);
    }

    cout << "Successful Book" << endl;
    core.PrintReceipt(ticketId);
}

void MenuTickets(CCineCore& core){
    while(true){
        cout << "\n=== BOOK TICKET & RECEIPT ===" << endl;
        cout << "1. BOOK TICKET & EXPORT RECEIPT" << endl;
        cout << "2. CANCLE TICKET" << endl;
        cout << "3. LIST SOLD TICKET" << endl;
        cout << "4. PRINT RECEIPT BY TICKET ID" << endl;
        cout << "0. BACK" << endl;
    }

    try{
        int choice = PromptInt("Choice feature: ");
        if(choice == 0) return;

        switch(choice){
            case 1:{
                HandleBookTicket(core);
                break;
            }
            case 2: {
                core.DisplayAllTickets();
                CMyString tkId = PromptText("Ticket id must be cancle: ");
                core.CancelTicket(tkId);
                cout << "Success Cancle" << endl;
                break;
            }
            case 3:{
                core.DisplayAllTickets();
                break;
            }
            case 4:{
                CMyString tkId = PromptText("Enter Ticket ID: ");
                core.PrintReceipt(tkId);
                break;
            }
            default:
                cout << "Invalid choice" << endl;
        }
    }
    catch(const exception& ex){
            cout << "ERROR: " << ex.what() << endl;
    }
}

void MenuReport(CCineCore& core){
    while(true){
        cout << "\n=== REPORT & REVENUE STATISTICS ===" << endl;
        cout << "1. TOTAL REVENUE WHOLE SYSTEMS" << endl;
        cout << "2. REVENUE BY MOVIES" << endl;
        cout << "3. REVENUE BY TYPE TICKETS" << endl;
        cout << "4. REVUNUE BY PERIOD TIME" << endl;
        cout << "0.BACK" << endl;

        try{
            int choice = PromptInt("Choose feature: ");
            if(choice == 0) return;

            switch (choice){
                case 1:{
                    core.ReportTotalRevenue(); break;
                }
                case 2:{
                    core.ReportRevenueByMovie(); break;
                }
                case 3:{
                    core.ReportRevenueByTicketType(); break;
                }
                case 4:{
                    CMyString fromDate = PromptText("From Date (dd/mm/yyyy): ");
                    CMyString toDate = PromptText("To Date (dd/mm/yyyy): ");
                    core.ReportRevenueByDateRange(fromDate, toDate); break;
                }
                default:
                    cout << "Invalid choice" << endl;
            }
        }
        catch(const exception& ex){
            cout << "ERROR: " << ex.what() << endl;
        }
    }
}

int main(){
    CCineCore core;
    cout << "============================================================" << endl;
    cout << "                 CINEMA MANAGER SYSTEM - CINECORE           " << endl;
    cout << "============================================================" << endl;

    if(core.LoadAllFromFiles()){
        cout << "[SYSTEM] Success load." << endl;
    }
    else{
        cout << "[SYSTEM] No exist file CSV. Create sample data." << endl;
        core.SeedSampleData();
        try{
            core.SaveAllToFiles();
            cout << "[SYSTEM] Created sample data and save to file CSV." << endl;
        } 
        catch(const exception& ex){
            cout << "[WARNING] Cannot save sample data: " << ex.what() << endl;
        }
    }

    while(true){
        cout << "\n================ MAIN MENU ================ " << endl;
        cout << "1. MOVIE MANAGER" << endl;
        cout << "2. ROOM & SHOWTIMES MANAGER" << endl;
        cout << "3. CUSTOMER & STAFF MANAGER" << endl;
        cout << "4. BOOK TICKET, PRINT RECEIPT AND CANCLE TICKET" << endl;
        cout << "5. REPORT AND REVENUE STATISTICS" << endl;
        cout << "6. SAVE TO FILE CSV" << endl;
        cout << "7. LOAD DATE FROM FILE CSV" << endl;
        cout << "8. SAVE AND EXIST" << endl;
        cout << "=================================================" << endl;
        
        try{
            int choice = PromptInt("Choose feature: ");
            if(choice == 0){
                try{
                    core.SaveAllToFiles();
                    cout << "[SYSTEM] SAVE WHOLE DATA TO FILE CSV.";
                }
                catch(const exception& ex){
                    cout << "[ERROR]" << ex.what() << endl;
                }
                break;
            }

            switch (choice){
                case 1:{
                    MenuMovies(core);
                    break;
                }
                case 2:{
                    MenuRoomsAndShowTimes(core);
                    break;
                }
                case 3:{
                    MenuPeople(core);
                    break;
                }
                case 4:{
                    MenuTickets(core);
                    break;
                }
                case 5:{
                    MenuReport(core);
                    break;
                }
                case 6:{
                    core.SaveAllToFiles();
                    cout << "Successful save file" << endl;
                    break;
                }
                case 7:{
                    if(core.LoadAllFromFiles()){
                        cout << "Successful, Load data from file CSV" << endl;
                    }
                    else{
                        cout << "Cannot find file CSV to load" << endl;
                    }
                    break;
                }
                default:
                    cout << "Invalid choice" << endl;
            }
        }
        catch(const exception& ex){
            cout << "ERROR: " << ex.what() << endl;
            if(cin.eof()) break;
        }
    }
    return 0;
}
