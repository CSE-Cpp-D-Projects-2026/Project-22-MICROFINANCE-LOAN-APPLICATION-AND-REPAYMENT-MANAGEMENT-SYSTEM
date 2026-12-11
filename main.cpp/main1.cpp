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

// ==========================================
// LOAN MANAGER CLASS
// ==========================================
class loanmamager{
    private:
    vector<borrower> borrowers;
    vector<loan> loans;
    vector<instalment> instalments;
    vector<receipt> receipts;
    
    // ======================================
    // 3.1 UNIQUE IDENTIFIER VALIDATION
    // ======================================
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

    // ======================================
    // 3.2 RELATED RECORD VALIDATION
    // ======================================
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

    // ======================================
    // 3.4 OUTSTANDING BALANCE
    // ======================================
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

    // ======================================
    // 2.2 LOAN APPLICATION
    // ======================================
    void applyloan(){
        loan l;
        try{
            cout<<"\nEnter Loan ID : ";
            cin>>l.loanid;
            validateloanid(l.loanid);
            cout<<"Enter Borrower ID : ";
            cin>>l.borrowerid;
            if(findborrower(l.borrowerid)==-1)
                throw runtime_error("Active Borrower Not Found!");
            cout<<"Enter Loan Amount : ";
            cin>>l.amount;
            cout<<"Enter Loan Purpose : ";
            cin.ignore(numeric_limits<streamsize>::max(),'\n');
            getline(cin,l.purpose);
            cout<<"Enter Tenure in Months : ";
            cin>>l.tenure;
            cout<<"Enter Interest Rate : ";
            cin>>l.interest;
            cout<<"Enter Application Date (DD/MM/YYYY) : ";
            cin>>l.applicationdate;
            validatedate(l.applicationdate);
            cout<<"\n1.Simple Interest";
            cout<<"\n2.Compound Interest";
            int choice;
            cout<<"\nSelect Interest Method : ";
            cin>>choice;
            if(choice==1)
                l.interestmethod="Simple";
            else if(choice==2)
                l.interestmethod="Compound";
            else
                throw runtime_error("Invalid Interest Method!");
            validateloandetails(l);
            l.status="Submitted";
            loans.push_back(l);
            cout<<"\nLoan Application Submitted Successfully!";
        }
        catch(exception &e){
            cout<<"\nError : "<<e.what();
        }
    }

    // ======================================
    // 2.2 LOAN REVIEW AND APPROVAL
    // ======================================
    void reviewloan(){
        int search_id;
        cout<<"\nEnter Loan ID to review : ";
        cin>>search_id;
        int index=findloan(search_id);
        if(index==-1){
            cout<<"\nLoan Not Found!";
            return;
        }
        try{
            loans[index].displayloan();
            if(loans[index].status!="Submitted" &&
               loans[index].status!="Under Review"){
                throw runtime_error("Loan Cannot Be Reviewed!");
            }
            cout<<"\n\n1.Under Review";
            cout<<"\n2.Approve Loan";
            cout<<"\n3.Reject Loan";
            int choice;
            cout<<"\nEnter Choice : ";
            cin>>choice;
            cin.ignore(numeric_limits<streamsize>::max(),'\n');
            cout<<"\nEnter Review Remarks : ";
            getline(cin,loans[index].reviewremarks);
            if(choice==1){
                changeloanstatus(index,"Under Review");
                cout<<"\nMoved to Under Review!";
            }
            else if(choice==2){
                cout<<"\nEnter Approval Limit : ";
                cin>>loans[index].approval_limit;
                if(loans[index].approval_limit<loans[index].amount){
                    loans[index].approval_limit=0;
                    throw runtime_error("Approval Limit Is Insufficient!");
                }
                changeloanstatus(index,"Approved");
                cout<<"\nLoan Approved Successfully!";
            }
            else if(choice==3){
                changeloanstatus(index,"Rejected");
                cout<<"\nLoan Rejected Successfully!";
            }
            else{
                throw runtime_error("Invalid Choice!");
            }
        }
        catch(exception &e){
            cout<<"\nError : "<<e.what();
        }
    }

    // ======================================
    // 2.2 LOAN DISBURSEMENT
    // ======================================
    void disburseloan(){
        int id;
        cout<<"\nEnter Loan ID : ";
        cin>>id;
        int index=findloan(id);
        if(index==-1){
            cout<<"\nLoan Not Found!";
            return;
        }
        try{
            if(loans[index].status!="Approved")
                throw runtime_error("Only Approved Loans Can Be Disbursed!");
            generateschedule_internal(index);
            changeloanstatus(index,"Disbursed");
            cout<<"\nLoan Disbursed Successfully!";
        }
        catch(exception &e){
            cout<<"\nError : "<<e.what();
        }
    }

    // ======================================
    // 2.3 REPAYMENT SCHEDULE GENERATION
    // ======================================
    void generateschedule_internal(int index){
        int id=loans[index].loanid;
        for(size_t i=0;i<instalments.size();i++){
            if(instalments[i].loanid==id)
                throw runtime_error("Schedule Already Exists!");
        }
        double balance=loans[index].amount;
        double principal=loans[index].amount/loans[index].tenure;

        // The entered annual interest rate is converted to a monthly rate.
        // Simple interest uses principal x annual rate x time.
        // Compound interest is compounded monthly for the selected tenure.
        double annualRate = loans[index].interest / 100.0;
        double totalinterest = 0.0;
        if(loans[index].interestmethod == "Simple") {
            totalinterest = loans[index].amount * annualRate *
                            loans[index].tenure / 12.0;
        }
        else if(loans[index].interestmethod == "Compound") {
            double monthlyRate = annualRate / 12.0;
            totalinterest = loans[index].amount *
                (pow(1.0 + monthlyRate, loans[index].tenure) - 1.0);
        }
        else {
            throw runtime_error("Unknown Interest Method!");
        }

        // This project distributes the calculated total interest equally
        // across the equal-principal instalments.
        double monthlyinterest = totalinterest / loans[index].tenure;
        for(int j=1;j<=loans[index].tenure;j++){
            instalment ins;
            ins.loanid=id;
            ins.instalmentno=j;
            ins.duedate=addmonth(loans[index].applicationdate,j);
            ins.openingbalance=balance;
            if(j==loans[index].tenure)
                ins.principal=balance;
            else
                ins.principal=principal;
            ins.interest=monthlyinterest;
            ins.dueamount=ins.principal+ins.interest;
            balance-=ins.principal;
            ins.closingbalance=balance;
            ins.paid=0;
            instalments.push_back(ins);
        }
        cout<<"\nRepayment Schedule Generated Successfully!";
    }

    void generateschedule(){
        int id;
        cout<<"\nEnter Loan ID : ";
        cin>>id;
        int index=findloan(id);
        if(index==-1){
            cout<<"\nLoan Not Found!";
            return;
        }
        try{
            if(loans[index].status!="Disbursed")
                throw runtime_error("Loan Must Be Disbursed First!");
            generateschedule_internal(index);
        }
        catch(exception &e){
            cout<<"\nError : "<<e.what();
        }
    }

    void displayschedule(){
        int id;
        cout<<"\nEnter Loan ID : ";
        cin>>id;
        bool found=false;
        for(size_t i=0;i<instalments.size();i++){
            if(instalments[i].loanid==id){
                instalments[i].displayinstalment();
                cout<<"\n----------------------";
                found=true;
            }
        }
        if(!found)
            cout<<"\nSchedule Not Found!";
    }

    // ======================================
    // 2.4 REPAYMENT COLLECTION
    // ======================================
    void collectrepayment(){
        receipt r;
        try{
            cout<<"\nEnter Receipt Number : ";
            cin>>r.receiptno;
            if(r.receiptno<=0)
                throw runtime_error("Invalid Receipt Number!");
            for(size_t i=0;i<receipts.size();i++){
                if(receipts[i].receiptno==r.receiptno)
                    throw runtime_error("Duplicate Receipt Number!");
            }
            cout<<"Enter Loan ID : ";
            cin>>r.loanid;
            int index=findloan(r.loanid);
            if(index==-1 ||
               loans[index].status!="Disbursed"){
                throw runtime_error("Disbursed Loan Not Found!");
            }
            cout<<"Enter Payment Date : ";
            cin>>r.paymentdate;
            validatedate(r.paymentdate);
            cout<<"Enter Payment Amount : ";
            cin>>r.amount;
            if(r.amount<=0)
                throw runtime_error("Payment Must Be Positive!");
            double balance=getoutstanding(r.loanid);
            if(balance<=0)
                throw runtime_error("No Outstanding Balance!");
            if(r.amount>balance)
                throw runtime_error("Payment Exceeds Outstanding Balance!");
                
            // Allocate payment to earliest unpaid instalments
            double remaining=r.amount;
            for(size_t i=0;i<instalments.size();i++){
                if(instalments[i].loanid==r.loanid){
                    double pending=
                    instalments[i].dueamount-instalments[i].paid;
                    if(pending>0){
                        double allocation;
                        if(remaining>=pending)
                            allocation=pending;
                        else
                            allocation=remaining;
                        instalments[i].paid+=allocation;
                        remaining-=allocation;
                    }
                    if(remaining<=0)
                        break;
                }
            }
            receipts.push_back(r);
            cout<<"\nPayment Recorded Successfully!";
            cout<<"\nRemaining Balance : "<<getoutstanding(r.loanid);
        }
        catch(exception &e){
            cout<<"\nError : "<<e.what();
        }
    }

    void displayreceipts(){
        if(receipts.size()==0){
            cout<<"\nNo Receipts Available!";
            return;
        }
        for(size_t i=0;i<receipts.size();i++){
            receipts[i].displayreceipt();
            cout<<"\n----------------------";
        }
    }

    // ======================================
    // 2.5 REPORTS
    // ======================================
    void borrowerloanhistory(){
        int id;
        cout<<"\nEnter Borrower ID : ";
        cin>>id;
        bool found=false;
        for(size_t i=0;i<loans.size();i++){
            if(loans[i].borrowerid==id){
                loans[i].displayloan();
                cout<<"\nOutstanding : "
                    <<getoutstanding(loans[i].loanid);
                found=true;
            }
        }
        if(!found)
            cout<<"\nNo Loan History Found!";
    }

    // Due and overdue instalment report
    void overdueReport(){
        string today;
        cout<<"\nEnter Report Date (DD/MM/YYYY) : ";
        cin>>today;
        try{
            validatedate(today);
            int todayvalue=datevalue(today);
            bool found=false;
            for(size_t i=0;i<instalments.size();i++){
                double pending=
                instalments[i].dueamount-instalments[i].paid;
                if(pending>0 &&
                   datevalue(instalments[i].duedate)<=todayvalue){
                    instalments[i].displayinstalment();
                    if(datevalue(instalments[i].duedate)<todayvalue)
                        cout<<"\nStatus : Overdue";
                    else
                        cout<<"\nStatus : Due Today";
                    found=true;
                }
            }
            if(!found)
                cout<<"\nNo Due or Overdue Instalments!";
        }
        catch(exception &e){
            cout<<"\nError : "<<e.what();
        }
    }

    // Collection summary
    void collectionreport(){
        double total=0;
        for(size_t i=0;i<receipts.size();i++){
            total+=receipts[i].amount;
        }
        cout<<"\nTotal Receipts : "<<receipts.size();
        cout<<"\nTotal Collection : "<<fixed<<setprecision(2)<<total;
        if(receipts.size()==0)
            cout<<"\nNo Collections Available!";
    }

    // Outstanding portfolio report
    void outstandingreport(){
        double total=0;
        for(size_t i=0;i<loans.size();i++){
            if(loans[i].status=="Disbursed"){
                double balance=getoutstanding(loans[i].loanid);
                cout<<"\nLoan ID : "<<loans[i].loanid;
                cout<<"\nOutstanding : "<<balance;
                total+=balance;
            }
        }
        cout<<"\nTotal Outstanding Portfolio : "<<total;
    }


    // Loan status report
    void loanstatusreport(){
        int choice;
        cout<<"\n1.Submitted";
        cout<<"\n2.Under Review";
        cout<<"\n3.Approved";
        cout<<"\n4.Rejected";
        cout<<"\n5.Disbursed";
        cout<<"\nEnter Choice : ";
        cin>>choice;
        string searchstatus;
        if(choice==1)
            searchstatus="Submitted";
        else if(choice==2)
            searchstatus="Under Review";
        else if(choice==3)
            searchstatus="Approved";
        else if(choice==4)
            searchstatus="Rejected";
        else if(choice==5)
            searchstatus="Disbursed";
        else{
            cout<<"\nInvalid Choice!";
            return;
        }
        bool found=false;
        for(size_t i=0;i<loans.size();i++){
            if(loans[i].status==searchstatus){
                loans[i].displayloan();
                found=true;
            }
        }
        if(!found)
            cout<<"\nNo Matching Loans Found!";
    }

    // Filter loans by application date
    void filterloansbydate(){
        string date;
        cout<<"\nEnter Application Date : ";
        cin>>date;
        try{
            validatedate(date);
            bool found=false;
            for(size_t i=0;i<loans.size();i++){
                if(loans[i].applicationdate==date){
                    loans[i].displayloan();
                    found=true;
                }
            }
            if(!found)
                cout<<"\nNo Matching Loans Found!";
        }
        catch(exception &e){
            cout<<"\nError : "<<e.what();
        }
    }

    // Sort loans by amount
    void sortloans(){
        if(loans.size()==0){
            cout<<"\nNo Loans Available!";
            return;
        }
        sort(loans.begin(),loans.end(),
            [](loan a,loan b){
                return a.amount<b.amount;
            }
        );
        cout<<"\nLoans Sorted By Amount!";
        for(size_t i=0;i<loans.size();i++){
            loans[i].displayloan();
            cout<<"\n----------------------";
        }
    }

    void displayallloans(){
        if(loans.size()==0){
            cout<<"\nNo Loans Available!";
            return;
        }
        for(size_t i=0;i<loans.size();i++){
            loans[i].displayloan();
            cout<<"\n----------------------";
        }
    }

    // ======================================
    // 3. CANCELLATION
    // ======================================
    void cancellloan(){
        int id;
        cout<<"\nEnter Loan ID : ";
        cin>>id;
        int index=findloan(id);
        if(index==-1){
            cout<<"\nLoan Not Found!";
            return;
        }
        try{
            changeloanstatus(index,"Cancelled");
            cout<<"\nLoan Cancelled Successfully!";
        }
        catch(exception &e){
            cout<<"\nError : "<<e.what();
        }
    }

    
    // ======================================
    // 2.6 TEXT FILE PERSISTENCE
    // ======================================
    void savetext(){
        try{
            ofstream file("microfinance.txt");
            if(!file)
                throw runtime_error("Unable to Open Text File!");
            file<<borrowers.size()<<"\n";
            for(size_t i=0;i<borrowers.size();i++){
                file<<borrowers[i].id<<"\n";
                file<<quoted(borrowers[i].name)<<"\n";
                file<<quoted(borrowers[i].phone)<<"\n";
                file<<quoted(borrowers[i].address)<<"\n";
                file<<quoted(borrowers[i].occupation)<<"\n";
                file<<quoted(borrowers[i].group)<<"\n";
                file<<borrowers[i].active<<"\n";
            }
            file<<loans.size()<<"\n";
            for(size_t i=0;i<loans.size();i++){
                file<<loans[i].loanid<<"\n";
                file<<loans[i].borrowerid<<"\n";
                file<<loans[i].amount<<"\n";
                file<<quoted(loans[i].purpose)<<"\n";
                file<<loans[i].tenure<<"\n";
                file<<loans[i].interest<<"\n";
                file<<quoted(loans[i].status)<<"\n";
                file<<quoted(loans[i].applicationdate)<<"\n";
                file<<quoted(loans[i].interestmethod)<<"\n";
                file<<quoted(loans[i].reviewremarks)<<"\n";
                file<<loans[i].approval_limit<<"\n";
            }
            file<<instalments.size()<<"\n";
            for(size_t i=0;i<instalments.size();i++){
                file<<instalments[i].loanid<<"\n";
                file<<instalments[i].instalmentno<<"\n";
                file<<quoted(instalments[i].duedate)<<"\n";
                file<<instalments[i].principal<<"\n";
                file<<instalments[i].interest<<"\n";
                file<<instalments[i].dueamount<<"\n";
                file<<instalments[i].openingbalance<<"\n";
                file<<instalments[i].closingbalance<<"\n";
                file<<instalments[i].paid<<"\n";
            }
            file<<receipts.size()<<"\n";
            for(size_t i=0;i<receipts.size();i++){
                file<<receipts[i].receiptno<<"\n";
                file<<receipts[i].loanid<<"\n";
                file<<quoted(receipts[i].paymentdate)<<"\n";
                file<<receipts[i].amount<<"\n";
            }
            if(!file)
                throw runtime_error("Error Writing Text File!");
            file.close();
            cout<<"\nAll Records Saved Successfully!";
        }
        catch(exception &e){
            cout<<"\nFile Error : "<<e.what();
        }
    }

    // Load text file
    void loadtext(){
        try{
            ifstream file("microfinance.txt");
            if(!file)
                throw runtime_error("Text File Not Found!");
            vector<borrower> newborrowers;
            vector<loan> newloans;
            vector<instalment> newinstalments;
            vector<receipt> newreceipts;
            int count;
            file>>count;
            if(!file || count<0 || count>100000)
                throw runtime_error("Invalid Borrower Data!");
            for(int i=0;i<count;i++){
                borrower b;
                file>>b.id;
                file>>quoted(b.name);
                file>>quoted(b.phone);
                file>>quoted(b.address);
                file>>quoted(b.occupation);
                file>>quoted(b.group);
                file>>b.active;
                newborrowers.push_back(b);
            }
            file>>count;
            if(!file || count<0 || count>100000)
                throw runtime_error("Invalid Loan Data!");
            for(int i=0;i<count;i++){
                loan l;
                file>>l.loanid;
                file>>l.borrowerid;
                file>>l.amount;
                file>>quoted(l.purpose);
                file>>l.tenure;
                file>>l.interest;
                file>>quoted(l.status);
                file>>quoted(l.applicationdate);
                file>>quoted(l.interestmethod);
                file>>quoted(l.reviewremarks);
                file>>l.approval_limit;
                newloans.push_back(l);
            }
            file>>count;
            if(!file || count<0 || count>1000000)
                throw runtime_error("Invalid Schedule Data!");
            for(int i=0;i<count;i++){
                instalment ins;
                file>>ins.loanid;
                file>>ins.instalmentno;
                file>>quoted(ins.duedate);
                file>>ins.principal;
                file>>ins.interest;
                file>>ins.dueamount;
                file>>ins.openingbalance;
                file>>ins.closingbalance;
                file>>ins.paid;
                newinstalments.push_back(ins);
            }
            file>>count;
            if(!file || count<0 || count>1000000)
                throw runtime_error("Invalid Receipt Data!");
            for(int i=0;i<count;i++){
                receipt r;
                file>>r.receiptno;
                file>>r.loanid;
                file>>quoted(r.paymentdate);
                file>>r.amount;
                newreceipts.push_back(r);
            }
            if(!file)
                throw runtime_error("Error Reading Text File!");
            borrowers=newborrowers;
            loans=newloans;
            instalments=newinstalments;
            receipts=newreceipts;
            cout<<"\nAll Records Loaded Successfully!";
        }
        catch(exception &e){
            cout<<"\nFile Error : "<<e.what();
        }
    }

    // ======================================
    // 2.6 BINARY FILE PERSISTENCE
    // ======================================
    void savebinary(){
        try{
            ofstream file("microfinance.dat",ios::binary);
            if(!file)
                throw runtime_error("Unable to Open Binary File!");
            uint32_t count;

            // Borrowers
            count=borrowers.size();
            writevalue(file,count);
            for(size_t i=0;i<borrowers.size();i++){
                writevalue(file,borrowers[i].id);
                writestring(file,borrowers[i].name);
                writestring(file,borrowers[i].phone);
                writestring(file,borrowers[i].address);
                writestring(file,borrowers[i].occupation);
                writestring(file,borrowers[i].group);
                writevalue(file,borrowers[i].active);
            }

            // Loans
            count=loans.size();
            writevalue(file,count);
            for(size_t i=0;i<loans.size();i++){
                writevalue(file,loans[i].loanid);
                writevalue(file,loans[i].borrowerid);
                writevalue(file,loans[i].amount);
                writestring(file,loans[i].purpose);
                writevalue(file,loans[i].tenure);
                writevalue(file,loans[i].interest);
                writestring(file,loans[i].status);
                writestring(file,loans[i].applicationdate);
                writestring(file,loans[i].interestmethod);
                writestring(file,loans[i].reviewremarks);
                writevalue(file,loans[i].approval_limit);
            }

            // Instalments
            count=instalments.size();
            writevalue(file,count);
            for(size_t i=0;i<instalments.size();i++){
                writevalue(file,instalments[i].loanid);
                writevalue(file,instalments[i].instalmentno);
                writestring(file,instalments[i].duedate);
                writevalue(file,instalments[i].principal);
                writevalue(file,instalments[i].interest);
                writevalue(file,instalments[i].dueamount);
                writevalue(file,instalments[i].openingbalance);
                writevalue(file,instalments[i].closingbalance);
                writevalue(file,instalments[i].paid);
            }

            // Receipts
            count=receipts.size();
            writevalue(file,count);
            for(size_t i=0;i<receipts.size();i++){
                writevalue(file,receipts[i].receiptno);
                writevalue(file,receipts[i].loanid);
                writestring(file,receipts[i].paymentdate);
                writevalue(file,receipts[i].amount);
            }
            if(!file)
                throw runtime_error("Binary Writing Failed!");
            file.close();
            cout<<"\nBinary Records Saved Successfully!";
        }
        catch(exception &e){
            cout<<"\nBinary File Error : "<<e.what();
        }
    }

    // Load binary file
    void loadbinary(){
        try{
            ifstream file("microfinance.dat",ios::binary);
            if(!file)
                throw runtime_error("Binary File Not Found!");
            vector<borrower> newborrowers;
            vector<loan> newloans;
            vector<instalment> newinstalments;
            vector<receipt> newreceipts;
            uint32_t count;

            // Borrowers
            readvalue(file,count);
            if(!file || count>100000)
                throw runtime_error("Invalid Binary Borrower Data!");
            for(uint32_t i=0;i<count;i++){
                borrower b;
                readvalue(file,b.id);
                readstring(file,b.name);
                readstring(file,b.phone);
                readstring(file,b.address);
                readstring(file,b.occupation);
                readstring(file,b.group);
                readvalue(file,b.active);
                newborrowers.push_back(b);
            }

            // Loans
            readvalue(file,count);
            if(!file || count>100000)
                throw runtime_error("Invalid Binary Loan Data!");
            for(uint32_t i=0;i<count;i++){
                loan l;
                readvalue(file,l.loanid);
                readvalue(file,l.borrowerid);
                readvalue(file,l.amount);
                readstring(file,l.purpose);
                readvalue(file,l.tenure);
                readvalue(file,l.interest);
                readstring(file,l.status);
                readstring(file,l.applicationdate);
                readstring(file,l.interestmethod);
                readstring(file,l.reviewremarks);
                readvalue(file,l.approval_limit);
                newloans.push_back(l);
            }

            // Instalments
            readvalue(file,count);
            if(!file || count>1000000)
                throw runtime_error("Invalid Binary Schedule Data!");
            for(uint32_t i=0;i<count;i++){
                instalment ins;
                readvalue(file,ins.loanid);
                readvalue(file,ins.instalmentno);
                readstring(file,ins.duedate);
                readvalue(file,ins.principal);
                readvalue(file,ins.interest);
                readvalue(file,ins.dueamount);
                readvalue(file,ins.openingbalance);
                readvalue(file,ins.closingbalance);
                readvalue(file,ins.paid);
                newinstalments.push_back(ins);
            }

            // Receipts
            readvalue(file,count);
            if(!file || count>1000000)
                throw runtime_error("Invalid Binary Receipt Data!");
            for(uint32_t i=0;i<count;i++){
                receipt r;
                readvalue(file,r.receiptno);
                readvalue(file,r.loanid);
                readstring(file,r.paymentdate);
                readvalue(file,r.amount);
                newreceipts.push_back(r);
            }
            if(!file)
                throw runtime_error("Binary Reading Failed!");
            borrowers=newborrowers;
            loans=newloans;
            instalments=newinstalments;
            receipts=newreceipts;
            cout<<"\nBinary Records Loaded Successfully!";
        }
        catch(exception &e){
            cout<<"\nBinary File Error : "<<e.what();
        }
    }

    // ======================================
    // LOAN MANAGER MENU
    // ======================================
    void reportmenu(){
        int choice;
        do{
            cout<<"\n\n--------- REPORTS ---------";
            cout<<"\n1.Borrower-wise Loan History";
            cout<<"\n2.Due and Overdue Instalments";
            cout<<"\n3.Collection Summary";
            cout<<"\n4.Outstanding Portfolio";
            cout<<"\n5.Loan Status Report";
            cout<<"\n6.Filter Loans by Date";
            cout<<"\n7.Sort Loans by Amount";
            cout<<"\n0.Back";
            cout<<"\nEnter Choice : ";
            if(!(cin>>choice)){
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(),'\n');
                cout<<"\nInvalid Menu Input!";
                continue;
            }
            switch(choice){
                case 1:
                    borrowerloanhistory();
                    break;
                case 2:
                    overdueReport();
                    break;
                case 3:
                    collectionreport();
                    break;
                case 4:
                    outstandingreport();
                    break;
                case 5:
                    loanstatusreport();
                    break;
                case 6:
                    filterloansbydate();
                    break;
                case 7:
                    sortloans();
                    break;
                case 0:
                    break;
                default:
                    cout<<"\nInvalid Choice!";
            }
        }while(choice!=0);
    }

    void filemenu(){
        int choice;
        do{
            cout<<"\n\n--------- FILE HANDLING ---------";
            cout<<"\n1.Save Text File";
            cout<<"\n2.Load Text File";
            cout<<"\n3.Save Binary File";
            cout<<"\n4.Load Binary File";
            cout<<"\n0.Back";
            cout<<"\nEnter Choice : ";
            if(!(cin>>choice)){
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(),'\n');
                cout<<"\nInvalid Menu Input!";
                continue;
            }
            switch(choice){
                case 1:
                    savetext();
                    break;
                case 2:
                    loadtext();
                    break;
                case 3:
                    savebinary();
                    break;
                case 4:
                    loadbinary();
                    break;
                case 0:
                    break;
                default:
                    cout<<"\nInvalid Choice!";
            }
        }while(choice!=0);
    }
};

// ==========================================
// MAIN FUNCTION
// ==========================================
int main(){
    int choice;
    loanmamager manager;
    do{
        cout<<"\n\n";
        cout<<"========================================";
        cout<<"\n      MICROFINANCE LOAN MANAGEMENT";
        cout<<"\n========================================";
        cout<<"\n\n--------- BORROWER MANAGEMENT ---------";
        cout<<"\n1.Register Borrower";
        cout<<"\n2.Search Borrower";
        cout<<"\n3.Update Borrower";
        cout<<"\n4.Change Borrower Status";

        cout<<"\n\n--------- LOAN MANAGEMENT ---------";
        cout<<"\n5.Apply Loan";
        cout<<"\n6.Review Loan";
        cout<<"\n7.Disburse Loan";
        cout<<"\n8.Generate Repayment Schedule";
        cout<<"\n9.Display Repayment Schedule";
        cout<<"\n10.Collect Repayment";
        cout<<"\n11.Display All Loans";
        cout<<"\n12.Display Receipts";
        cout<<"\n13.Cancel Loan";

        cout<<"\n\n--------- OTHER OPTIONS ---------";
        cout<<"\n14.Reports";
        cout<<"\n15.File Handling";
        cout<<"\n0.Exit";

        cout<<"\n\nEnter Your Choice : ";
        if(!(cin>>choice)){
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(),'\n');
            cout<<"\nInvalid Menu Input!";
            continue;
        }
        switch(choice){
            case 1:
                manager.addborrower();
                break;
            case 2:
                manager.searchborrower();
                break;
            case 3:
                manager.updateborrowerdetails();
                break;
            case 4:
                manager.changeborrowerstatus();
                break;
            case 5:
                manager.applyloan();
                break;
            case 6:
                manager.reviewloan();
                break;
            case 7:
                manager.disburseloan();
                break;
            case 8:
                manager.generateschedule();
                break;
            case 9:
                manager.displayschedule();
                break;
            case 10:
                manager.collectrepayment();
                break;
            case 11:
                manager.displayallloans();
                break;
            case 12:
                manager.displayreceipts();
                break;
            case 13:
                manager.cancellloan();
                break;
            case 14:
                manager.reportmenu();
                break;
            case 15:
                manager.filemenu();
                break;
            case 0:
                cout<<"\nExiting Application...";
                break;
            default:
                cout<<"\nInvalid Choice!";
        }
    }while(choice!=0);
    return 0;
}
