#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>

using namespace std;

const string FileName = "Clients.txt";

struct stClient {
    string AccNum, Pin, Name, Phone;
    double Balance;
    bool MarkForDelete = false;
};

void ShowMainMenu();
void ShowTransactionsMenu();

vector<string> Split(string S, string Delim = "#//#") {
    vector<string> vData;
    size_t pos = 0;
    while ((pos = S.find(Delim)) != string::npos) {
        vData.push_back(S.substr(0, pos));
        S.erase(0, pos + Delim.length());
    }
    if (S != "") vData.push_back(S);
    return vData;
}

stClient LineToRecord(string Line) {
    vector<string> vData = Split(Line);
    return { vData[0], vData[1], vData[2], vData[3], stod(vData[4]) };
}

string RecordToLine(stClient C, string Delim = "#//#") {
    return C.AccNum + Delim + C.Pin + Delim + C.Name + Delim + C.Phone + Delim + to_string(C.Balance);
}

vector<stClient> LoadData() {
    vector<stClient> vClients;
    fstream MyFile(FileName, ios::in);
    if (MyFile.is_open()) {
        string Line;
        while (getline(MyFile, Line)) vClients.push_back(LineToRecord(Line));
        MyFile.close();
    }
    return vClients;
}

void SaveData(vector<stClient>& vClients) {
    fstream MyFile(FileName, ios::out);
    for (auto& C : vClients) {
        if (!C.MarkForDelete) MyFile << RecordToLine(C) << endl;
    }
    MyFile.close();
}

bool Exists(string AccNum) {
    auto vClients = LoadData();
    for (auto& C : vClients) if (C.AccNum == AccNum) return true;
    return false;
}

void AddClient() {
    stClient C;
    cout << "\n[ Adding New Client ]\n";
    cout << "AccNum: "; cin >> ws; getline(cin, C.AccNum);
    while (Exists(C.AccNum)) {
        cout << "Exists! Another AccNum: "; getline(cin, C.AccNum);
    }
    cout << "Pin: "; getline(cin, C.Pin);
    cout << "Name: "; getline(cin, C.Name);
    cout << "Phone: "; getline(cin, C.Phone);
    cout << "Balance: "; cin >> C.Balance;

    fstream MyFile(FileName, ios::out | ios::app);
    MyFile << RecordToLine(C) << endl;
    cout << "\nAdded Successfully!";
}

void DeleteClient() {
    string Acc; cout << "\nEnter AccNum: "; cin >> Acc;
    auto vClients = LoadData();
    for (auto& C : vClients) {
        if (C.AccNum == Acc) {
            C.MarkForDelete = true;
            SaveData(vClients);
            cout << "\nDeleted Successfully!";
            return;
        }
    }
    cout << "\nNot Found!";
}

void UpdateClient() {
    string Acc; cout << "\nEnter AccNum: "; cin >> Acc;
    auto vClients = LoadData();
    for (auto& C : vClients) {
        if (C.AccNum == Acc) {
            cout << "New Name: "; cin >> ws; getline(cin, C.Name);
            cout << "New Pin: "; getline(cin, C.Pin);
            cout << "New Balance: "; cin >> C.Balance;
            SaveData(vClients);
            cout << "\nUpdated!";
            return;
        }
    }
    cout << "\nNot Found!";
}

void ShowList() {
    auto vClients = LoadData();
    cout << "\n" << string(70, '-') << "\n";
    cout << left << setw(15) << "AccNum" << setw(30) << "Name" << "Balance" << "\n";
    cout << string(70, '-') << "\n";
    for (auto& C : vClients) {
        cout << left << setw(15) << C.AccNum << setw(30) << C.Name << C.Balance << " $\n";
    }
}

void Transact(bool isWithdraw = false) {
    string Acc; cout << "\nAccNum: "; cin >> Acc;
    auto vClients = LoadData();
    for (auto& C : vClients) {
        if (C.AccNum == Acc) {
            double Amt; cout << "Amount: "; cin >> Amt;
            if (isWithdraw && Amt > C.Balance) { cout << "No Funds!"; return; }
            C.Balance += (isWithdraw ? -Amt : Amt);
            SaveData(vClients);
            cout << "Done! New Balance: " << C.Balance;
            return;
        }
    }
    cout << "Not Found!";
}

void ShowTransactionsMenu() {
    system("cls");
    cout << "==============================\n";
    cout << "      TRANSACTIONS MENU       \n";
    cout << "==============================\n";
    cout << "[1] Deposit\n[2] Withdraw\n[3] Total Balances\n[4] Main Menu\n";
    cout << "choose..  ";
    short op; cin >> op;
    if (op == 1) Transact();
    else if (op == 2) Transact(true);
    else if (op == 3) ShowList();
    else if (op == 4) return;
    cout << "\nPress any key..."; system("pause>0");
    ShowTransactionsMenu();
}

void ShowMainMenu() {
    system("cls");
    cout << "==============================\n";
    cout << "       CENTRAL BANKING        \n";
    cout << "==============================\n";
    cout << "1. List\n2. Add\n3. Delete\n4. Update\n5. Transactions\n6. Exit\n";
    cout << "==============================\nChoice: ";
    short op; cin >> op;
    switch (op) {
    case 1: ShowList(); break;
    case 2: AddClient(); break;
    case 3: DeleteClient(); break;
    case 4: UpdateClient(); break;
    case 5: ShowTransactionsMenu(); break;
    case 6: exit(0);
    }
    cout << "\nPress any key..."; system("pause>0");
    ShowMainMenu();
}

int main() {
    ShowMainMenu();
    return 0;
}