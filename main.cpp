#include<iostream> 
#include<conio.h>  
#include<stdlib.h> 
#include<string>  
using namespace std;

struct Book {
    string Title;
    float price;
    Book* nxt;
};

struct Students {
    int RollNo;
    string StudentName;
    Students* nxt; 
    Book* bookList; 
};

Students* start_ptr = NULL;
Students* end_ptr = NULL;
Students* current_ptr = NULL;

void Student() {
    Students* temp = new Students;
    cout << "Please enter the ROLL NO of the student: ";
    cin >> temp->RollNo;
    cout << "Please enter the NAME of the student: ";
    cin.ignore(); 
    getline(cin, temp->StudentName);
    temp->nxt = NULL;
    temp->bookList = NULL; 

    if (start_ptr == NULL) {
        start_ptr = temp;
        end_ptr = temp;
    } else {
        end_ptr->nxt = temp;
        end_ptr = temp;
    }
}

void Show_Students_list() {
    if (start_ptr == NULL)
        cout << "List is empty" << endl;
    else {
        current_ptr = start_ptr;
        do {
            cout << "\nStudent ROLL NO: " << current_ptr->RollNo << endl;
            cout << "STUDENT NAME: " << current_ptr->StudentName << endl;
            
            Book* book_ptr = current_ptr->bookList;
            if (book_ptr == NULL) {
                cout << "No borrowed books." << endl;
            } else {
                cout << "Borrowed Books:" << endl;
                while (book_ptr != NULL) {
                    cout << "Title : " << book_ptr->Title << ", Price: " << book_ptr->price << endl;
                    book_ptr = book_ptr->nxt;
                }
            }
            
            current_ptr = current_ptr->nxt;
        } while (current_ptr != NULL);
    }
    getche();
}

void borrowBook() {
    if (start_ptr == NULL) {
        cout << "No students in the list to borrow a book." << endl;
        getche();
        return;
    }

    int dummy_RollNo;
    cout << "Enter the ROLL NO of the student who wants to borrow a book: ";
    cin >> dummy_RollNo;

    current_ptr = start_ptr;
    while (current_ptr != NULL) {
        if (current_ptr->RollNo == dummy_RollNo) {
            Book* newBook = new Book;
            cout << "Enter Book Title: ";
            cin.ignore(); 
            getline(cin, newBook->Title);
            
            cout << "Enter Book Price: ";
            cin >> newBook->price;
            newBook->nxt = NULL;

            if (current_ptr->bookList == NULL) {
                current_ptr->bookList = newBook;
            } else {
                Book* book_ptr = current_ptr->bookList;
                while (book_ptr->nxt != NULL) {
                    book_ptr = book_ptr->nxt;
                }
                book_ptr->nxt = newBook;
            }
            
            cout << "Book borrowed successfully!" << endl;
            getche();
            return;
        }
        current_ptr = current_ptr->nxt;
    }
    cout << "Student with ROLL NO " << dummy_RollNo << " not found." << endl;
    getche();
}

void Search_Student()
{
	Book *list;
if (start_ptr == NULL)
cout<< "List is empty" << endl;
else
{
current_ptr=start_ptr;
int dummy_RollNo;
cout<<"Enter The ROLL NO To search:";
cin>>dummy_RollNo;
do
{
if(current_ptr->RollNo== dummy_RollNo)
{
cout << "Name: " << current_ptr->StudentName << endl;
cout<<" Book Title :"<< current_ptr->bookList-> Title << endl;
cout<<" Book Cost :"<< current_ptr->bookList-> price<<endl;

getche();
}
current_ptr = current_ptr->nxt;
}
while (current_ptr != NULL);
}
}

void Delete_Student() {
    if (start_ptr == NULL) {
        cout << "List is empty!" << endl;
        return;
    }

    int RollNo;
    cout << "Enter the ROLL NO of the Student to delete: ";
    cin >> RollNo;
    Students *temp = start_ptr;
    Students *prev = NULL;
    if (temp != NULL && temp->RollNo == RollNo) {
        start_ptr = temp->nxt; 

        if (temp == end_ptr) { 
            end_ptr = NULL;
        }

        delete temp;
        cout << "Student deleted successfully." << endl;
        return;
    }
    while (temp != NULL && temp->RollNo != RollNo) {
        prev = temp;
        temp = temp->nxt;
    }
    if (temp == NULL) {
        cout << "Node with ROLL NO " << RollNo << " not found!" << endl;
        return;
    }
    prev->nxt = temp->nxt;
    if (temp == end_ptr) { 
        end_ptr = prev;
    }
    delete temp;
    cout << "Student deleted successfully." << endl;
}

int main() {
    int option;
    while (1) {
        system("CLS"); 
        cout << "------ Library-Management-System ------" << endl;
        cout << "1: Add Student" << endl;
        cout << "2: Borrow Book" << endl;
        cout << "3: Show Students List" << endl;
        cout << "4: Search Student" << endl;
        cout << "5: Delete Student" << endl;
        cout << "6: Exit" << endl;
        cout << "Enter your choice: ";
        cin >> option;
        
        switch (option) {
            case 1:
                Student();
                break;
            case 2:
                borrowBook();
                break;
            case 3:
                Show_Students_list();
                break;
            case 4:
                Search_Student();
                break;
            case 5:
                Delete_Student();
                break;    
            case 6:
                exit(0);
                break;
            default:
                cout << "Invalid option. Try again." << endl;
                getche();
        }
    }
    return 0;
}

