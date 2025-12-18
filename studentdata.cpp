#include<iostream>
#include<fstream>
#include<vector>
#include<string>
using namespace std;

class Student{
    public:
    int id;
    string name;
    int marks;
    Student(){}
     Student(int i,string n,int m)
     {
        this-> id=i;
        this-> name=n;
        this-> marks=m;
     }
};
class Database{
  private:
  vector<Student>students;
  string filename="students.txt";
  public:
  Database(){
  
    loadFromFile();
  }
  void loadFromFile(){
    ifstream fin(filename);
        if (!fin)return;

        Student s;
        while(fin>>s.id>>s.name>>s.marks){
            students.push_back(s);
        }
        fin.close();

    }
    void savetoFile(){
    ofstream fout(filename);
    
    for(auto &s : students){
        fout<<s.id<<" "<<s.name<<" "<<s.marks<<"\n";
    }
    fout.close();
}
void insertRecord(){
    int id,marks;
    string name;
    
    cout<<"enter student id";
    cin>>id;
    for(auto &s : students){
        if(s.id==id)
        {
            cout<<"the student id already exists \n";
            return;
        }
    }
    cout<<"enter name";
    cin>>name;
    cout<<"enter marks";
    cin>>marks;
    students.push_back(Student(id,name,marks));
    savetoFile();
    cout<<"Records inserted successfully";

}
void displayRecords()
{
    if(students.empty())
    {
        cout<<"no records found \n";
        return;
    }
    cout<<"\n id\tmarks\tname\n";
    cout<<"------------------------\n";
    for(auto &s : students){
        cout<<s.id<<"\t"<<s.marks<<"\t"<<s.name<<"\n";
    }
}
void searchRecord()
 {
    int id;
    cout<<"enter student id";
    cin>>id;
    for(auto &s : students){
        if(s.id==id){
        cout<<"\n record found";
        cout<<"ID: "<<s.id<<"\n";
        cout<<"NAME "<<s.name<<"\n";
        cout<<"Marks "<<s.marks<<"\n";
        return;
        }
    }
    cout<<"the record not found";
 }

 void updateRecord(){
    int id;
    cout<<"enter the student id to be updated";
    cin>>id;
    for(auto &s : students){
        if(s.id==id){
        cout<<"Enter the new name\n";
        cin>>s.name;
        cout<<"enter the new marks\n";
        cin>>s.marks;
        savetoFile();
        cout<<"record updated successfully";
        return;
    }
 }
 cout<<"record not found";
}
void deleteRecord()
{
    int id;
    cout<<"enter student id";
    cin>>id;
    for(auto it=students.begin();it!=students.end();++it){
    if(it->id == id){
        students.erase(it);
        savetoFile();
        cout<<"record deleted successfully";
        return;

    }
   }
   cout<<"the record was not found";
}

};

int main()
{
    Database db;
    int choice;
    while(true)
    {
           cout<<"\n===== STUDENT DATABASE MENU =====\n";
           cout<<"1. Insert a record\n";
           cout<<"2. Display the rocords\n";
           cout<<"3. Search a record\n";
           cout<<"4. Update the record\n";
           cout<<"5. Delete the record\n";
           cout<<"6. Exit\n";
           cout<<"enter your choice";
           cin>>choice;

           switch(choice){
            case 1:
                   db.insertRecord();
                   break;

            case 2:
                    db.displayRecords();
                    break;       
            case 3:
                    db.searchRecord();
                    break;
            case 4:
                    db.updateRecord();
                    break;
            case 5:
                    db.deleteRecord();
                    break;
            case 6:
                    cout<<"Exiting the program....\n";
                    return 0;
            default :
                    cout<<"Invalid choice";                                
            }
    }
    
}

