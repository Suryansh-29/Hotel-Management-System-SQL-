#include <iostream>
#include <iomanip>
#include <string>
#include <sstream>
#include <limits>
#include <windows.h>
#include <mysql.h>
using namespace std;

// ---------- Database credentials ----------
const char* HOST = "localhost";
const char* USER = "root";
const char* PW   = "suryansh2003";
const char* DB   = "hotel_management";

// ---------- Global DB connection ----------
MYSQL* conn;

// ---------- Console Utilities ----------
void setColor(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

void pauseScreen() {
    setColor(8);
    cout << "\n\n   Press Enter to continue...";
    setColor(7);
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

void showHeader(const string& title, int color = 14) {
    system("cls");
    setColor(color);
    cout << "\n+----------------------------------------------------------+\n";
    cout << "¦" << setw((58 + title.size()) / 2) << title
         << setw(58 - (58 + title.size()) / 2 + 1) << "¦\n";
    cout << "+----------------------------------------------------------+\n";
    setColor(7);
}

// ---------- Customer Class ----------
class Customer {
public:
    string name;
    string address;
    string phone;

    void inputDetails() {
        cin.ignore();
        cout << "   ? Customer Name : "; getline(cin, name);
        cout << "   ? Address       : "; getline(cin, address);
        cout << "   ? Phone         : "; getline(cin, phone);
    }
};

// ---------- Room Class ----------
class Room {
public:
    int roomNo;
    string roomType;
    int days;
    long long cost;

    bool isValidRoom() {
        return (roomNo >= 1 && roomNo <= 100);
    }
};

// ---------- Hotel Management Class ----------
class HotelManagement {
public:
    int checkRoomAvailability(int r) {
        stringstream ss;
        ss << "SELECT room_no FROM hotel_records WHERE room_no = " << r;
        if (mysql_query(conn, ss.str().c_str())) {
            setColor(12);
            cout << "   ? DB Error: " << mysql_error(conn) << endl;
            setColor(7);
            return 2;
        }
        MYSQL_RES* res = mysql_store_result(conn);
        bool booked = mysql_num_rows(res) > 0;
        mysql_free_result(res);
        if (booked) return 1;
        if (r < 1 || r > 100) return 2;
        return 0;
    }

    void addBooking() {
        showHeader("BOOK A ROOM");

        Room room;
        cout << "   ? Enter Room Number (1-100): ";
        cin >> room.roomNo;

        int flag = checkRoomAvailability(room.roomNo);
        if (flag == 1) { setColor(12); cout << "   ? Room already booked."; setColor(7); pauseScreen(); return; }
        if (flag == 2) { setColor(12); cout << "   ? Invalid room."; setColor(7); pauseScreen(); return; }

        Customer cust;
        cust.inputDetails();

        setColor(11);
        cout << "\n   Choose Room Type:\n";
        cout << "   1. Deluxe       (Rs.10000/day)\n";
        cout << "   2. Executive    (Rs.12500/day)\n";
        cout << "   3. Presidential (Rs.15000/day)\n";
        setColor(7);
        cout << "   ? Choice: ";
        int rtChoice;
        cin >> rtChoice;

        long long costPerDay = 0;
        if (rtChoice == 1) { room.roomType = "Deluxe"; costPerDay = 10000; }
        else if (rtChoice == 2) { room.roomType = "Executive"; costPerDay = 12500; }
        else if (rtChoice == 3) { room.roomType = "Presidential"; costPerDay = 15000; }
        else { setColor(12); cout << "   ? Invalid choice."; setColor(7); pauseScreen(); return; }

        cout << "   ? Number of Days: ";
        cin >> room.days;
        room.cost = costPerDay * room.days;

        stringstream ss;
        ss << "INSERT INTO hotel_records VALUES(" << room.roomNo << ", '"
           << cust.name << "', '" << cust.address << "', '" << cust.phone << "', "
           << room.days << ", " << room.cost << ", '" << room.roomType << "', 0)";

        if (mysql_query(conn, ss.str().c_str())) {
            setColor(12);
            cout << "   ? Insert Error: " << mysql_error(conn);
            setColor(7);
        } else {
            setColor(10);
            cout << "\n   +------------------------------------+\n";
            cout << "   ¦   Room booked successfully!        ¦\n";
            cout << "   ¦   Type: " << room.roomType << setw(28 - room.roomType.size()) << " " << "¦\n";
            cout << "   ¦   Total Cost: Rs." << room.cost << setw(15) << " " << "¦\n";
            cout << "   +------------------------------------+\n";
            setColor(7);
        }
        pauseScreen();
    }

    void displayCustomer() {
        showHeader("CUSTOMER INFO");
        int r;
        cout << "   ? Enter Room Number: "; cin >> r;
        stringstream ss;
        ss << "SELECT * FROM hotel_records WHERE room_no = " << r;

        if (mysql_query(conn, ss.str().c_str())) {
            setColor(12); cout << "   ? Error: " << mysql_error(conn); setColor(7);
            pauseScreen(); return;
        }
        MYSQL_RES* res = mysql_store_result(conn);
        MYSQL_ROW row = mysql_fetch_row(res);
        if (!row) {
            setColor(14); cout << "   ? Room vacant."; setColor(7);
        } else {
            setColor(11);
            cout << "\n   Room No   : " << row[0]
                 << "\n   Name      : " << row[1]
                 << "\n   Address   : " << row[2]
                 << "\n   Phone     : " << row[3]
                 << "\n   Days      : " << row[4]
                 << "\n   Cost (Rs) : " << row[5]
                 << "\n   Room Type : " << row[6];
            setColor(7);
        }
        mysql_free_result(res);
        pauseScreen();
    }

    void listRooms() {
        showHeader("ROOMS LIST");

        cout << left << setw(8) << "Room" << setw(20) << "Name"
             << setw(25) << "Address" << setw(15) << "Type" << setw(15) << "Phone" << "\n";
        cout << string(90, '-') << "\n";

        if (mysql_query(conn, "SELECT room_no,name,address,rtype,phone FROM hotel_records ORDER BY room_no")) {
            setColor(12); cout << "   ? Error: " << mysql_error(conn); setColor(7);
            pauseScreen(); return;
        }
        MYSQL_RES* res = mysql_store_result(conn);
        MYSQL_ROW row;
        while ((row = mysql_fetch_row(res))) {
            cout << left << setw(8) << row[0]
                 << setw(20) << row[1]
                 << setw(25) << row[2]
                 << setw(15) << row[3]
                 << setw(15) << row[4] << "\n";
        }
        mysql_free_result(res);
        pauseScreen();
    }

    void checkoutCustomer() {
        showHeader("CHECKOUT");
        int r;
        cout << "   ? Enter Room Number: "; cin >> r;
        stringstream ss;
        ss << "SELECT name,address,phone,rtype,cost FROM hotel_records WHERE room_no = " << r;
        if (mysql_query(conn, ss.str().c_str())) {
            setColor(12); cout << "   ? Error: " << mysql_error(conn); setColor(7);
            pauseScreen(); return;
        }
        MYSQL_RES* res = mysql_store_result(conn);
        MYSQL_ROW row = mysql_fetch_row(res);
        if (!row) {
            setColor(14); cout << "   ? Room vacant."; setColor(7); mysql_free_result(res); pauseScreen(); return;
        }

        setColor(11);
        cout << "\n   Name  : " << row[0]
             << "\n   Addr  : " << row[1]
             << "\n   Phone : " << row[2]
             << "\n   Type  : " << row[3]
             << "\n   Bill  : " << row[4];
        setColor(7);
        mysql_free_result(res);

        char ch;
        cout << "\n\n   Confirm checkout (y/n): "; cin >> ch;
        if (ch == 'y' || ch == 'Y') {
            stringstream del; del << "DELETE FROM hotel_records WHERE room_no = " << r;
            if (mysql_query(conn, del.str().c_str())) {
                setColor(12); cout << "   ? Delete Error: " << mysql_error(conn); setColor(7);
            } else {
                setColor(10); cout << "   ? Customer checked out."; setColor(7);
            }
        }
        pauseScreen();
    }

    void restaurantOrder() {
        showHeader("RESTAURANT ORDER");

        int r, ch, num;
        cout << "   1. Breakfast (Rs.500/person)\n";
        cout << "   2. Lunch     (Rs.1000/person)\n";
        cout << "   3. Dinner    (Rs.1200/person)\n";
        cout << "   ? Choice: ";
        cin >> ch;
        cout << "   ? Room No: "; cin >> r;
        cout << "   ? No. of People: "; cin >> num;

        long long add = 0;
        if (ch == 1) add = 500LL * num;
        else if (ch == 2) add = 1000LL * num;
        else if (ch == 3) add = 1200LL * num;
        else { cout << "   ? Invalid choice."; pauseScreen(); return; }

        stringstream upd;
        upd << "UPDATE hotel_records SET cost = cost + " << add << ", pay = pay + " << add
            << " WHERE room_no = " << r;
        if (mysql_query(conn, upd.str().c_str())) {
            setColor(12); cout << "   ? Error: " << mysql_error(conn); setColor(7);
        } else {
            setColor(10); cout << "   ? Order added to bill."; setColor(7);
        }
        pauseScreen();
    }

    void mainMenu() {
        int choice;
        do {
            showHeader("HOTEL MANAGEMENT SYSTEM", 13);

            setColor(11);
            cout << "   1. Book Room\n";
            cout << "   2. Customer Info\n";
            cout << "   3. Rooms List\n";
            cout << "   4. Checkout\n";
            cout << "   5. Restaurant Order\n";
            cout << "   6. Exit\n";
            setColor(7);

            cout << "\n   ? Enter your choice: ";
            cin >> choice;

            switch (choice) {
                case 1: addBooking(); break;
                case 2: displayCustomer(); break;
                case 3: listRooms(); break;
                case 4: checkoutCustomer(); break;
                case 5: restaurantOrder(); break;
                case 6:
                    setColor(10);
                    cout << "\n   +----------------------------+\n";
                    cout << "   ¦   Thank you for visiting!  ¦\n";
                    cout << "   +----------------------------+\n";
                    setColor(7);
                    break;
                default:
                    setColor(12);
                    cout << "   ? Invalid choice.";
                    setColor(7);
                    pauseScreen();
            }
        } while (choice != 6);
    }
};

// ---------- Main ----------
int main() {
    conn = mysql_init(0);
    if (!mysql_real_connect(conn, HOST, USER, PW, DB, 0, NULL, 0)) {
        setColor(12);
        cout << "   ? Connection Error: " << mysql_error(conn) << endl;
        setColor(7);
        return 1;
    }

    HotelManagement hm;
    hm.mainMenu();

    mysql_close(conn);
    return 0;
}
