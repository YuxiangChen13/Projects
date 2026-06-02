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
//  FILE:        user_interface.cpp
//
//  DESCRIPTION:
//   User interface for bank database (C++ version).
//   Output and behavior is (generally) the same from the C version.
//
****************************************************************/

#include <iostream>
#include <cstring>
#include "llist.h"
#include "record.h"

using namespace std;

/*****************************************************************
//
//  Function name: getaddress
//
//  DESCRIPTION:   Prompts the user to enter a multi-line address.
//                 Stores all lines into a single char array.
//
//  Parameters:    address (char[]) : array to store address
//                 size (int)       : size of the array
//
//  Return values: None
//
****************************************************************/

void getaddress(char address[], int size)
{
    char buffer[100];
    address[0] = '\0';

    cout << "Enter address (end with empty line):\n";

    while (true)
    {
        if (!cin.getline(buffer, sizeof(buffer)))
        {
            if (cin.eof())
            {
                break;
            }
            cin.clear();
            cin.ignore(10000, '\n');
            break;
        }

        if (strlen(buffer) == 0)
        {
            break;
        }

        if (strlen(address) + strlen(buffer) + 1 >= (unsigned)size)
        {
            break;
        }

        if (strlen(address) > 0)
        {
            strcat(address, "\n");
        }

        strcat(address, buffer);
    }

#ifdef DEBUG
    cout << "--------------------------------------------------\n";
    cout << "[DEBUG] getaddress called\n";
    cout << "[DEBUG] Address collected:" << address << "\n";
    cout << "--------------------------------------------------\n";
#endif
}

/*****************************************************************
//
//  Function name: main
//
//  DESCRIPTION:   Main program loop for bank database.
//                 Displays menu, collects user input, calls functions.
//
//  Parameters:    argc (int) : number of command-line arguments
//                 argv (char *[]) : array of arguments
//
//  Return values: 0 : program exited normally 
//
****************************************************************/

int main(int argc, char *argv[])
{

    char fname[] = "records.txt";
    llist mylist(fname);   
    char input[20];
    int account;
    char name[25];
    char address[45];
    int result;


    cout << "Welcome to the Bank Database Application\n";

    do
    {
        cout << "\nMenu:\n";
        cout << "  add     : Add a new record\n";
        cout << "  printall: Print all records\n";
        cout << "  find    : Find a record by account #\n";
        cout << "  delete  : Delete a record by account #\n";
        cout << "  quit    : Quit the program\n";

        cout << "\nEnter option: ";
        if (!cin.getline(input, sizeof(input)))
        {
            if (cin.eof())
            {
                break;
            }
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }

        if (strlen(input) == 0)
        {
            cout << "No option entered. Please type a menu option.\n";
            continue;
        }

        if (strncmp(input, "add", strlen(input)) == 0)
        {
            cout << "Enter account number: ";
            while (!(cin >> account) || account <= 0)
            {
                cout << "Invalid input. Enter a positive integer: ";
                cin.clear();
                cin.ignore(10000, '\n');
            }
            cin.ignore(10000, '\n');

            cout << "Enter name: ";
            cin.getline(name, sizeof(name));
            name[strcspn(name, "\n")] = '\0';

            getaddress(address, sizeof(address));

            result = mylist.addRecord(account, name, address);

            if (result == 0)
            {
                cout << "--------------------------------------------------\n";
                cout << "Record successfully added:\n";
                cout << "  Account#: " << account << "\n";
                cout << "  Name: " << name << "\n";
                cout << "  Address: " << address << "\n";
                cout << "--------------------------------------------------\n";
            }
            else
            {
                cout << "--------------------------------------------------\n";
                cout << "[INFO] Record could not be added.\n";
                cout << "[INFO] Reason: Duplicate account number or memory allocation error.\n";
                cout << "--------------------------------------------------\n";
            }
        }
        else if (strncmp(input, "printall", strlen(input)) == 0)
        {
            cout << mylist;
        }
        else if (strncmp(input, "find", strlen(input)) == 0)
        {
            cout << "Enter account number: ";
            while (!(cin >> account) || account <= 0)
            {
                cout << "Invalid input. Enter a positive integer: ";
                cin.clear();
                cin.ignore(10000, '\n');
            }
            cin.ignore(10000, '\n');

            result = mylist.findRecord(account);

            if (result == -1)
            {
                cout << "--------------------------------------------------\n";
                cout << "[INFO] No record found with account number " << account << ".\n";
                cout << "--------------------------------------------------\n";
            }
        }
        else if (strncmp(input, "delete", strlen(input)) == 0)
        {
            cout << "Enter account number: ";
            while (!(cin >> account) || account <= 0)
            {
                cout << "Invalid input. Enter a positive integer: ";
                cin.clear();
                cin.ignore(10000, '\n');
            }
            cin.ignore(10000, '\n');

            result = mylist.deleteRecord(account);

            if (result == 0)
            {
                cout << "--------------------------------------------------\n";
                cout << "[INFO] Record (Account#: " << account << ") successfully deleted.\n";
                cout << "--------------------------------------------------\n";
            }
            else
            {
                cout << "--------------------------------------------------\n";
                cout << "[INFO] No record found with account number " << account << ".\n";
                cout << "--------------------------------------------------\n";
            }
        }
        else if (strncmp(input, "quit", strlen(input)) == 0)
        {
            cout << "Exiting program.\n";
            break;
        }
        else
        {
            cout << "Invalid option. Please Try again.\n";
        }

    } while (1);


    return 0;
}
