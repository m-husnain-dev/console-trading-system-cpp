#include <iostream>
#include <fstream>
#include <string>
#include <ctime>
#include <cstdlib>
using namespace std;
// MEMBER 1 : AUTHENTICATION, AHMAD BIN KHALID

string encryptPassword(string p){
    for (int i=0;i<p.length();i++)
        p[i]=p[i]+3;
    return p;
}
bool strongPassword(string p){
    return p.length()>= 6;
}
bool userExists(string uname) {
    ifstream file("users.txt");
    string u,p;
    int bal;
    while (file>>u>>p>>bal) {
        if (u==uname) {
            file.close();
            return true;
        }
    }
    file.close();
    return false;
}
void registerUser() {
    string uname,pass;
    int bal;
    cout<<"\n--- Register ---\n";
    cout<<"Username: ";
    cin>>uname;
    if (userExists(uname)) {
        cout<<"User already exists!\n";
        return;
    }
    cout<<"Password: ";
    cin>>pass;

    if(!strongPassword(pass)) {
        cout<<"Password should atleat 6 characters\n";
        return;
    }
    cout << "Initial Balance: ";
    cin >> bal;

    ofstream file("users.txt", ios::app);
    file<<uname<<" "<<encryptPassword(pass) << " " << bal << endl;
    file.close();

    cout<<"Registration successful!\n";
}

bool loginUser(string &currentUser, int &balance) {
    string uname,pass,u,p;
    int bal;
    cout<<"\n--- Login ---\n";
    cout<<"Username: ";
    cin>>uname;
    cout<<"Password: ";
    cin>>pass;

    ifstream file("users.txt");
    while (file>>u>>p>>bal) {
        if (u==uname&&p==encryptPassword(pass)) {
            currentUser=u;
            balance=bal;
            file.close();
            cout<<"Login successful!\n";
            return true;
        }
    }
    file.close();
    cout<<"Invalid login!\n";
    return false;
}

void updateBalance(string uname, int newBal) {
    ifstream in("users.txt");
    ofstream out("temp.txt");
    string u,p;
    int bal;
    while (in>>u>>p>>bal) {
        if (u==uname)
            out<<u<<" "<<p<<" "<<newBal<<endl;
        else
            out<<u<<" "<<p<<" "<<bal<<endl;
    }
    in.close();
    out.close();

    remove("users.txt");
    rename("temp.txt", "users.txt");
}
// MEMBER 3 : ACCOUNT (Deposit / Withdraw) MIAN ABDUL MANAN

void deposit(int &balance) {
    int amt;
    cout<<"Deposit amount: ";
    cin>>amt;
    if (amt>0) {
        balance+=amt;
        cout<<"Deposit successful!\n";
    }
}
void withdraw(int &balance){
    int amt;
    cout<<"Withdraw amount: ";
    cin>>amt;
    if (amt>balance) {
        cout<<"Insufficient balance!\n";
        return;
    }
    balance-=amt;
    cout<<"Withdraw successful!\n";
}
// MEMBER 2 : TRADING WITH PORTFOLIO, MUHAMMAD HUSNAIN

string stocks[5]={"AAPL","TSLA","META","AMZN","GOOG"};
int basePrice[5]={180,250,320,140,130};
int owned[5]={0,0,0,0,0};
int buyPrice[5]={0,0,0,0,0};
struct Trade {
    string stock;
    string type;
    int qty;
    int price;
};
Trade history[50];
int hCount=0;
int livePrice(int i) {
    // fluctuates hogi base price se between +or-10
    return basePrice[i]+(rand()%21-10);
}

void showStocks() {
    cout<<"\n--- Stocks Market ---\n";
    for (int i=0;i<5;i++)
        cout<<i<<". "<<stocks[i]<<" Price: "<<livePrice(i)<<endl;
}

void showPortfolio() {
    cout<<"\n--- Your Portfolio ---\n";
    cout<<"Stock\tQty\tBuyPrice\tCurrentPrice\tValue\tProfit/Loss\n";
    for(int i=0;i<5;i++) {
        if(owned[i]>0) {
            int current=livePrice(i);
            int value=current*owned[i];
            int profit=(current-buyPrice[i])*owned[i];
            cout<<stocks[i]<<"\t"<<owned[i]<<"\t"<<buyPrice[i]<<"\t\t"<<current<<"\t\t"<<value<<"\t"<<profit<<endl;
        }
    }
}
void buyStock(int &balance) {
    int c,q;
    showStocks();
    cout<<"Choice: ";
    cin>>c;
    cout<<"Qty: ";
    cin>>q;
    int price=livePrice(c);
    int total=price*q;

    if (total>balance) {
        cout<<"Not enough Balance !\n";
        return;
    }
    balance-=total;
    owned[c]+=q;
    buyPrice[c]=price;
    history[hCount++]={stocks[c],"BUY",q,price};
    cout<<"Stock bought!\n";
}
void sellStock(int &balance) {
    int c,q;
    cout<<"Stock no: ";
    cin>>c;
    cout<<"Qty: ";
    cin>>q;
    if (q>owned[c]) {
        cout<<"Not enough stock!\n";
        return;
    }
    int price=livePrice(c);
    balance+=price*q;
    owned[c]-=q;
    history[hCount++]={stocks[c],"SELL",q,price};
    cout<<"Stock sold!\n";
}

void showHistory() {
    cout<<"\n--- Trade History ---\n";
    for(int i=0;i<hCount;i++) {
        cout<<history[i].type<< " "<<history[i].stock<< " "<<history[i].qty<<" @ "<<history[i].price<<endl;
    }
}
// MAIN PROJECT

int main() {
    srand(time(0));
    int choice;
    string currentUser;
    int balance=0;
    do {
        cout<<"\n1.Register\n2.Login\n3.Exit\nChoice: ";
        cin>>choice;
        if (choice==1)
            registerUser();
        else if (choice==2) {
            if (loginUser(currentUser,balance)) {
                int op;
                do {
                    cout<<"\nBalance: "<<balance<<endl;
                    cout<<"\n1.Deposit\n2.Withdraw\n3.Buy\n4.Sell\n5.Show Portfolio\n6.Show Live Prices\n7.History\n8.Logout\nChoice: ";
                    cin>>op;

                    if (op==1) deposit(balance);
                    else if (op==2) withdraw(balance);
                    else if (op==3) buyStock(balance);
                    else if (op==4) sellStock(balance);
                    else if (op==5) showPortfolio();        // Portfolio ke liye
                    else if (op==6) showStocks();           // Live prices
                    else if (op==7) showHistory();

                } while (op!=8);
                updateBalance(currentUser, balance);
                cout<<"Logged out!\n";
            }
        }

    } while (choice!=3);

    return 0;
}


