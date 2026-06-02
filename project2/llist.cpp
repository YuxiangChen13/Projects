/*****************************************************************
//
//  NAME:        Yuxiang Chen
//
//  HOMEWORK:    Project 2
//
//  CLASS:       ICS 212
//
//  INSTRUCTOR:  Ravi Narayan
//
//  DATE:        November 18, 2025
//
//  FILE:        llist.cpp
//
//  DESCRIPTION:
//   List file for bank database.
//   Currently implements all required functions and extra credit. 
//
****************************************************************/

#include "llist.h"
#include <iostream>
#include <fstream>
#include <cstring>

/*****************************************************************
//
//  Function name: llist
//
//  DESCRIPTION:   Constructor. Initializes an empty list
//                 and loads records from the file.
//
//  Parameters:    None
//
//  Return values: None
//
****************************************************************/

llist::llist()
{
    start = NULL;
    filename[0] = '\0';
}

/*****************************************************************
//
//  Function name: llist
//
//  DESCRIPTION:   Constructor, sets the database filename. Loads records 
//                 from the file if it exists.  
//
//  Parameters:    fname (char[]) : name of the database file
//
//  Return values: None
//
****************************************************************/

llist::llist(char fname[])
{
    start = NULL;
    std::strncpy(filename, fname, sizeof(filename)-1);
    filename[sizeof(filename)-1] = '\0';
#ifdef DEBUG
    std::cout << "--------------------------------------------------\n";
    std::cout << "[DEBUG] llist(char[]) constructor called\n";
    std::cout << "[DEBUG]   filename = \"" << filename << "\"\n";
    std::cout << "--------------------------------------------------\n";
#endif
    readfile();
}

/*****************************************************************
//
//  Function name: llist (copy constructor)
//
//  DESCRIPTION:   Creates a copy of another llist object.
//
//  Parameters:    other (const llist&) : list to copy from
//
//  Return values: None
//
****************************************************************/

llist::llist(const llist &other)
{
    start = NULL;
    std::strncpy(filename, other.filename, sizeof(filename)-1);
    filename[sizeof(filename)-1] = '\0';

#ifdef DEBUG
    std::cout << "--------------------------------------------------\n";
    std::cout << "[DEBUG] copy constructor called\n";
    std::cout << "--------------------------------------------------\n";
#endif

    record *currother = other.start;
    record *tail = NULL;
    while (currother != NULL)
    {
        record *node = new record;
        node->accountno = currother->accountno;
        std::strncpy(node->name, currother->name, sizeof(node->name)-1);
        node->name[sizeof(node->name)-1] = '\0';
        std::strncpy(node->address, currother->address, sizeof(node->address)-1);
        node->address[sizeof(node->address)-1] = '\0';
        node->next = NULL;

        if (start == NULL)
        {
            start = node;
            tail = node;
        }
        else
        {
            tail->next = node;
            tail = node;
        }

        currother = currother->next;
    }
}

/*****************************************************************
//
//  Function name: operator=
//
//  DESCRIPTION:   Replaces the contents of the current object with
//                 a copy of another llist object.
//
//  Parameters:    other (const llist&) : list to copy from
//
//  Return values: reference to current object
//
****************************************************************/

llist & llist::operator=(const llist &other)
{
#ifdef DEBUG
    std::cout << "--------------------------------------------------\n";
    std::cout << "[DEBUG] assignment operator called\n";
    std::cout << "--------------------------------------------------\n";
#endif

    if (this != &other)
    {
        cleanup();
        std::strncpy(filename, other.filename, sizeof(filename)-1);
        filename[sizeof(filename)-1] = '\0';

        record *currother = other.start;
        record *tail = NULL;
        while (currother != NULL)
        {
            record *node = new record;
            node->accountno = currother->accountno;
            std::strncpy(node->name, currother->name, sizeof(node->name)-1);
            node->name[sizeof(node->name)-1] = '\0';
            std::strncpy(node->address, currother->address, sizeof(node->address)-1);
            node->address[sizeof(node->address)-1] = '\0';
            node->next = NULL;

            if (start == NULL)
            {
                start = node;
                tail = node;
            }
            else
            {
                tail->next = node;
                tail = node;
            }

            currother = currother->next;
        }
    }
    return *this;
}

/*****************************************************************
//
//  Function name: ~llist
//
//  DESCRIPTION:   Destructor. Writes all records to file and
//                 deallocates everything in the linked list.
//
//  Parameters:    None
//
//  Return values: None
//
****************************************************************/

llist::~llist()
{
#ifdef DEBUG
    std::cout << "--------------------------------------------------\n";
    std::cout << "[DEBUG] llist destructor called\n";
    std::cout << "--------------------------------------------------\n";
#endif
    if (filename[0] != '\0')
    {
        writefile();
    }
    cleanup();
}

/*****************************************************************
//
//  Function name: cleanup
//
//  DESCRIPTION:   Deletes every node in the linked list.
//
//  Parameters:    None
//
//  Return values: None
//
****************************************************************/

void llist::cleanup()
{
#ifdef DEBUG
    std::cout << "--------------------------------------------------\n";
    std::cout << "[DEBUG] cleanup called\n";
    std::cout << "[DEBUG]   start = " << (void *) start << "\n";
    std::cout << "--------------------------------------------------\n";
#endif

    record *curr = start;
    while (curr != NULL)
    {
        record *tmp = curr;
        curr = curr->next;
        delete tmp;
    }
    start = NULL;

#ifdef DEBUG
    std::cout << "--------------------------------------------------\n";
    std::cout << "[DEBUG] cleanup finished, start set to null.\n";
    std::cout << "--------------------------------------------------\n";
#endif
}

/*****************************************************************
//
//  Function name: addRecord
//
//  DESCRIPTION:   Adds a new record to the database in sorted
//                 order by account number.
//
//  Parameters:    accountno (int) : account number
//                 name (char[])   : customer name
//                 address (char[]): customer address
//
//  Return values:  0 : success
//                 -1 : duplicate account number or memory failure
//
****************************************************************/

int llist::addRecord(int accountno, char name[], char address[])
{
#ifdef DEBUG
    std::cout << "--------------------------------------------------\n";
    std::cout << "[DEBUG] addRecord called\n";
    std::cout << "[DEBUG] Parameters:\n";
    std::cout << "[DEBUG]   accountno = " << accountno << "\n";
    std::cout << "[DEBUG]   name = \"" << name << "\"\n";
    std::cout << "[DEBUG]   address = \"" << address << "\"\n";
    std::cout << "--------------------------------------------------\n";
#endif

    record *temp;
    record *curr;
    record *prev;
    int result;

    result = 0;
    prev = NULL;
    curr = start;

    while (curr != NULL && accountno > curr->accountno)
    {
        prev = curr;
        curr = curr->next;
    }

    if (curr != NULL && accountno == curr->accountno)
    {
        result = -1;
    }
    else
    {
        temp = new record;
        if (temp == NULL)
        {
            result = -1;
        }
        else
        {
            temp->accountno = accountno;
            std::strncpy(temp->name, name, sizeof(temp->name)-1);
            temp->name[sizeof(temp->name)-1] = '\0';
            std::strncpy(temp->address, address, sizeof(temp->address)-1);
            temp->address[sizeof(temp->address)-1] = '\0';

            if (prev == NULL)
            {
                temp->next = start;
                start = temp;
            }
            else
            {
                temp->next = curr;
                prev->next = temp;
            }
        }
    }

    return result;
}

/*****************************************************************
//
//  Function name: printAllRecords
//
//  DESCRIPTION:   Prints the account number, name, and address of
//                 every record in the database.
//
//  Parameters:    None
//
//  Return values: None
//
****************************************************************/

void llist::printAllRecords()
{
    record *curr = start;

#ifdef DEBUG
    std::cout << "--------------------------------------------------\n";
    std::cout << "[DEBUG] printAllRecords called\n";
    std::cout << "[DEBUG] Parameter: start = " << (void *) start << "\n";
    std::cout << "--------------------------------------------------\n";
#endif

    if (curr == NULL)
    {
        std::cout << "--------------------------------------------------\n";
        std::cout << "No records found in the database.\n";
        std::cout << "--------------------------------------------------\n";
    }
    else
    {
        std::cout << "--------------------------------------------------\n";
        std::cout << "All records in the database:\n";

        while (curr != NULL)
        {
            std::cout << "\nAccount Number: " << curr->accountno << "\n";
            std::cout << "Name: " << curr->name << "\n";
            std::cout << "Address:\n" << curr->address << "\n";
            curr = curr->next;
        }

        std::cout << "--------------------------------------------------\n";
    }
}

/*****************************************************************
//
//  Function name: findRecord
//
//  DESCRIPTION:   Searches the list for a record with the
//                 account number and prints its contents.
//
//  Parameters:    accountno (int) : account number to search for
//
//  Return values:  0 : record found successfully
//                 -1 : record not found
//
****************************************************************/

int llist::findRecord(int accountno)
{
    record *curr;
    int result;

    curr = start;
    result = -1;

#ifdef DEBUG
    std::cout << "--------------------------------------------------\n";
    std::cout << "[DEBUG] findRecord called\n";
    std::cout << "[DEBUG] Parameters:\n";
    std::cout << "[DEBUG]   accountno = " << accountno << "\n";
    std::cout << "[DEBUG]   start = " << (void *) start << "\n";
    std::cout << "--------------------------------------------------\n";
#endif

    while (curr != NULL)
    {
        if (accountno == curr->accountno)
        {
            std::cout << "--------------------------------------------------\n";
            std::cout << "Record found:\n";
            std::cout << "  Account Number: " << curr->accountno << "\n";
            std::cout << "  Name: " << curr->name << "\n";
            std::cout << "  Address: " << curr->address << "\n";
            std::cout << "--------------------------------------------------\n";

            result = 0;
        }
        curr = curr->next;
    }

    return result;
}

/*****************************************************************
//
//  Function name: deleteRecord
//
//  DESCRIPTION:   Deletes all records with a matching account
//                 number from the linked list.
//
//  Parameters:    accountno (int) : account number to delete
//
//  Return values:  number of deleted records
//
****************************************************************/

int llist::deleteRecord(int accountno)
{
    record *curr;
    record *prev;
    int result;

    curr = start;
    prev = NULL;
    result = -1;

#ifdef DEBUG
    std::cout << "--------------------------------------------------\n";
    std::cout << "[DEBUG] deleteRecord called\n";
    std::cout << "[DEBUG] Parameters:\n";
    std::cout << "[DEBUG]   accountno = " << accountno << "\n";
    std::cout << "[DEBUG]   start = " << (void *) start << "\n";
    std::cout << "--------------------------------------------------\n";
#endif

    while (curr != NULL)
    {
        if (accountno == curr->accountno)
        {
            if (prev == NULL)
            {
                start = curr->next;
            }
            else
            {
                prev->next = curr->next;
            }

            delete curr;

            result = 0;
        }
        else
        {
            prev = curr;
            curr = curr->next;
        }
    }

    return result;
}


/*****************************************************************
//
//  Function name: getaddressfromfile
//
//  DESCRIPTION:   Reads an address from an input file stream.
//                 adds all lines into the character array.
//
//  Parameters:    address (char[])      : array to store the address
//                 size (int)            : size of the array
//                 ifs (std::ifstream &) : input file to read from
//
//  Return values: None
//
****************************************************************/

static void getaddressfromfile(char address[], int size, std::ifstream &ifs)
{
    address[0] = '\0';
    char line[256];
    bool first = true;
    while (ifs.getline(line, sizeof(line)))
    {
        if (line[0] == '#')
        {
            break;
        }
        if (!first)
        {
            strncat(address, "\n", size - strlen(address) - 1);
        }
        first = false;
        strncat(address, line, size - strlen(address) - 1);
    }
}

/*****************************************************************
//
//  Function name: readfile
//
//  DESCRIPTION:   Loads all records from the database file into
//                 the linked list. Creates a new file if none.
//
//  Parameters:    None
//
//  Return values:  0 : success
//                 -1 : file error
//
****************************************************************/

int llist::readfile()
{
    if (filename[0] == '\0')
    {
#ifdef DEBUG
    std::cout << "--------------------------------------------------\n";
    std::cout << "[DEBUG] readfile called but no filename set\n";
    std::cout << "--------------------------------------------------\n";
#endif
        return -1;
    }

#ifdef DEBUG
    std::cout << "--------------------------------------------------\n";
    std::cout << "[DEBUG] readfile called\n";
    std::cout << "[DEBUG] Parameters:\n";
    std::cout << "[DEBUG]   filename = \"" << filename << "\"\n";
    std::cout << "--------------------------------------------------\n";
#endif

    std::ifstream fp(filename);
    if (!fp)
    {
#ifdef DEBUG
    std::cout << "--------------------------------------------------\n";
    std::cout << "[DEBUG] readfile: file not found or cannot open\n";
    std::cout << "[DEBUG]   filename = \"" << filename << "\"\n";
    std::cout << "[DEBUG]   action   = start with empty database\n";
    std::cout << "--------------------------------------------------\n";
#endif
        return 0;
    }

    while (true)
    {
        int accountno;
        if (!(fp >> accountno))
        {
            break;
        }
        fp.get(); 

        char name[25];
        fp.getline(name, sizeof(name));

        char address[45];
        getaddressfromfile(address, sizeof(address), fp);

#ifdef DEBUG
    std::cout << "--------------------------------------------------\n";
    std::cout << "[DEBUG] readfile: parsed one record\n";
    std::cout << "[DEBUG]   accountno = " << accountno << "\n";
    std::cout << "[DEBUG]   name      = \"" << name << "\"\n";
    std::cout << "[DEBUG]   address   = \"" << address << "\"\n";
    std::cout << "--------------------------------------------------\n";
#endif

        addRecord(accountno, name, address);
    }

#ifdef DEBUG
    std::cout << "--------------------------------------------------\n";
    std::cout << "[DEBUG] readfile: finished reading \"" << filename << "\"\n";
    std::cout << "--------------------------------------------------\n";
#endif

    fp.close();
    return 0;
}

/*****************************************************************
//
//  Function name: writefile
//
//  DESCRIPTION:   Writes all records in the linked list to the
//                 records file.
//
//  Parameters:    None
//
//  Return values:  0 : success
//                 -1 : file error
//
****************************************************************/

int llist::writefile()
{
    if (filename[0] == '\0')
    {
#ifdef DEBUG
    std::cout << "--------------------------------------------------\n";
    std::cout << "[DEBUG] writefile called but no filename set\n";
    std::cout << "--------------------------------------------------\n";
#endif
        return -1;
    }

#ifdef DEBUG
    std::cout << "--------------------------------------------------\n";
    std::cout << "[DEBUG] writefile called\n";
    std::cout << "[DEBUG] Parameters:\n";
    std::cout << "[DEBUG]   filename = \"" << filename << "\"\n";
    std::cout << "--------------------------------------------------\n";
#endif

    std::ofstream fp(filename);
    if (!fp)
    {
#ifdef DEBUG
        std::cout << "--------------------------------------------------\n";
        std::cout << "[DEBUG] writefile: cannot open file for writing\n";
        std::cout << "--------------------------------------------------\n";
#endif
        return -1;
    }

    record *curr = start;
    while (curr != NULL)
    {
        fp << curr->accountno << std::endl;
        fp << curr->name << std::endl;
        fp << curr->address << std::endl;
        fp << "#" << std::endl;
        curr = curr->next;
    }

#ifdef DEBUG
    std::cout << "--------------------------------------------------\n";
    std::cout << "[DEBUG] writefile: finished writing \"" << filename << "\"\n";
    std::cout << "--------------------------------------------------\n";
#endif

    fp.close();
    return 0;
}

/*****************************************************************
//
//  Function name: operator<<
//
//  DESCRIPTION:   Prints the entire linked list to the
//                 output stream. Used instead of printAllRecords.
//
//  Parameters:    out (ostream&)    : output stream
//                 list (const llist&): list to print
//
//  Return values: output stream reference
//
****************************************************************/

std::ostream & operator<<(std::ostream &out, const llist &list)
{
    record *curr = list.start;

#ifdef DEBUG
    std::cout << "--------------------------------------------------\n";
    std::cout << "[DEBUG] operator<< called\n";
    std::cout << "[DEBUG] Parameter: out = " << (void *) &out << "\n";
    std::cout << "[DEBUG] Parameter: list = " << (void *) &list << "\n";
    std::cout << "--------------------------------------------------\n";
#endif

    if (curr == NULL)
    {
        out << "--------------------------------------------------\n";
        out << "No records found in the database.\n";
        out << "--------------------------------------------------\n";
        return out;
    }

    out << "--------------------------------------------------\n";
    out << "All records in the database:\n";

    while (curr != NULL)
    {
        out << "\nAccount Number: " << curr->accountno << "\n";
        out << "Name: " << curr->name << "\n";
        out << "Address:\n" << curr->address << "\n";
        curr = curr->next;
    }

    out << "--------------------------------------------------\n";
    return out;
}
