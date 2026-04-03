#include <bits/stdc++.h>
#include <thread>
#include <chrono>

using namespace std;
class Transaction 
{
public:
    string date;
    string category;
    double amount;

    Transaction(string d, string c, double a) : date(d), category(c), amount(a) {}
};

struct User 
{
    string username;
    string password;
    string fullName;
};
class FinanceManager 
{
private:
    vector<Transaction> list;
    string Filename;
    string Username;

public:

    void loadingEffect(string message) 
    {
        const int maxx = 20;
        cout << message << endl;
        for (int i = 0; i <= 100; i += 10) 
        {
            cout << i << "% : |";
            int pos = maxx * i / 100;
            for (int j = 0; j < maxx; ++j) 
            {
                if (j < pos) cout << "/";
                else cout << ".";
            }
            cout << "|\r";
            cout.flush();
            this_thread::sleep_for(chrono::milliseconds(60));
        }
        cout << endl;

    }

    void setUser(string uname, string fname)
    {
        Username = fname;
        Filename = uname + "_data.txt";
        list.clear();
    }

    void loadFromFile() 
    {
        loadingEffect("Dang tai du lieu cua " + Username); 
        ifstream inFile(Filename);
        string d, c;
        double a;
        while (inFile >> d) 
        {
            inFile.ignore();
            getline(inFile, c, '|');
            inFile >> a;
            list.push_back(Transaction(d, c, a));
        }
        inFile.close();
        cout << "=> Tai du lieu thanh cong!" << endl;
    }

    void saveToFile() 
    {
        loadingEffect("Dang luu du lieu an toan..."); 
        ofstream outFile(Filename);
        for (const auto &t : list) 
        {
            outFile << t.date << " " << t.category << "|" << t.amount << endl;
        }
        outFile.close();
    }

    void addTransaction() 
    {
        string date, cat;
        double amt;
        cout << "\n--- Nhap thong tin chi tieu ---" << endl;
        cout << "Ngay (dd/mm/yyyy): "; cin >> date;
        cin.ignore();
        cout << "Hang muc: "; getline(cin, cat);
        cout << "So tien: "; 
        while(!(cin >> amt)) 
        {
            cout << "Loi! Nhap lai so tien: ";
            cin.clear();
            cin.ignore(1000, '\n');
        }
        list.push_back(Transaction(date, cat, amt));
        cout << "=> Da them thanh cong!" << endl;
    }

    void viewTransactions() 
    {
        if (list.empty()) 
        {
            cout << "\nDanh sach cua " << Username << " dang trong!" << endl;
            return;
        }
        cout << "\nDANH SACH CHI TIEU CUA: " << Username << endl;
        cout << left << setw(5) << "STT" << setw(15) << "NGAY" << setw(25) << "HANG MUC" << "SO TIEN" << endl;
        for(int i = 1;i <= 60; i++)
        {
            cout << "-";
        }
        cout << endl; 
        for (int i = 0; i < (int)list.size(); i++) 
        {
            cout << left << setw(5) << i + 1 << setw(15) << list[i].date << setw(25) << list[i].category
                 << fixed << setprecision(0) << list[i].amount << " VND" << endl;
        }
    }

    void showStatistics() 
    {
        loadingEffect("Dang phan tich bieu do chi tieu...");
        if (list.empty()) return;
        map<string, double> mp;
        double sum = 0;
        for (const auto &t : list) 
        {
            mp[t.category] += t.amount;
            sum += t.amount;
        }
        cout << "\n--- THONG KE CHI TIEU (%) ---" << endl;
        for (auto const& [cat, amt] : mp) 
        {
            double percent = (amt / sum) * 100;
            cout << left << setw(20) << cat << ": " << fixed << setprecision(0) << amt << " VND (" << setprecision(1) << percent << "%)" << endl;
        }
        cout << ">>> TONG: " << sum << " VND" << endl;
    }

    void deleteTransaction() 
    {
        viewTransactions();
        if (list.empty()) return;
        int index;
        cout << "\nNhap STT muon xoa (0 de huy): "; 
        cin >> index;
        if (index > 0 && index <= (int)list.size()) 
        {
            list.erase(list.begin() + index - 1);
            cout << "=> Da xoa!" << endl;
        }
    }
};

int main() 
{
    FinanceManager manager;
    vector<User> users = {
        {"account1", "12345678", "Minh"},
        {"account2", "12345678", "Kiet"}
    };
    while (true) 
    {
        string userIn, passIn;
        bool loggedIn = false;
        User User;

        cout << "\n========== DANG NHAP HE THONG ==========" << endl;
        cout << "Username: "; 
        cin >> userIn;
        cout << "Password: "; 
        cin >> passIn;

        for (const auto& u : users) 
        {
            if (u.username == userIn && u.password == passIn) 
            {
                loggedIn = true;
                User = u;
                break;
            }
        }
        if (loggedIn) 
        {
            manager.loadingEffect("Dang xac thuc tai khoan...");
            cout << "\nChao mung " << User.fullName << " tro lai!" << endl;
            
            manager.setUser(User.username, User.fullName);
            manager.loadFromFile(); 

            int choice;
            bool logout = false;
            do 
            {
                cout << "\n--- QUAN LY CHI TIEU (" << User.fullName << ") ---" << endl;
                cout << "1. Them giao dich" << endl;
                cout << "2. Xem danh sach" << endl;
                cout << "3. Xoa giao dich" << endl;
                cout << "4. Thong ke (%)" << endl;
                cout << "5. Dang xuat" << endl;
                cout << "6. Luu va Thoat" << endl;
                cout << "Lua chon: ";
                if (!(cin >> choice)) 
                {
                    cin.clear(); cin.ignore(1000, '\n');
                    continue;
                }

                switch (choice) 
                {
                    case 1: manager.addTransaction(); break;
                    case 2: manager.viewTransactions(); break;
                    case 3: manager.deleteTransaction(); break;
                    case 4: manager.showStatistics(); break;
                    case 5: 
                        manager.saveToFile();
                        logout = true; 
                        cout << "=> " << User.fullName << " da dang xuat." << endl;
                        break;
                    case 6: 
                        manager.saveToFile();
                        cout << "Tam biet!" << endl;
                        return 0; 
                    default: cout << "Lua chon khong hop le!" << endl;
                }
            } 
            while (!logout);
        } 
        else 
        {
            cout << "Sai thong tin! Nhap '0' de thoat hoan toan hoac phim bat ky de thu lai: ";
            string opt; cin >> opt;
            if (opt == "0") break;
        }
    }
    return 0;
}