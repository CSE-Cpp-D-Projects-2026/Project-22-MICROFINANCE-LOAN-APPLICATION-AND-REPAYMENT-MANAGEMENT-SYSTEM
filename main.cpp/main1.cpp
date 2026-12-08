#include <iostream>
#include <string>
#include <iomanip>
#include <vector>
using namespace std;

    class borrower{
        public:
        int id;
        string name,phone,address,occupation,group;
        bool active;

            borrower(){
            id = 0;
            active = true;
        }

        void getborrowerdetails(){
            cout<<"\nEnter Borrower ID : ";
            cin>>id;
            cin.ignore();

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

            active = true;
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
            cout<<"\nStatus : Inactive ";
        
        }

        void updateborrower(){
            cin.ignore();

            cout<<"\nEnter New name : ";
            getline(cin,name);

            cout<<"\nEnter new phone : ";
            getline(cin,phone);

            cout<<"\nEnter New Address : ";
            getline(cin,address);

            cout<<"\nEnter Occupation : ";
            getline(cin,occupation);

            cout<<"\nEnter New group : ";
            getline(cin,group);
        }

        void changeborrowerstatus(){
            int choice;

            cout<<"\n1.Active \n2.Inactive";
            cout<<"\nEnter choice : ";
            cin>>choice;

            if(choice==1)
            active = true;
            else if(choice==2)
            active = false;
            else
            cout<<"Invalid choice";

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
            string application;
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
                cout<<"Loan ID : "<<loanid;
                cout<<"\nBorrower ID : "<<borrowerid;
                cout<<"\nLoan Amount : "<<amount;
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
    class instalement{
        public:
            int loanid;
            int instalmentno;

            string duedate;
            double principal;
            string dueamount;
            double openingbalance;
            double closingbalance;
            double paid;
            instalment(){
                loanid=0;
                instalment=0;
                principal=0;
                interest=0;
                dueamount=0;
                openingbalance=0;
                closingbalance=0;
                paid=0;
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
void validatedate(strimg date){
    if(date.length()!=10||date[2]!='/'||date[5]!='/')
{
    throw rutime_error("Invalid Date Format!);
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
template<classT>
    void writevalue(ofstream &file,T value){
            file.write(reinterpret_cast<const char*>(&value),sizeof(T));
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
    file.read(&value[0],size);
}
    class loanmamager{
        private:
        vector<borrower>borrowers;
        vector<loan>loans;
        vector<instalment> instalments;
        vector<receipt> receipts;
void validateborrowerid(int id){

        if(id<=0)
            throw runtime_error("Borrower ID Must Be Positive!");
        for(int i=0;i<borrowers.size();i++){
            if(borrowers[i].id==id)
                throw runtime_error("Borrower ID Already Exists!");
        }
    }
void validateloanid(int id){
        if(id<=0)
            throw runtime_error("Loan ID Must Be Positive!");
        for(int i=0;i<loans.size();i++){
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
        for(int i=0;i<borrowers.size();i++){
            if(borrowers[i].id==id && borrowers[i].active)
                return i;
        }
        return -1;
    }
 int findloan(int id){
        for(int i=0;i<loans.size();i++){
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
        for(int i=0;i<instalments.size();i++){
            if(instalments[i].loanid==id){
                balance+=instalments[i].dueamount-
                         instalments[i].paid;
            }
        }
        return balance;
    }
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
        for(int i=0;i<borrowers.size();i++){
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
        for(int i=0;i<borrowers.size();i++){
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
 void changeborrowerstatus(){
        int status_id;
        cout<<"\nEnter Borrower ID : ";
        cin>>status_id;
        for(int i=0;i<borrowers.size();i++){
            if(borrowers[i].id==status_id){
                borrowers[i].changeborrowerstatus();
                return;
            }
        }
        cout<<"\nBorrower Not Found!";
    }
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
 void disburse loan_dummy();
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
            changeloanstatus(index,"Disbursed");
            cout<<"\nLoan Disbursed Successfully!";
            generateschedule_internal(index);
        }
        catch(exception &e){
            cout<<"\nError : "<<e.what();
        }
    }


        void addborrower(){
            borrower b;
            b.getborrowerdetails();

            for(int i=0;i<borrowers.size();i++){
                if(borrowers[i].id==b.id){
                    cout<<"\nBorrower ID already exists!";
                    return;
                }
            }
            
            borrowers.push_back(b);
            cout<<"\nBorrower Registered Successfully";
        }

        void searchborrower(){
            int search_id;

            cout<<"\nEnter Borrower ID to search : ";
            cin>>search_id;

            for(int i=0;i<borrowers.size();i++){
                if(borrowers[i].id==search_id){
                    cout<<"\nBorrower Found!";
                    borrowers[i].displayborrower();
                    return;
                
                }
            }

            cout<<"\nBorrower not found!";
        }

        void updateborrowerdetails(){
            int update_id;
            
            cout<<"enter Borrower ID to update : ";
            cin>>update_id;

            for(int i=0;i<borrowers.size();i++){
                if(borrowers[i].id==update_id){
                    cout<<"\nBorrower Found";
                    borrowers[i].updateborrower();
                    cout<<"\nBorrower updated Successfully";
                    return;

                }
            }

            cout<<"\nBorrower Not Found";
        }

        void changeborrowerstatus(){
            int status_id;

            cout<<"\nEnter Borrower ID : ";
            cin>>status_id;

            for(int i = 0;i<borrowers.size();i++){
                if(borrowers[i].id==status_id){
                    borrowers[i].changeborrowerstatus();
                    cout<<"\nStatus Updated!";
                    return;
                }
            }
        
            cout<<"\nBorrower Not Found";

        }

    };


    int main(){
    int choice;
    loanmamager manager;

    do{
        cout<<"\n---------Microfinance Loan Managemeny---------\n";
        cout<<"1.Regidter Borrower\n";
        cout<<"2.Search Borrower\n";
        cout<<"3.Update Borrower\n";
        cout<<"4.Change Borrower status\n";
        cout<<"5.Apply Loan\n";
        cout<<"6.Review Loan\n";
        cout<<"0.Exist\n";

        cout<<"\nEnter your choice : ";
        cin >> choice;

        switch(choice)
        {
        case 1:
        manager.addborrower();
        break;

        case 0:
        cout << "\nExiting...";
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



        default:
        cout << "\nInvalid Choice!";
        }

    
        }while(choice!=0);
    
        return 0;
}
