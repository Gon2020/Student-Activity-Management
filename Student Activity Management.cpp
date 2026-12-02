#include <iostream>
#include <string>
using namespace std;

class Club{
public:
    int id;
    string name;
    string activity;
    string supervisor;
    Club *next;

    Club(){
        id=0;
        name= "";
        activity= "";
        supervisor= "";
        next= NULL;}

    void show(){
        cout<<"ID: "<<id<<" | Name: "<<name<<" | Activity: "<<activity<<" | Supervisor: "<<supervisor<<endl;}
};

class Member{
public:
    int recordId;
    string studentName;
    string studentNumber;
    int clubId;
    int year;
    string joinDate;
    Member *next;

    Member(){
        recordId= 0;
        studentName= "";
        studentNumber= "";
        clubId= 0;
        year= 0;
        joinDate= "";
        next= NULL;}

    void show(){
        cout <<"Record: "<<recordId<<" | Student: "<<studentName
             <<" | Number: "<<studentNumber<<" | Club: "<<clubId
             <<" | Year: "<<year<<" | Date: "<<joinDate<<endl;}
};


class MemberList{
public:
    Member *head;

    MemberList(){head = NULL;}

    bool isEmpty(){return head == NULL;}

    Member *searchById(int rid){
        Member *temp = head;
        while(temp != NULL){
            if(temp->recordId == rid) return temp;
            temp = temp->next;
        }
        return NULL;
    }

    Member *searchByNumber(string sn){
        Member *temp = head;
        while(temp != NULL){
            if(temp->studentNumber == sn) return temp;
            temp = temp->next;
        }
        return NULL;
    }


    void insertatbeginning(int rid, string name, string sn, int clubId, int year, string date){

        Member *newnode = new Member();
        newnode->recordId = rid;
        newnode->studentName = name;
        newnode->studentNumber = sn;
        newnode->clubId = clubId;
        newnode->year = year;
        newnode->joinDate = date;

        newnode->next = head;
        head = newnode;}

    void display(){
        if(isEmpty()){cout<<"Empty"<<endl; return; }
        Member *temp = head;
        while(temp != NULL){
            temp->show();
            temp = temp->next;}}

    bool update(int rid, string name, string sn, int year, string date){
        Member *temp = searchById(rid);
        if(temp == NULL) return false;
        temp->studentName = name;
        temp->studentNumber = sn;
        temp->year = year;
        temp->joinDate = date;
        return true;}

    void deleteitem(int rid){
        Member *temp1 = head;
        Member *temp2 = NULL;

        if(head->recordId == rid){
            head = head->next;
            delete temp1;}

        else{
            while(temp1->recordId != rid){
                temp2 = temp1;
                temp1 = temp1->next;
            }
            temp2->next = temp1->next;
            delete temp1;
        }
    }
};



class ClubList{
public:
    Club *head;

    ClubList(){head = NULL;}

    bool isEmpty(){return head == NULL;}

    Club *search(int id){
        Club *temp = head;
        while(temp != NULL){
            if(temp->id == id) return temp;
            temp = temp->next;
        }
        return NULL;
    }

    bool hasMembers(int clubId, MemberList &members){
        Member *temp = members.head;
        while(temp != NULL){
            if(temp->clubId == clubId) return true;
            temp = temp->next;
        }
        return false;
    }

    void insertatend(int id, string name, string activity, string sup){
        Club *newnode = new Club();
        newnode->id = id;
        newnode->name = name;
        newnode->activity = activity;
        newnode->supervisor = sup;

        if(isEmpty())
            head = newnode;
        else{
            Club *temp1 = head;
            while (temp1->next != NULL) temp1 = temp1->next;
            temp1->next = newnode;
        }
    }

    void display(){
        if(isEmpty()){cout<<"Empty"<<endl; return;}
        Club *temp = head;
        while (temp != NULL){
            temp->show();
            temp = temp->next;
        }
    }

    bool update(int id, string name, string activity, string sup){
        Club *temp = search(id);
        if(temp == NULL) return false;
        temp->name = name;
        temp->activity = activity;
        temp->supervisor = sup;
        return true;}

    void deleteitem(int id){
        Club *temp1 = head;
        Club *temp2 = NULL;

        if(head->id == id){
            head = head->next;
            delete temp1;}

        else{
            while(temp1->id != id){
                temp2 = temp1;
                temp1 = temp1->next;
            }
            temp2->next = temp1->next;
            delete temp1;
        }
    }
};


int main(){

    ClubList clubs;
    MemberList members;
    int choice;

    do{
        cout<<"\n===== Student Activity Management ====="<<endl;
        cout<<"1.Add club"<<endl;
        cout<<"2.Display clubs"<<endl;
        cout<<"3.Search club by ID"<<endl;
        cout<<"4.Update club"<<endl;
        cout<<"5.Delete club"<<endl;
        cout<<"6.Register student in club"<<endl;
        cout<<"7.Display membership records"<<endl;
        cout<<"8.Search record by record ID"<<endl;
        cout<<"9.Search record by student number"<<endl;
        cout<<"10.Update membership"<<endl;
        cout<<"11.Delete membership"<<endl;
        cout<<"0.Exit"<<endl;
        cout<<"Choice: ";
        cin>>choice;

        int id, year;
        string name, activity, sup, sn, date;

        if(choice == 1){
            cout<<"Club ID: "; 
            cin>> id;
            if(clubs.search(id) != NULL){cout<<"ID already exists"<<endl; continue;}
            cout<<"Name: "; 
            cin>>name;
            cout<<"Activity type: "; 
            cin>>activity;
            cout<<"Supervisor: "; 
            cin>>sup;
            clubs.insertatend(id, name, activity, sup);}

        else if (choice == 2){
            clubs.display();}

        else if (choice == 3){
            cout<<"Club ID: ";
             cin>>id;
            Club *c = clubs.search(id);
            if (c != NULL) c->show(); 
            else cout<<"Not found"<<endl;}

        else if (choice == 4){
            cout<<"Club ID: "; 
            cin>>id;
            if(clubs.search(id) == NULL){cout<<"Not found"<<endl; continue; }
            cout<<"New name: "; 
            cin>>name;
            cout<<"New activity type: "; 
            cin>>activity;
            cout<<"New supervisor: "; 
            cin>>sup;
            clubs.update(id, name, activity, sup);}

        else if (choice == 5){
            cout<<"Club ID: "; 
            cin>>id;
            if(clubs.search(id) == NULL) 
            cout<<"Not found"<<endl;
            else if(clubs.hasMembers(id, members)) 
            cout<<"Cannot delete: club has members"<<endl;
            else clubs.deleteitem(id);}

        else if(choice == 6){
            cout<<"Club ID: "; 
            cin>>id;
            
            if(clubs.search(id) == NULL){cout<<"Club not found"<<endl; continue; }
            int rid;
            cout<<"Record ID: "; 
            cin>>rid;

            if(members.searchById(rid) != NULL){cout<<"ID already exists"<<endl; continue; }
            cout<<"Student name: "; 
             cin>>name;
            cout<<"Student number: ";
             cin>>sn;
            cout<<"Academic year: "; 
             cin>>year;
            cout<<"Join date (YYYY-MM-DD): ";
             cin>>date;
            members.insertatbeginning(rid, name, sn, id, year, date);}

        else if(choice == 7){
            members.display();}

        else if(choice == 8){
            cout<<"Record ID: "; 
            cin>>id;
            Member *m = members.searchById(id);
            if(m != NULL) m->show(); 
            else cout<<"Not found"<<endl;}

        else if(choice == 9){
            cout<<"Student number: ";
             cin>>sn;
            Member *m = members.searchByNumber(sn);
            if(m != NULL) m->show(); 
            else cout<<"Not found"<<endl;}

        else if(choice == 10){
            cout<<"Record ID: "; 
            cin>>id;
            if (members.searchById(id) == NULL){cout<<"Not found"<<endl; continue; }
            cout<<"New student name: "; 
            cin>>name;
            cout<<"New student number: "; 
            cin>>sn;
            cout<<"New academic year: "; 
            cin>>year;
            cout<<"New join date: ";
             cin>>date;
            members.update(id, name, sn, year, date);}

        else if(choice == 11){
            cout<<"Record ID: ";
             cin>>id;
            if(members.searchById(id) == NULL)
             cout<<"Not found"<<endl;
            else members.deleteitem(id);}

    } while(choice != 0);

    return 0;
}