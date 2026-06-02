/*****************************************************************
//
//  NAME:        Yuxiang Chen
//
//  HOMEWORK:    Project 1
//
//  CLASS:       ICS 212
//
//  INSTRUCTOR:  Ravi Narayan
//
//  DATE:        Ocotber 22, 2025
//
//  FILE:        user_interface.c
//
//  DESCRIPTION:
//   User interface for bank database.
//   Currently supports debug mode and interacts with all real functions.
//
****************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "database.h"
#include "record.h"

/* Global debug flag */
int debugmode = 0;

/*****************************************************************
//
//  Function name: getaddress
//
//  DESCRIPTION:   Prompts the user to enter a multi-line address.
//                 Stores all lines into a single char array.
//
//  Parameters:    address (char []) : array to store address
//                 size (int) : size of the array
//
//  Return values: None
//
****************************************************************/

void getaddress(char address[], int size)
{
    char buffer[100];
    address[0] = '\0';

    printf("Enter address (end with empty line):\n");

    while (fgets(buffer, sizeof(buffer), stdin) != NULL)
    {
        buffer[strcspn(buffer, "\n")] = '\0';

        if (strlen(buffer) == 0)
        {
            break;
        }

        if (strlen(address) + strlen(buffer) + 1 >= size)
        {
            break;
        }

        if (strlen(address) > 0)
        {
            strcat(address, "\n");
        }

        strcat(address, buffer);
    }

    if (debugmode)
    {
        printf("--------------------------------------------------\n");
        printf("[DEBUG] getaddress called\n");
        printf("[DEBUG] Address collected:%s\n", address);
        printf("--------------------------------------------------\n");
    }
}

/*****************************************************************
//
//  Function name: main
//
//  DESCRIPTION:   Main program loop for bank database.
//                 Displays menu, collects user input, calls stubs.
//
//  Parameters:    argc (int) : number of command-line arguments
//                 argv (char *[]) : array of arguments
//
//  Return values: 0 : program exited normally
//                 1 : invalid command-line arguments
//
****************************************************************/

int main(int argc, char *argv[])
{
    struct record *start = NULL;
    char input[20];
    int account;
    char name[25];
    char address[45];
    int result;

    if (argc == 2 && strcmp(argv[1], "debug") == 0)
    {
        debugmode = 1;
        printf("Debug mode enabled.\n");
    }
    else if (argc > 1)
    {
        printf("Invalid arguments.\nUsage: %s [debug]\n", argv[0]);
        return 1;
    }
    
    readfile(&start, "records.txt");

    printf("Welcome to the Bank Database Application\n");

    do
    {
        printf("\nMenu:\n");
        printf("  add     : Add a new record\n");
        printf("  printall: Print all records\n");
        printf("  find    : Find a record by account #\n");
        printf("  delete  : Delete a record by account #\n");
        printf("  quit    : Quit the program\n");

        printf("\nEnter option: ");
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = '\0';

        if (strlen(input) == 0)
        {
            printf("No option entered. Please type a menu option.\n");
            continue;
        }

        if (strncmp(input, "add", strlen(input)) == 0)
        {
            printf("Enter account number: ");
            while (scanf("%d", &account) != 1 || account <= 0)
            {
                printf("Invalid input. Enter a positive integer: ");
                while (getchar() != '\n');
            }
            while (getchar() != '\n');

            printf("Enter name: ");
            fgets(name, sizeof(name), stdin);
            name[strcspn(name, "\n")] = '\0';

            getaddress(address, sizeof(address));

            result = addRecord(&start, account, name, address);

            if (result == 0)
            {
                printf("--------------------------------------------------\n");
                printf("Record successfully added:\n");
                printf("  Account#: %d\n", account);
                printf("  Name: %s\n", name);
                printf("  Address: %s\n", address);
                printf("--------------------------------------------------\n");
            }
            else
            {
                printf("--------------------------------------------------\n");
                printf("[INFO] Record could not be added.\n");
                printf("[INFO] Reason: Duplicate account number or memory allocation error.\n");
                printf("--------------------------------------------------\n");
            }
        }
        else if (strncmp(input, "printall", strlen(input)) == 0)
        {
            printAllRecords(start);
        }
        else if (strncmp(input, "find", strlen(input)) == 0)
        {
            printf("Enter account number: ");
            while (scanf("%d", &account) != 1 || account <= 0)
            {
                printf("Invalid input. Enter a positive integer: ");
                while (getchar() != '\n');
            }
            while (getchar() != '\n');

            result = findRecord(start, account);

            if (result == -1)
            {
                printf("--------------------------------------------------\n");
                printf("[INFO] No record found with account number %d.\n", account);
                printf("--------------------------------------------------\n");
            }
        }
        else if (strncmp(input, "delete", strlen(input)) == 0)
        {
            printf("Enter account number: ");
            while (scanf("%d", &account) != 1 || account <= 0)
            {
                printf("Invalid input. Enter a positive integer: ");
                while (getchar() != '\n');
            }
            while (getchar() != '\n');

            result = deleteRecord(&start, account);

            if (result == 0)
            {
                printf("--------------------------------------------------\n");
                printf("[INFO] Record (Account#: %d) successfully deleted.\n", account);
                printf("--------------------------------------------------\n");
            }
            else
            {
                printf("--------------------------------------------------\n");
                printf("[INFO] No record found with account number %d.\n", account);
                printf("--------------------------------------------------\n");
            }
        }
        else if (strncmp(input, "quit", strlen(input)) == 0)
        {
            printf("Exiting program.\n");
            break;
        }
        else
        {
            printf("Invalid option. Please Try again.\n");
        }

    } while (1);

    writefile(start, "records.txt");
    cleanup(&start);
    
    return 0;
}




