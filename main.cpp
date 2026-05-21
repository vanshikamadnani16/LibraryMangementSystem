#include <iostream>     // For input and output
#include <fstream>      // For file handling
#include <vector>       // For using vector
#include <sstream>      // For string stream operations

using namespace std;

// BOOK CLASS 
class Book
{
private:
    // Private data members 
    int bookID;
    string bookName;
    string authorName;
    int quantity;
    bool available;

public:

    // Default Constructor
    Book() {}

    // Parameterized Constructor
    Book(int id, string bname, string aname, int qty)
    {
        bookID = id;
        bookName = bname;
        authorName = aname;
        quantity = qty;

        // Availability depends on quantity
        available = (qty > 0);
    }

    // GETTERS

    // Returns Book ID
    int getBookID() const
    {
        return bookID;
    }

    // Returns Book Name
    string getBookName() const
    {
        return bookName;
    }

    // Returns Author Name
    string getAuthorName() const
    {
        return authorName;
    }

    // Returns Quantity
    int getQuantity() const
    {
        return quantity;
    }

    // Returns Availability Status
    bool isAvailable() const
    {
        return available;
    }

    //  SETTERS(Sets Quantity and updates availability)
    void setQuantity(int qty)
    {
        quantity = qty;
        available = (qty > 0);
    }

    // Sets Book Name
    void setBookName(string name)
    {
        bookName = name;
    }

    // Sets Author Name
    void setAuthorName(string author)
    {
        authorName = author;
    }

    //  DISPLAY BOOK

    // Virtual function for polymorphism
    virtual void displayBook()
    {
        cout << "\nBook ID: " << bookID;
        cout << "\nBook Name: " << bookName;
        cout << "\nAuthor Name: " << authorName;
        cout << "\nQuantity: " << quantity;

        cout << "\nAvailability: ";

        if (available)
            cout << "Available";
        else
            cout << "Not Available";

        cout << endl;
    }

    //  FILE FORMAT FUNCTION 
    string toFileString()
    {
        return to_string(bookID) + "|" +bookName + "|" + authorName + "|" +to_string(quantity);
    }
};

//  USER CLASS
class User
{
protected:

    // Protected members accessible in derived class
    int userID;
    string userName;

    // Stores IDs of issued books
    vector<int> issuedBooks;

public:

    // Default Constructor
    User() {}

    // Parameterized Constructor
    User(int id, string name)
    {
        userID = id;
        userName = name;
    }

    // Getter for User ID
    int getUserID() const
    {
        return userID;
    }

    // Getter for User Name
    string getUserName() const
    {
        return userName;
    }

    // Virtual function for polymorphism
    virtual void displayUser()
    {
        cout << "\nUser ID: " << userID;
        cout << "\nUser Name: " << userName;

        cout << "\nIssued Books: ";

        // If no books issued
        if (issuedBooks.empty())
        {
            cout << "None";
        }
        else
        {
            // Display all issued books
            for (int id : issuedBooks)
            {
                cout << id << " ";
            }
        }

        cout << endl;
    }

    // Adds book ID to issued list
    void issueBook(int bookID)
    {
        issuedBooks.push_back(bookID);
    }

    // Removes returned book ID
    void returnBook(int bookID)
{
    for (int i = 0; i < issuedBooks.size(); i++)
    {
        if (issuedBooks[i] == bookID)
        {
            issuedBooks.erase(issuedBooks.begin() + i);
            break;
        }
    }
}

    // Returns vector of issued books
    vector<int> getIssuedBooks()
    {
        return issuedBooks;
    }

    // Converts issued books into string
    string issuedBooksToString()
    {
        string result = "";

        for (int i = 0; i < issuedBooks.size(); i++)
       {
             result += to_string(issuedBooks[i]) + ",";
       }
        return result;
    }
};

//  ADMIN CLASS 

// Inheritance
class Admin : public User
{
public:

    // Constructor using base class constructor
    Admin(int id, string name) : User(id, name) {}

    // Function Overriding (Polymorphism)
    void displayUser() override
    {
        cout << "\n##### ADMIN DETAILS #####\n";

        // Calling parent class function
        User::displayUser();
    }
};

// LIBRARY CLASS
class Library
{
private:

    // Vector to store books
    vector<Book> books;

    // Vector to store users
    vector<User> users;

public:

    //  LOAD BOOKS
    // Loads books from file when program starts
    void loadBooks()
    {
        books.clear();

        ifstream file("books.txt");

        // If file doesn't exist
        if (!file)
            return;

        string line;

        // Read each line from file
        while (getline(file, line))
        {
            stringstream ss(line);

            string id, name, author, qty;

            // Split using |
            getline(ss, id, '|');
            getline(ss, name, '|');
            getline(ss, author, '|');
            getline(ss, qty, '|');

            // Create Book object
            Book b(stoi(id), name, author, stoi(qty));

            // Add book to vector
            books.push_back(b);
        }

        file.close();
    }

    //  SAVE BOOKS

    // Saves all books into file
    void saveBooks()
    {
        ofstream file("books.txt");

        for (int i = 0; i < books.size(); i++)
        { 
            file << books[i].toFileString() << endl;
        }
        file.close();
    }

    //  ADD BOOK

    void addBook()
    {
        int id, qty;
        string name, author;

        cout << "\nEnter Book ID: ";
        cin >> id;

        // Duplicate ID check
        for (int i = 0; i < books.size(); i++)
{
    if (books[i].getBookID() == id)
    {
        cout << "\nDuplicate Book ID not allowed!\n";
        return;
    }
}

        cin.ignore();

        cout << "Enter Book Name: ";
        getline(cin, name);

        cout << "Enter Author Name: ";
        getline(cin, author);

        cout << "Enter Quantity: ";
        cin >> qty;

        // Input validation
        if (qty < 0)
        {
            cout << "\nInvalid Quantity!\n";
            return;
        }

        // Create object
        Book b(id, name, author, qty);

        // Add into vector
        books.push_back(b);

        // Save into file
        saveBooks();

        cout << "\nBook Added Successfully!\n";
    }

    //  VIEW BOOKS 
    void viewBooks()
    {
        // Check if library empty
        if (books.empty())
        {
            cout << "\nNo Books Available!\n";
            return;
        }

        // Display all books
        for (int i = 0; i < books.size(); i++)
        {
            books[i].displayBook();
            cout << "----------------------\n";
        }
    }

    //  SEARCH BOOK 

    void searchBook()
    {
        int id;

        cout << "\nEnter Book ID to Search: ";
        cin >> id;

        // Search book
        for (int i = 0; i < books.size(); i++)
        {
            if (books[i].getBookID() == id)
            {
                books[i].displayBook();
                return;
            }
        }

        cout << "\nInvalid Book ID!\n";
    }

    //  REMOVE BOOK 

    void removeBook()
    {
        int id;

        cout << "\nEnter Book ID to Remove: ";
        cin >> id;

        // Search and remove
        for (int i = 0; i < books.size(); i++)
        {
            if (books[i].getBookID() == id)
            {
                books.erase(books.begin() + i);

                saveBooks();

                cout << "\nBook Removed Successfully!\n";
                return;
            }
        }

        cout << "\nBook ID Not Found!\n";
    }

    //  UPDATE BOOK 

    void updateBook()
    {
        int id;

        cout << "\nEnter Book ID to Update: ";
        cin >> id;

        for (int i = 0; i < books.size(); i++)
        {
            if (books[i].getBookID() == id)
            {
                string name, author;
                int qty;

                cin.ignore();

                cout << "Enter New Book Name: ";
                getline(cin, name);

                cout << "Enter New Author Name: ";
                getline(cin, author);

                cout << "Enter New Quantity: ";
                cin >> qty;

                // Validation
                if (qty < 0)
                {
                    cout << "\nInvalid Quantity!\n";
                    return;
                }

                // Update details
                books[i].setBookName(name);
                books[i].setAuthorName(author);
                books[i].setQuantity(qty);

                saveBooks();

                cout << "\nBook Updated Successfully!\n";
                return;
            }
        }

        cout << "\nBook ID Not Found!\n";
    }

    //  ISSUE BOOK 

    void issueBook()
    {
        int id;

        cout << "\nEnter Book ID to Issue: ";
        cin >> id;

        for (int i = 0; i < books.size(); i++)
        {
            if (books[i].getBookID() == id)
            {
                // Check availability
                if (books[i].getQuantity() > 0)
                {
                    // Reduce quantity
                    books[i].setQuantity(books[i].getQuantity() - 1);

                    // Store issued record
                    ofstream file("issued.txt", ios::app);

                    file << id << endl;

                    file.close();

                    saveBooks();

                    cout << "\nBook Issued Successfully!\n";
                    return;
                }
                else
                {
                    cout << "\nBook Not Available!\n";
                    return;
                }
            }
        }

        cout << "\nInvalid Book ID!\n";
    }

    // RETURN BOOK 

    void returnBook()
    {
        int id;

        cout << "\nEnter Book ID to Return: ";
        cin >> id;

        for (int i = 0; i < books.size(); i++)
        {
            if (books[i].getBookID() == id)
            {
                // Increase quantity
                books[i].setQuantity(books[i].getQuantity() + 1);

                saveBooks();

                cout << "\nBook Returned Successfully!\n";
                return;
            }
        }

        cout << "\nInvalid Book ID!\n";
    }

    //  VIEW ISSUED BOOKS 

    void viewIssuedBooks()
    {
        ifstream file("issued.txt");

        // If no issued file exists
        if (!file)
        {
            cout << "\nNo Issued Books Record Found!\n";
            return;
        }

        string line;

        cout << "\n##### ISSUED BOOKS #####\n";

        // Read all issued book IDs
        while (getline(file, line))
        {
            cout << "Book ID: " << line << endl;
        }

        file.close();
    }
};

//  MAIN FUNCTION 

int main()
{
    // Create Library object
    Library lib;

    // Load data from file
    lib.loadBooks();

    int choice;

    do
    {
        // Main Menu
        cout << "\n######### LIBRARY MANAGEMENT SYSTEM #########\n";

        cout << "1. Add Book\n";
        cout << "2. View All Books\n";
        cout << "3. Search Book\n";
        cout << "4. Remove Book\n";
        cout << "5. Update Book\n";
        cout << "6. Issue Book\n";
        cout << "7. Return Book\n";
        cout << "8. View Issued Books\n";
        cout << "9. Exit\n";

        cout << "\nEnter Your Choice: ";
        cin >> choice;

        // Menu Driven Program
        switch (choice)
        {
        case 1:
            lib.addBook();
            break;

        case 2:
            lib.viewBooks();
            break;

        case 3:
            lib.searchBook();
            break;

        case 4:
            lib.removeBook();
            break;

        case 5:
            lib.updateBook();
            break;

        case 6:
            lib.issueBook();
            break;

        case 7:
            lib.returnBook();
            break;

        case 8:
            lib.viewIssuedBooks();
            break;

        case 9:
            cout << "\nExiting Program...\n";
            break;

        default:
            // Invalid menu handling
            cout << "\nInvalid Menu Choice!\n";
        }

    } while (choice != 9);

    return 0;
}