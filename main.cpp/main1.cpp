#include <iostream>
#include <string>
#include <iomanip>
#include <vector>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <stdexcept>
#include <cctype>
#include <limits>
#include <cstdint>
#include <cmath>

using namespace std;

// ==========================================
// 2.1 BORROWER REGISTRATION
// ==========================================
class borrower{
    public:
    int id;
    string name,phone,address,occupation,group;
    bool active;
    borrower(){
        id=0;
        active=true;
    }
    void getborrowerdetails(){
        cout<<"\nEnter Borrower ID : ";
        cin>>id;
        cin.ignore(numeric_limits<streamsize>::max(),'\n');
        cout<<"Enter the Name : ";
        getline(cin,name);
        cout<<"Enter phone number : ";
        getline(cin,phone);
        cout<<"Enter the Address : ";
        getline(cin,address);
        cout<<"Enter the occupation : ";
        getline(cin,occupation);
        cout<<"Enter the group : ";
        getline(cin,group);
        active=true;
    }

    void displayborrower(){
        cout<<"\nBorrower ID : "<<id;
        cout<<"\nName : "<<name;
        cout<<"\nPhone : "<<phone;
        cout<<"\nAddress : "<<address;
        cout<<"\nOccupation : "<<occupation;
        cout<<"\nGroup : "<<group;
        if(active)
            cout<<"\nStatus : Active";
        else
            cout<<"\nStatus : Inactive";
    }

    void updateborrower(){
        cin.ignore(numeric_limits<streamsize>::max(),'\n');
        cout<<"\nEnter New name : ";
        getline(cin,name);
        cout<<"Enter new phone : ";
        getline(cin,phone);
        cout<<"Enter New Address : ";
        getline(cin,address);
        cout<<"Enter Occupation : ";
        getline(cin,occupation);
        cout<<"Enter New group : ";
        getline(cin,group);
    }

    void changeborrowerstatus(){
        int choice;
        cout<<"\n1.Active";
        cout<<"\n2.Inactive";
        cout<<"\nEnter choice : ";
        cin>>choice;
        if(choice==1)
            active=true;
        else if(choice==2)
            active=false;
        else
            cout<<"\nInvalid choice";
    }
};

// ==========================================
// 2.2 LOAN APPLICATION AND APPROVAL
// ==========================================
class loan{
    public:
    int loanid;
    int borrowerid;
    double amount;
    string purpose;
    int tenure;
    double interest;
    string status;

    string applicationdate;
    string interestmethod;
    string reviewremarks;
    double approval_limit;
    loan(){
        loanid=0;
        borrowerid=0;
        amount=0;
        tenure=0;
        interest=0;
        status="Submitted";
        applicationdate="";
        interestmethod="";
        reviewremarks="";
        approval_limit=0;
    }

    void displayloan(){
        cout<<"\nLoan ID : "<<loanid;
        cout<<"\nBorrower ID : "<<borrowerid;
        cout<<"\nLoan Amount : "<<fixed<<setprecision(2)<<amount;
        cout<<"\nPurpose : "<<purpose;
        cout<<"\nTenure : "<<tenure<<" months";
        cout<<"\nInterest : "<<interest<<"%";
        cout<<"\nStatus : "<<status;
        cout<<"\nApplication Date : "<<applicationdate;
        cout<<"\nInterest Method : "<<interestmethod;
        cout<<"\nReview Remarks : "<<reviewremarks;
        cout<<"\nApproval Limit : "<<approval_limit;
    }
};


// ==========================================
// 2.3 REPAYMENT SCHEDULE GENERATION
// ==========================================
class instalment{
    public:
    int loanid;
    int instalmentno;
    string duedate;
    double principal;
    double interest;
    double dueamount;
    double openingbalance;
    double closingbalance;
    double paid;
    instalment(){
        loanid=0;
        instalmentno=0;
        principal=0;
        interest=0;
        dueamount=0;
        openingbalance=0;
        closingbalance=0;
        paid=0;
        duedate="";
    }

    void displayinstalment(){
        cout<<"\nInstalment No : "<<instalmentno;
        cout<<"\nDue Date : "<<duedate;
        cout<<"\nPrincipal : "<<principal;
        cout<<"\nInterest : "<<interest;
        cout<<"\nDue Amount : "<<dueamount;
        cout<<"\nOpening Balance : "<<openingbalance;
        cout<<"\nClosing Balance : "<<closingbalance;
        cout<<"\nPaid Amount : "<<paid;
        cout<<"\nOutstanding : "<<dueamount-paid;
    }
};


// ==========================================
// 2.4 REPAYMENT COLLECTION
// ==========================================
class receipt{
    public:
    int receiptno;
    int loanid;
    string paymentdate;
    double amount;
    receipt(){
        receiptno=0;
        loanid=0;
        paymentdate="";
        amount=0;
    }

    void displayreceipt(){
        cout<<"\nReceipt Number : "<<receiptno;
        cout<<"\nLoan ID : "<<loanid;
        cout<<"\nPayment Date : "<<paymentdate;
        cout<<"\nPayment Amount : "<<amount;
    }
};


// ==========================================
// 3. VALIDATION FUNCTIONS
// ==========================================
void validatedate(string date){
    if(date.length()!=10 ||
       date[2]!='/' ||
       date[5]!='/'){
        throw runtime_error("Invalid Date Format!");
    }
    for(int i=0;i<10;i++){
        if(i==2 || i==5)
            continue;
        if(!isdigit(date[i]))
            throw runtime_error("Invalid Date!");
    }
    int day=stoi(date.substr(0,2));
    int month=stoi(date.substr(3,2));
    int year=stoi(date.substr(6,4));
    if(year<1 || month<1 || month>12 || day<1)
        throw runtime_error("Invalid Date!");
    int days=31;
    if(month==4 || month==6 ||
       month==9 || month==11){
        days=30;
    }
    else if(month==2){
        days=28;
        if(year%400==0 ||
           (year%4==0 && year%100!=0)){
            days=29;
        }
    }
    if(day>days)
        throw runtime_error("Invalid Calendar Date!");
}

int datevalue(string date){
    int day=stoi(date.substr(0,2));
    int month=stoi(date.substr(3,2));
    int year=stoi(date.substr(6,4));
    return year*10000+month*100+day;
}

string addmonth(string date,int months){
    int day=stoi(date.substr(0,2));
    int month=stoi(date.substr(3,2));
    int year=stoi(date.substr(6,4));
    int total=year*12+(month-1)+months;
    year=total/12;
    month=total%12+1;
    int days=31;
    if(month==4 || month==6 ||
       month==9 || month==11)
               days=30;
    else if(month==2){
        days=28;
        if(year%400==0 ||
           (year%4==0 && year%100!=0))
            days=29;
    }
    if(day>days)
        day=days;
    stringstream ss;
    ss<<setfill('0')<<setw(2)<<day<<"/"
      <<setw(2)<<month<<"/"<<setw(4)<<year;
    return ss.str();
}