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

// ==========================================
// 2.6 FILE HANDLING HELPERS
// ==========================================
template<class T>
void writevalue(ofstream &file,T value){
    file.write(reinterpret_cast<const char*>(&value),sizeof(T));
}

template<class T>
void readvalue(ifstream &file,T &value){
    file.read(reinterpret_cast<char*>(&value),sizeof(T));
}

void writestring(ofstream &file,string value){
    uint32_t size=value.size();
    writevalue(file,size);
    file.write(value.c_str(),size);
}

void readstring(ifstream &file,string &value){
    uint32_t size;
    readvalue(file,size);
    if(!file || size>1000000)
        throw runtime_error("Invalid Binary String!");
    value.resize(size);
    if(size > 0)
        file.read(&value[0],size);
}
class loanmamager{
    private:
    vector<borrower> borrowers;
    vector<loan> loans;
    vector<instalment> instalments;
    vector<receipt> receipts;
     void validateborrowerid(int id){
        if(id<=0)
            throw runtime_error("Borrower ID Must Be Positive!");
        for(size_t i=0;i<borrowers.size();i++){
            if(borrowers[i].id==id)
                throw runtime_error("Borrower ID Already Exists!");
        }
    }

    void validateloanid(int id){
        if(id<=0)
            throw runtime_error("Loan ID Must Be Positive!");
        for(size_t i=0;i<loans.size();i++){
            if(loans[i].loanid==id)
                throw runtime_error("Loan ID Already Exists!");
        }
    }

    void validateborrowerdetails(borrower b){
        if(b.name.empty())
            throw runtime_error("Name Cannot Be Empty!");
        if(b.phone.empty())
            throw runtime_error("Phone Cannot Be Empty!");
        if(b.address.empty())
            throw runtime_error("Address Cannot Be Empty!");
        if(b.occupation.empty())
            throw runtime_error("Occupation Cannot Be Empty!");
        if(b.group.empty())
            throw runtime_error("Group Cannot Be Empty!");
    }
 int findborrower(int id){
        for(size_t i=0;i<borrowers.size();i++){
            if(borrowers[i].id==id && borrowers[i].active)
                return i;
        }
        return -1;
    }

    int findloan(int id){
        for(size_t i=0;i<loans.size();i++){
            if(loans[i].loanid==id)
                return i;
        }
        return -1;
   }

    void validateloandetails(loan l){
        if(l.amount<=0)
            throw runtime_error("Loan Amount Must Be Positive!");
        if(l.tenure<=0 || l.tenure>120)
            throw runtime_error("Invalid Loan Tenure!");
        if(l.interest<0 || l.interest>100)
            throw runtime_error("Invalid Interest Rate!");
        if(l.purpose.empty())
            throw runtime_error("Loan Purpose Cannot Be Empty!");
    }

    // ======================================
    // 3.3 STATUS TRANSITION VALIDATION
    // ======================================
    void changeloanstatus(int index,string newstatus){
        string oldstatus=loans[index].status;
        bool valid=false;
        if(oldstatus=="Submitted" &&
           (newstatus=="Under Review" ||
            newstatus=="Cancelled"))
            valid=true;
        else if(oldstatus=="Under Review" &&
                (newstatus=="Approved" ||
                 newstatus=="Rejected" ||
                 newstatus=="Cancelled"))
            valid=true;
        else if(oldstatus=="Approved" &&
                newstatus=="Disbursed")
            valid=true;
        if(!valid)
            throw runtime_error("Invalid Loan Status Transition!");
        loans[index].status=newstatus;
    }
double getoutstanding(int id){
        double balance=0;
        for(size_t i=0;i<instalments.size();i++){
            if(instalments[i].loanid==id){
                balance+=instalments[i].dueamount-
                         instalments[i].paid;
            }
        }
        return balance;
    }

    // ======================================
    // 2.1 BORROWER REGISTRATION
    // ======================================
    public:
    void addborrower(){
        borrower b;
        try{
            b.getborrowerdetails();
            validateborrowerid(b.id);
            validateborrowerdetails(b);
            borrowers.push_back(b);
            cout<<"\nBorrower Registered Successfully!";
        }
        catch(exception &e){
            cout<<"\nError : "<<e.what();
        }
    }
void searchborrower(){
        int search_id;
        cout<<"\nEnter Borrower ID to search : ";
        cin>>search_id;
        for(size_t i=0;i<borrowers.size();i++){
            if(borrowers[i].id==search_id){
                cout<<"\nBorrower Found!";
                borrowers[i].displayborrower();
                return;
            }
        }
        cout<<"\nBorrower Not Found!";
    }

    void updateborrowerdetails(){
        int update_id;
        cout<<"\nEnter Borrower ID to update : ";
        cin>>update_id;
        for(size_t i=0;i<borrowers.size();i++){
            if(borrowers[i].id==update_id){
                borrower old=borrowers[i];
                borrowers[i].updateborrower();
                try{
                    validateborrowerdetails(borrowers[i]);
                    cout<<"\nBorrower Updated Successfully!";
                }
                catch(exception &e){
                    borrowers[i]=old;
                    cout<<"\nError : "<<e.what();
                }
                return;
            }
        }
        cout<<"\nBorrower Not Found!";
    }

    void changeborrowerstatus(){
        int status_id;
        cout<<"\nEnter Borrower ID : ";
        cin>>status_id;
        for(size_t i=0;i<borrowers.size();i++){
            if(borrowers[i].id==status_id){
                borrowers[i].changeborrowerstatus();
                return;
            }
        }
        cout<<"\nBorrower Not Found!";
    }
