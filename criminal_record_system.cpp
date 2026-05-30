/*
 * ============================================================
 *   CENTRAL JAIL CRIMINAL RECORD MANAGEMENT SYSTEM
 *   Language : C++17
 *   Compiler : g++ -std=c++17
 * ============================================================
 */

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <iomanip>
#include <algorithm>
#include <limits>

using namespace std;

// ─────────────────────────────────────────────
//  Data structure for one criminal record
// ─────────────────────────────────────────────
struct Criminal {
    int    id;
    string name;
    int    age;
    string gender;
    string crime;
    string crimeCategory;   // Violent / Non-violent / Economic / Cyber / Drug
    int    sentenceYears;
    int    sentenceMonths;
    string entryDate;       // DD-MM-YYYY
    string releaseDate;
    bool   onBail;
    string bailStartDate;
    string bailEndDate;
    int    cellNo;
    string status;          // Imprisoned / On Bail / Released / Absconding
    string remarks;
};

// ─────────────────────────────────────────────
//  Global record store
// ─────────────────────────────────────────────
vector<Criminal> records;
int nextId = 1;
const string DATA_FILE = "criminal_records.dat";

// ─────────────────────────────────────────────
//  Utility helpers
// ─────────────────────────────────────────────
void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void pauseScreen() {
    cout << "\n  Press Enter to continue...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

string toUpper(string s) {
    transform(s.begin(), s.end(), s.begin(), ::toupper);
    return s;
}

void printLine(char c = '-', int len = 70) {
    cout << string(len, c) << "\n";
}

void printHeader(const string& title) {
    clearScreen();
    printLine('=');
    cout << setw(35 + title.size()/2) << title << "\n";
    cout << setw(42) << "CENTRAL JAIL MANAGEMENT SYSTEM\n";
    printLine('=');
    cout << "\n";
}

// ─────────────────────────────────────────────
//  Persistence helpers (CSV format)
// ─────────────────────────────────────────────
string csvEscape(const string& s) {
    // wrap in quotes if it contains a comma
    if (s.find(',') != string::npos)
        return "\"" + s + "\"";
    return s;
}

void saveRecords() {
    ofstream f(DATA_FILE);
    if (!f) { cerr << "  [ERROR] Cannot open file for writing.\n"; return; }
    f << "ID,Name,Age,Gender,Crime,Category,SentYr,SentMo,"
         "EntryDate,ReleaseDate,OnBail,BailStart,BailEnd,"
         "CellNo,Status,Remarks\n";
    for (auto& r : records) {
        f << r.id << ","
          << csvEscape(r.name) << ","
          << r.age << ","
          << r.gender << ","
          << csvEscape(r.crime) << ","
          << r.crimeCategory << ","
          << r.sentenceYears << ","
          << r.sentenceMonths << ","
          << r.entryDate << ","
          << r.releaseDate << ","
          << (r.onBail ? 1 : 0) << ","
          << r.bailStartDate << ","
          << r.bailEndDate << ","
          << r.cellNo << ","
          << r.status << ","
          << csvEscape(r.remarks) << "\n";
    }
    f.close();
}

void loadRecords() {
    ifstream f(DATA_FILE);
    if (!f) return; // first run – no file yet
    string line;
    getline(f, line); // skip header
    while (getline(f, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string tok;
        Criminal r;
        auto readTok = [&]() -> string {
            if (ss.peek() == '"') {
                ss.ignore(); getline(ss, tok, '"'); ss.ignore();
            } else {
                getline(ss, tok, ',');
            }
            return tok;
        };
        r.id            = stoi(readTok()); ss.ignore(1);
        r.name          = readTok();       ss.ignore(1);
        r.age           = stoi(readTok()); ss.ignore(1);
        r.gender        = readTok();       ss.ignore(1);
        r.crime         = readTok();       ss.ignore(1);
        r.crimeCategory = readTok();       ss.ignore(1);
        r.sentenceYears = stoi(readTok()); ss.ignore(1);
        r.sentenceMonths= stoi(readTok()); ss.ignore(1);
        r.entryDate     = readTok();       ss.ignore(1);
        r.releaseDate   = readTok();       ss.ignore(1);
        r.onBail        = stoi(readTok()); ss.ignore(1);
        r.bailStartDate = readTok();       ss.ignore(1);
        r.bailEndDate   = readTok();       ss.ignore(1);
        r.cellNo        = stoi(readTok()); ss.ignore(1);
        r.status        = readTok();       ss.ignore(1);
        r.remarks       = readTok();
        if (r.id >= nextId) nextId = r.id + 1;
        records.push_back(r);
    }
    f.close();
}

// ─────────────────────────────────────────────
//  Display a single record (detailed)
// ─────────────────────────────────────────────
void displayRecord(const Criminal& r) {
    printLine('-');
    cout << "  Record ID      : " << r.id                    << "\n";
    cout << "  Name           : " << r.name                  << "\n";
    cout << "  Age / Gender   : " << r.age << " / " << r.gender << "\n";
    cout << "  Crime          : " << r.crime                 << "\n";
    cout << "  Category       : " << r.crimeCategory         << "\n";
    cout << "  Sentence       : " << r.sentenceYears << " yr(s)  "
         << r.sentenceMonths << " month(s)\n";
    cout << "  Entry Date     : " << r.entryDate             << "\n";
    cout << "  Release Date   : " << r.releaseDate           << "\n";
    cout << "  On Bail        : " << (r.onBail ? "Yes" : "No") << "\n";
    if (r.onBail) {
        cout << "  Bail Period    : " << r.bailStartDate
             << " to " << r.bailEndDate << "\n";
    }
    cout << "  Cell No.       : " << r.cellNo               << "\n";
    cout << "  Status         : " << r.status               << "\n";
    cout << "  Remarks        : " << r.remarks              << "\n";
    printLine('-');
}

// ─────────────────────────────────────────────
//  Table header + row
// ─────────────────────────────────────────────
void printTableHeader() {
    cout << left
         << setw(5)  << "ID"
         << setw(22) << "Name"
         << setw(18) << "Crime"
         << setw(10) << "Sentence"
         << setw(7)  << "Cell"
         << setw(14) << "Status"
         << "\n";
    printLine('-');
}

void printTableRow(const Criminal& r) {
    string sent = to_string(r.sentenceYears) + "y "
                + to_string(r.sentenceMonths) + "m";
    cout << left
         << setw(5)  << r.id
         << setw(22) << r.name.substr(0, 20)
         << setw(18) << r.crime.substr(0, 16)
         << setw(10) << sent
         << setw(7)  << r.cellNo
         << setw(14) << r.status
         << "\n";
}

// ─────────────────────────────────────────────
//  1. ADD RECORD
// ─────────────────────────────────────────────
void addRecord() {
    printHeader("ADD NEW CRIMINAL RECORD");
    Criminal r;
    r.id = nextId++;

    cout << "  Name           : "; getline(cin, r.name);
    cout << "  Age            : "; cin >> r.age; cin.ignore();
    cout << "  Gender (M/F/O) : "; getline(cin, r.gender);
    cout << "  Crime Committed: "; getline(cin, r.crime);

    cout << "\n  Crime Category:\n"
         << "   1. Violent\n"
         << "   2. Non-Violent\n"
         << "   3. Economic\n"
         << "   4. Cyber\n"
         << "   5. Drug-related\n"
         << "  Choice         : ";
    int cat; cin >> cat; cin.ignore();
    string cats[] = {"Violent","Non-Violent","Economic","Cyber","Drug-related"};
    r.crimeCategory = (cat >= 1 && cat <= 5) ? cats[cat-1] : "Other";

    cout << "  Sentence Years : "; cin >> r.sentenceYears;  cin.ignore();
    cout << "  Sentence Months: "; cin >> r.sentenceMonths; cin.ignore();
    cout << "  Entry Date (DD-MM-YYYY) : "; getline(cin, r.entryDate);
    cout << "  Release Date (DD-MM-YYYY): "; getline(cin, r.releaseDate);

    cout << "  On Bail? (1=Yes / 0=No) : "; cin >> r.onBail; cin.ignore();
    if (r.onBail) {
        cout << "  Bail Start (DD-MM-YYYY) : "; getline(cin, r.bailStartDate);
        cout << "  Bail End   (DD-MM-YYYY) : "; getline(cin, r.bailEndDate);
        r.status = "On Bail";
    } else {
        r.bailStartDate = r.bailEndDate = "N/A";
        r.status = "Imprisoned";
    }

    cout << "  Cell No.       : "; cin >> r.cellNo; cin.ignore();
    cout << "  Remarks        : "; getline(cin, r.remarks);

    records.push_back(r);
    saveRecords();
    cout << "\n  [SUCCESS] Record added with ID: " << r.id << "\n";
    pauseScreen();
}

// ─────────────────────────────────────────────
//  2. VIEW ALL RECORDS
// ─────────────────────────────────────────────
void viewAllRecords() {
    printHeader("ALL CRIMINAL RECORDS");
    if (records.empty()) {
        cout << "  No records found.\n";
        pauseScreen(); return;
    }
    printTableHeader();
    for (auto& r : records) printTableRow(r);
    cout << "\n  Total records: " << records.size() << "\n";
    pauseScreen();
}

// ─────────────────────────────────────────────
//  3. SEARCH RECORD
// ─────────────────────────────────────────────
void searchRecord() {
    printHeader("SEARCH CRIMINAL RECORD");
    cout << "  Search by:\n"
         << "  1. ID\n"
         << "  2. Name\n"
         << "  3. Crime\n"
         << "  4. Cell No.\n"
         << "  5. Status\n"
         << "  Choice: ";
    int ch; cin >> ch; cin.ignore();

    vector<Criminal*> found;
    if (ch == 1) {
        cout << "  Enter ID: "; int id; cin >> id; cin.ignore();
        for (auto& r : records) if (r.id == id) found.push_back(&r);
    } else if (ch == 2) {
        cout << "  Enter Name (partial): "; string nm; getline(cin, nm);
        string nmU = toUpper(nm);
        for (auto& r : records)
            if (toUpper(r.name).find(nmU) != string::npos) found.push_back(&r);
    } else if (ch == 3) {
        cout << "  Enter Crime (partial): "; string cr; getline(cin, cr);
        string crU = toUpper(cr);
        for (auto& r : records)
            if (toUpper(r.crime).find(crU) != string::npos) found.push_back(&r);
    } else if (ch == 4) {
        cout << "  Enter Cell No.: "; int cell; cin >> cell; cin.ignore();
        for (auto& r : records) if (r.cellNo == cell) found.push_back(&r);
    } else if (ch == 5) {
        cout << "  Status (Imprisoned/On Bail/Released/Absconding): ";
        string st; getline(cin, st);
        string stU = toUpper(st);
        for (auto& r : records)
            if (toUpper(r.status) == stU) found.push_back(&r);
    }

    if (found.empty()) {
        cout << "\n  No matching records found.\n";
    } else {
        cout << "\n  Found " << found.size() << " record(s):\n\n";
        for (auto* r : found) displayRecord(*r);
    }
    pauseScreen();
}

// ─────────────────────────────────────────────
//  4. UPDATE RECORD
// ─────────────────────────────────────────────
void updateRecord() {
    printHeader("UPDATE CRIMINAL RECORD");
    cout << "  Enter Record ID to update: ";
    int id; cin >> id; cin.ignore();

    Criminal* rec = nullptr;
    for (auto& r : records) if (r.id == id) { rec = &r; break; }
    if (!rec) { cout << "  Record not found.\n"; pauseScreen(); return; }

    displayRecord(*rec);
    cout << "  What to update?\n"
         << "  1. Crime\n  2. Sentence\n  3. Cell No.\n"
         << "  4. Bail Info\n  5. Status\n  6. Remarks\n"
         << "  Choice: ";
    int ch; cin >> ch; cin.ignore();

    if (ch == 1) {
        cout << "  New Crime: "; getline(cin, rec->crime);
    } else if (ch == 2) {
        cout << "  New Sentence Years : "; cin >> rec->sentenceYears;  cin.ignore();
        cout << "  New Sentence Months: "; cin >> rec->sentenceMonths; cin.ignore();
        cout << "  New Release Date   : "; getline(cin, rec->releaseDate);
    } else if (ch == 3) {
        cout << "  New Cell No.: "; cin >> rec->cellNo; cin.ignore();
    } else if (ch == 4) {
        cout << "  On Bail? (1/0): "; cin >> rec->onBail; cin.ignore();
        if (rec->onBail) {
            cout << "  Bail Start: "; getline(cin, rec->bailStartDate);
            cout << "  Bail End  : "; getline(cin, rec->bailEndDate);
            rec->status = "On Bail";
        } else {
            rec->bailStartDate = rec->bailEndDate = "N/A";
        }
    } else if (ch == 5) {
        cout << "  New Status (Imprisoned/On Bail/Released/Absconding): ";
        getline(cin, rec->status);
    } else if (ch == 6) {
        cout << "  New Remarks: "; getline(cin, rec->remarks);
    }

    saveRecords();
    cout << "\n  [SUCCESS] Record updated.\n";
    pauseScreen();
}

// ─────────────────────────────────────────────
//  5. DELETE RECORD
// ─────────────────────────────────────────────
void deleteRecord() {
    printHeader("DELETE CRIMINAL RECORD");
    cout << "  Enter Record ID to delete: ";
    int id; cin >> id; cin.ignore();

    auto it = find_if(records.begin(), records.end(),
                      [id](const Criminal& r){ return r.id == id; });
    if (it == records.end()) {
        cout << "  Record not found.\n"; pauseScreen(); return;
    }
    displayRecord(*it);
    cout << "  Confirm delete? (y/n): ";
    char c; cin >> c; cin.ignore();
    if (c == 'y' || c == 'Y') {
        records.erase(it);
        saveRecords();
        cout << "  [SUCCESS] Record deleted.\n";
    } else {
        cout << "  Deletion cancelled.\n";
    }
    pauseScreen();
}

// ─────────────────────────────────────────────
//  6. STATISTICS / REPORT
// ─────────────────────────────────────────────
void showStatistics() {
    printHeader("JAIL STATISTICS REPORT");
    int total = records.size();
    int imprisoned = 0, onBail = 0, released = 0, absconding = 0;
    map<string,int> catCount;
    for (auto& r : records) {
        if      (r.status == "Imprisoned")  imprisoned++;
        else if (r.status == "On Bail")     onBail++;
        else if (r.status == "Released")    released++;
        else if (r.status == "Absconding")  absconding++;
        catCount[r.crimeCategory]++;
    }
    cout << "  Total Records   : " << total      << "\n";
    cout << "  Currently Jailed: " << imprisoned << "\n";
    cout << "  On Bail         : " << onBail     << "\n";
    cout << "  Released        : " << released   << "\n";
    cout << "  Absconding      : " << absconding << "\n\n";
    printLine('-');
    cout << "  Crime Category Breakdown:\n";
    for (auto& p : catCount)
        cout << "    " << left << setw(15) << p.first << ": " << p.second << "\n";
    printLine('-');
    pauseScreen();
}

// ─────────────────────────────────────────────
//  7. EXPORT TO TEXT REPORT
// ─────────────────────────────────────────────
void exportReport() {
    printHeader("EXPORT REPORT");
    string filename = "jail_report.txt";
    ofstream f(filename);
    if (!f) { cout << "  Cannot create file.\n"; pauseScreen(); return; }
    f << "====================================================\n";
    f << "       CENTRAL JAIL – CRIMINAL RECORDS REPORT\n";
    f << "====================================================\n\n";
    for (auto& r : records) {
        f << "ID: " << r.id << " | Name: " << r.name
          << " | Crime: " << r.crime
          << " | Sentence: " << r.sentenceYears << "y " << r.sentenceMonths << "m"
          << " | Cell: " << r.cellNo
          << " | Status: " << r.status << "\n";
        f << "  Category: " << r.crimeCategory
          << " | Entry: " << r.entryDate
          << " | Release: " << r.releaseDate
          << " | Bail: " << (r.onBail ? r.bailStartDate + " to " + r.bailEndDate : "No")
          << "\n";
        f << "  Remarks: " << r.remarks << "\n";
        f << "----------------------------------------------------\n";
    }
    f << "\nTotal records: " << records.size() << "\n";
    f.close();
    cout << "  [SUCCESS] Report exported to '" << filename << "'\n";
    pauseScreen();
}

// ─────────────────────────────────────────────
//  MAIN MENU
// ─────────────────────────────────────────────
void mainMenu() {
    while (true) {
        printHeader("MAIN MENU");
        cout << "  1. Add New Criminal Record\n";
        cout << "  2. View All Records\n";
        cout << "  3. Search Record\n";
        cout << "  4. Update Record\n";
        cout << "  5. Delete Record\n";
        cout << "  6. Statistics / Summary Report\n";
        cout << "  7. Export Records to Text File\n";
        cout << "  0. Exit\n";
        printLine();
        cout << "  Enter choice: ";
        int ch; cin >> ch; cin.ignore();
        switch (ch) {
            case 1: addRecord();       break;
            case 2: viewAllRecords();  break;
            case 3: searchRecord();    break;
            case 4: updateRecord();    break;
            case 5: deleteRecord();    break;
            case 6: showStatistics();  break;
            case 7: exportReport();    break;
            case 0:
                cout << "\n  Exiting system. Goodbye.\n\n";
                return;
            default:
                cout << "  Invalid choice. Try again.\n";
                pauseScreen();
        }
    }
}

// ─────────────────────────────────────────────
//  ENTRY POINT
// ─────────────────────────────────────────────
int main() {
    loadRecords();
    mainMenu();
    return 0;
}
