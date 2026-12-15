#include <iostream>
#include <string>
#include <iomanip>
#include <sstream>
using namespace std;

class DonorNode{
public:
    int ID;
    string name;
    string bloodGroup;
    string city;
    DonorNode* next;

    DonorNode(int id, string n, string bg, string c){
        ID= id;
        name= n;
        bloodGroup= bg;
        city= c;
        next= NULL;
    }
};

class DonorList{
public:
    DonorNode* head;
    int totalDonors;

    DonorList(){
        head= NULL;
        totalDonors= 0;
    }

    void addDonor(int id, string name, string bloodGroup, string city){
        DonorNode* newDonor= new DonorNode(id, name, bloodGroup, city);

        if(head==NULL){
            head= newDonor;
        } else{
            DonorNode* temp= head;
            while(temp->next!= NULL){
                temp= temp->next;
            }
            temp->next= newDonor;
        }
        totalDonors++;
        cout<<"\nDonor '"<<name<<"' added successfully!\n";
    }

    void removeDonor(int id){
        if(head==NULL){
            cout<<"\nDonor list is empty!\n";
            return;
        }

        if(head->ID==id){
            DonorNode* temp= head;
            head= head->next;
            cout<<"\nDonor '"<<temp->name<<"' removed successfully!\n";
            delete temp;
            totalDonors--;
            return;
        }

        DonorNode* prev= head;
        DonorNode* curr= head->next;

        while(curr!=NULL){
            if(curr->ID==id){
                prev->next= curr->next;
                cout<<"\nDonor '"<<curr->name<<"' removed successfully!\n";
                delete curr;
                totalDonors--;
                return;
            }
            prev= curr;
            curr= curr->next;
        }

        cout<<"\nDonor with ID "<<id<<" not found!\n";
    }

    void displayAll(){
        if (head==NULL){
            cout<<"\nNo donors registered yet.\n";
            return;
        }

        cout<<"\n========== ALL DONORS ==========\n";
        cout<<left<<setw(6)<<"ID"<<setw(25)<<"Name"<<setw(15)<<"Blood Group"<<"City\n";
        cout<<"----------------------------------------------------\n";

        DonorNode* temp= head;
        while(temp!=NULL) {
            cout<<left<<setw(6)<<temp->ID<<setw(25)<<temp->name<<setw(15)<<temp->bloodGroup<<temp->city<<"\n";
            temp= temp->next;
        }
        cout<<"Total Donors: "<<totalDonors<<endl;
    }

    void searchByBloodGroup(string bg){
        cout<<endl<<"Donors with Blood Group: "<<bg<<"\n";
        DonorNode* temp= head;
        bool found= false;

        while(temp!=NULL){
            if(temp->bloodGroup==bg){
                cout<<"ID: "<<temp->ID<<" | Name: "<<temp->name<<" | City: "<<temp->city<<endl;
                found= true;
            }
            temp= temp->next;
        }

        if(!found)
            cout<<"No donors found with blood group "<<bg<<endl;
    }
};

class Request{
public:
    int requestId;
    string patientName;
    string bloodGroup;
    string hospital;
    Request* next;

    Request(int id, string pName, string bg, string hosp){
        requestId= id;
        patientName= pName;
        bloodGroup= bg;
        hospital= hosp;
        next= NULL;
    }
};

class RequestQueue{
public:
    Request* front;
    Request* rear;
    int size;

    RequestQueue(){
        front= NULL;
        rear= NULL;
        size= 0;
    }

    void addRequest(int reqId, string patientName, string bloodGroup, string hospital){
        Request* newReq = new Request(reqId, patientName, bloodGroup, hospital);

        if (rear==NULL){
            front=rear=newReq;
        } else{
            rear->next= newReq;
            rear= newReq;
        }
        size++;
        cout<<"\nRequest added for patient '"<<patientName<<"' "<<endl;
    }

    void processNextRequest(){
        if(front==NULL){
            cout<<"\nNo pending requests!"<<endl;
            return;
        }

        Request* temp= front;
        cout<<"\n[Processing Next Request]"<<endl;
        cout<<"Patient  : "<<temp->patientName<<endl;
        cout<<"Blood    : " <<temp->bloodGroup<<endl;
        cout<<"Hospital : " <<temp->hospital<<endl;

        front= front->next;
        if(front==NULL)
            rear= NULL;

        delete temp;
        size--;
    }

    void displayRequests(){
        if(front==NULL){
            cout<<"\nNo pending requests."<<endl;
            return;
        }

        cout<<"\n======= PENDING BLOOD REQUESTS ======="<<endl;
        cout<<left<<setw(8)<<"ReqID"<<setw(25)<<"Patient"<<setw(15)<<"Blood"<<"Hospital"<<endl;
        cout<<"----------------------------------------------------"<<endl;

        Request* temp= front;
        while(temp!=NULL){
            cout<<left<<setw(8)<<temp->requestId<<setw(25)<<temp->patientName<<setw(15)<<temp->bloodGroup<<temp->hospital<<endl;
            temp= temp->next;
        }
        cout<<"Total Pending: "<<size<<endl;
    }
};

class BloodBank{
public:
    string bloodGroups[8];
    int units[8];
    int count;

    BloodBank(){
        string groups[]= {"A+", "A-", "B+", "B-", "O+", "O-", "AB+", "AB-"};
        for(int i=0; i<8; i++) {
            bloodGroups[i]= groups[i];
            units[i]= 0;
        }
        count= 8;
    }

    int findGroup(string bg){
        for (int i=0; i<count; i++){
            if(bloodGroups[i]==bg)
                return i;
        }
        return -1;
    }

    void setStock(string bg, int amount){

        int idx= findGroup(bg);
        if(idx==-1){
        cout<<"\nBlood group not found!\n";
        return;
        }

        units[idx]= amount;
    }

    int getStock(string bg){
        int idx= findGroup(bg);
        if (idx==-1) return -1;
        return units[idx];
    }

    void updateStock(string bg, int change){

        int idx= findGroup(bg);
        if (idx==-1){
        cout<<"\nBlood group not found!"<<endl;
        return;
        }

        units[idx]+= change;

        if(units[idx] < 0){
        units[idx] = 0;
        }

        cout<<endl<<"Stock updated! "<<bg<<" now has " <<units[idx]<<" units."<<endl;
    }

    void displayStock(){
        cout<<"\n======= BLOOD BANK STOCK =======\n";
        cout<<"Blood Group\tUnits Available\n";
        cout<<"--------------------------------\n";
        for(int i=0; i<count; i++)
            cout<<bloodGroups[i]<<"\t\t"<<units[i]<<" units"<<endl;
    }
};

class CompatibilityGraph{
public:
    string groups[8];
    bool compatible[8][8];

    CompatibilityGraph(){
        string bg[]= {"O-", "O+", "A-", "A+", "B-", "B+", "AB-", "AB+"};
        for(int i=0; i<8; i++){
            groups[i]= bg[i];
            for(int j=0; j<8; j++)
                compatible[i][j]= false;
        }
        buildCompatibility();
    }

    int getIndex(string bg){

        for(int i=0; i<8; i++)

            if(groups[i]==bg){
            return i;
            }

        return -1;
    }

    void setCompatible(string donor, string receiver){

        int d= getIndex(donor);
        int r= getIndex(receiver);

        if (d!=-1 && r!=-1){
        compatible[d][r]= true;
        }
    }

    void buildCompatibility(){
        setCompatible("O-", "O-");  setCompatible("O-", "O+");
        setCompatible("O-", "A-");  setCompatible("O-", "A+");
        setCompatible("O-", "B-");  setCompatible("O-", "B+");
        setCompatible("O-", "AB-"); setCompatible("O-", "AB+");

        setCompatible("O+", "O+");  setCompatible("O+", "A+");
        setCompatible("O+", "B+");  setCompatible("O+", "AB+");

        setCompatible("A-", "A-");  setCompatible("A-", "A+");
        setCompatible("A-", "AB-"); setCompatible("A-", "AB+");

        setCompatible("A+", "A+");  setCompatible("A+", "AB+");

        setCompatible("B-", "B-");  setCompatible("B-", "B+");
        setCompatible("B-", "AB-"); setCompatible("B-", "AB+");

        setCompatible("B+", "B+");  setCompatible("B+", "AB+");

        setCompatible("AB-", "AB-"); setCompatible("AB-", "AB+");

        setCompatible("AB+", "AB+");
    }

    void whoCanReceiveFrom(string donorBG){
    int d= getIndex(donorBG);

    if(d==-1){
        cout<<"\nInvalid blood group!"<<endl;
        return;
    }

    cout<<endl<<"["<< donorBG << "] can donate to: ";
    for(int j=0; j<8; j++){
        if(compatible[d][j]){
            cout<<groups[j]<< " ";
        }
    }
    cout<<endl;
    }

    void whoCanDonateTo(string receiverBG){
    int r= getIndex(receiverBG);

    if(r==-1){
        cout<<"\nInvalid blood group!\n";
        return;
    }

    cout<<endl<<"["<<receiverBG<<"] can receive from: ";
    for(int i=0; i<8; i++) {
        if(compatible[i][r]){
            cout<<groups[i]<<" ";
        }
    }
    cout<<endl;
    }

    void displayFullCompatibility(){
    cout<<"\n======= BLOOD GROUP COMPATIBILITY =======\n";

    for(int i=0; i<8; i++){
        cout<<groups[i]<<" --> ";

        for(int j=0; j<8; j++){
            if(compatible[i][j]){
            cout<<groups[j]<<" ";
            }
        }
        cout<<endl;
    }
}
};


// Every input is read as a complete line, including spaces in names.
bool readText(const string& prompt, string& value){
    while(true){
        cout << prompt << flush;
        if(!getline(cin, value)){
            cout << "\nInput stream closed. Run again to continue testing.\n";
            return false;
        }
        size_t first = value.find_first_not_of(" \t\r");
        if(first != string::npos){
            size_t last = value.find_last_not_of(" \t\r");
            value = value.substr(first, last - first + 1);
            return true;
        }
        cout << "Please enter a value.\n";
    }
}

// Parse numbers separately so a bad input cannot put cin into a failed state.
bool readNumber(const string& prompt, int& value){
    string line;
    while(readText(prompt, line)){
        istringstream input(line);
        int number = 0;
        char extra;
        if((input >> number) && !(input >> extra)){
            value = number;
            return true;
        }
        cout << "Invalid number. Please enter a whole number.\n";
    }
    return false;
}

int main(){

    DonorList donorList;
    RequestQueue requestQueue;
    BloodBank bloodBank;
    CompatibilityGraph compatGraph;

    bloodBank.setStock("A+", 50);
    bloodBank.setStock("A-", 20);
    bloodBank.setStock("B+", 45);
    bloodBank.setStock("B-", 15);
    bloodBank.setStock("O+", 60);
    bloodBank.setStock("O-", 25);
    bloodBank.setStock("AB+", 30);
    bloodBank.setStock("AB-", 10);

    donorList.addDonor(1,  "Alisha Qureshi",  "A-",  "Lahore");
    donorList.addDonor(2,  "Moin Shah",       "AB+", "Lahore");
    donorList.addDonor(3,  "Dawood Salman",   "B+",  "Lahore");
    donorList.addDonor(4,  "Wajiha Hamid",    "B+",  "Multan");
    donorList.addDonor(5,  "Mahnoor Rasheed", "AB+", "Rawalpindi");
    donorList.addDonor(6,  "Aima Amir",       "A+",  "Lahore");
    donorList.addDonor(7,  "Khanghar Singh",  "A-",  "Tharparkar");
    donorList.addDonor(8,  "Abdul Mateen",    "B+",  "Burewala");
    donorList.addDonor(9,  "Ayan Zeeshan",    "A+",  "Lahore");
    donorList.addDonor(10, "Shah Hussain",    "AB+", "Pakpattan");

    int choice = -1;

    do{
        cout<<endl<<endl;
        cout<<"============================================\n";
        cout<<"     BLOOD DONATION MANAGEMENT SYSTEM      \n";
        cout<<"============================================\n";
        cout<<" --- DONOR MANAGEMENT (Linked List) ---\n";
        cout<<"  1. Add Donor\n";
        cout<<"  2. Remove Donor\n";
        cout<<"  3. View All Donors\n";
        cout<<"  4. Search Donors by Blood Group\n";
        cout<<endl<<" --- BLOOD REQUESTS (Queue) ---\n";
        cout<<"  5. Add Blood Request\n";
        cout<<"  6. Process Next Request\n";
        cout<<"  7. View All Pending Requests\n";
        cout<<endl<<" --- BLOOD BANK STOCK (Array) ---\n";
        cout<<"  8. View Blood Stock\n";
        cout<<"  9. Update Blood Stock\n";
        cout<<" 10. Check Specific Blood Group Stock\n";
        cout<<endl<<" --- COMPATIBILITY (Graph) ---\n";
        cout<<" 11. Who Can [Blood Group] Donate To?\n";
        cout<<" 12. Who Can Donate To [Blood Group]?\n";
        cout<<" 13. Show Full Compatibility Chart\n";
        cout<<endl<<"  0. Exit\n";
        cout<<"============================================\n";
        if(!readNumber("Enter choice: ", choice)) return 0;

        if(choice==1){

            int id;
            string name, bg, city;

            if(!readNumber("Enter Donor ID: ", id)) return 0;

            if(!readText("Enter Name: ", name)) return 0;

            if(!readText("Enter Blood Group (e.g. A+, O-, AB+): ", bg)) return 0;

            if(!readText("Enter City: ", city)) return 0;

            donorList.addDonor(id, name, bg, city);

        } else if(choice==2){

            int id;

            if(!readNumber("Enter Donor ID to remove: ", id)) return 0;

            donorList.removeDonor(id);

        } else if(choice==3){
            donorList.displayAll();

        } else if(choice==4){

            string bg;

            if(!readText("Enter Blood Group to search: ", bg)) return 0;

            donorList.searchByBloodGroup(bg);

        } else if(choice==5){

            int reqId;
            string patientName, bg, hospital;

            if(!readNumber("Enter Request ID: ", reqId)) return 0;

            if(!readText("Enter Patient Name: ", patientName)) return 0;

            if(!readText("Enter Blood Group Needed: ", bg)) return 0;

            if(!readText("Enter Hospital: ", hospital)) return 0;

            requestQueue.addRequest(reqId, patientName, bg, hospital);

        } else if(choice==6){
            requestQueue.processNextRequest();

        } else if(choice==7){
            requestQueue.displayRequests();

        } else if(choice==8){
            bloodBank.displayStock();

        } else if(choice==9){

            string bg;
            int change;

            if(!readText("Enter Blood Group: ", bg)) return 0;

            if(!readNumber("Enter units to add (+) or remove (-): ", change)) return 0;

            bloodBank.updateStock(bg, change);

        } else if(choice==10){

            string bg;

            if(!readText("Enter Blood Group: ", bg)) return 0;

            int u= bloodBank.getStock(bg);

            if(u==-1){
                cout<<"\nBlood group not found!\n";
            } else {
                cout<<"\n"<<bg<<" has "<<u<<" units available"<<endl;
            }

        } else if(choice==11){

            string bg;

            if(!readText("Enter Blood Group: ", bg)) return 0;

            compatGraph.whoCanReceiveFrom(bg);

        } else if(choice==12){

            string bg;

            if(!readText("Enter Blood Group: ", bg)) return 0;

            compatGraph.whoCanDonateTo(bg);

        } else if(choice==13){
            compatGraph.displayFullCompatibility();

        } else if(choice==0){
            cout<<"\nGoodbye! Stay healthy."<<endl;

        } else {
            cout<<"\nInvalid choice. Please try again."<<endl;
        }

    } while(choice!=0);

    return 0;
}
