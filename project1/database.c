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
//  DATE:        October 22, 2025
//
//  FILE:        database.c
//
//  DESCRIPTION:
//   Real implementations of database functions.
//
****************************************************************/

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "database.h"

/* Global debug flag declared in user_interface.c */
extern int debugmode;

/*****************************************************************
//
//  Function name: addRecord
//
//  DESCRIPTION:   Will add a record into the DB. Prints debug info in 
//                 Debug mode.
//                 
//
//  Parameters:    start (struct record **) : pointer to head pointer
//                 accountno (int) : account number to add
//                 name (char []) : name string
//                 address (char []) : address string
//
//  Return values:  0 : recorded added successfully
//                  1 : Failure (duplicate/memory alloc failed)        
//                 
//
****************************************************************/

int addRecord(struct record **start, int accountno, char name[], char address[])
{
    struct record *temp;
    struct record *curr;
    struct record *prev;
    int result;

    result = 0;
    prev = NULL;
    curr = *start;

    if (debugmode)
    {
        printf("--------------------------------------------------\n");
        printf("[DEBUG] addRecord called\n");
        printf("[DEBUG] Parameters:\n");
        printf("[DEBUG]   accountno = %d\n", accountno);
        printf("[DEBUG]   name = \"%s\"\n", name);
        printf("[DEBUG]   address = \"%s\"\n", address);
        printf("--------------------------------------------------\n");
    }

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
        temp = (struct record *) malloc(sizeof(struct record));

        if (temp == NULL)
        {
            result = -1;
        }
        else
        {
            temp->accountno = accountno;
            strcpy(temp->name, name);
            strcpy(temp->address, address);

            if (prev == NULL)
            {
                temp->next = *start;
                *start = temp;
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
//  DESCRIPTION:   Function that iterates through and print all records.
//                 Prints debug info  in debug mode. 
//
//  Parameters:    start (struct record *) : pointer to head of list
//
//  Return values: None
//
****************************************************************/

void printAllRecords(struct record *start)
{
    struct record *curr;

    curr = start;

    if (debugmode)
    {
        printf("--------------------------------------------------\n");
        printf("[DEBUG] printAllRecords called\n");
        printf("[DEBUG] Parameter: start = %p\n", (void *) start);
        printf("--------------------------------------------------\n");
    }

    if (curr == NULL)
    {
        printf("--------------------------------------------------\n");
        printf("No records found in the database.\n");
        printf("--------------------------------------------------\n");
    }
    else
    {
        printf("--------------------------------------------------\n");
        printf("All records in the database:\n");

        while (curr != NULL)
        {
            printf("\nAccount Number: %d\n", curr->accountno);
            printf("Name: %s\n", curr->name);
            printf("Address:\n%s\n", curr->address);
            curr = curr->next;
        }

        printf("--------------------------------------------------\n");
    }
}

/*****************************************************************
//
//  Function name: findRecord
//
//  DESCRIPTION:   Function that searches for a record by account number.
//                 Prints debug info in debug mode.
//
//  Parameters:    start (struct record *) : pointer to head of list
//                 accountno (int) : account number to search
//
//  Return values: 0 : Record found successfully
//                -1 : No record found 
//                
//
****************************************************************/

int findRecord(struct record *start, int accountno)
{
    struct record *curr;
    int result;

    curr = start;
    result = -1;

    if (debugmode)
    {
        printf("--------------------------------------------------\n");
        printf("[DEBUG] findRecord called\n");
        printf("[DEBUG] Parameters:\n");
        printf("[DEBUG]   accountno = %d\n", accountno);
        printf("[DEBUG]   start = %p\n", (void *) start);
        printf("--------------------------------------------------\n");
    }

    while (curr != NULL)
    {
        if (accountno == curr->accountno)
        {
            printf("--------------------------------------------------\n");
            printf("Record found:\n");
            printf("  Account Number: %d\n", curr->accountno);
            printf("  Name: %s\n", curr->name);
            printf("  Address: %s\n", curr->address);
            printf("--------------------------------------------------\n");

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
//  DESCRIPTION:   Function that deletes a record by account number.
//                 Prints debug info when in debug mode.
//
//  Parameters:    start (struct record **) : pointer to head pointer
//                 accountno (int) : account number to delete
//
//  Return values: 0 : Delete successful
//                -1 : Record not found 
//               
//
****************************************************************/

int deleteRecord(struct record **start, int accountno)
{
    struct record *curr;
    struct record *prev;
    int result;

    curr = *start;
    prev = NULL;
    result = -1;

    if (debugmode)
    {
        printf("--------------------------------------------------\n");
        printf("[DEBUG] deleteRecord called\n");
        printf("[DEBUG] Parameters:\n");
        printf("[DEBUG]   accountno = %d\n", accountno);
        printf("[DEBUG]   start = %p\n", (void *) *start);
        printf("--------------------------------------------------\n");
    }

    while (curr != NULL)
    {
        if (accountno == curr->accountno)
        {
            if (prev == NULL)
            {
                *start = curr->next;
            }
            else
            {
                prev->next = curr->next;
            }

            free(curr);
            result = 0;

            if (prev == NULL)
            {
                curr = *start;
            }
            else
            {
                curr = prev->next;
            }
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
//  Function name: readfile
//
//  DESCRIPTION:   Reads records from a file and adds them into
//                 the linked list when booting program.
//                 Prints debug information when in debug mode.   
//                
//
//  Parameters:    start (struct record **) : pointer to head pointer
//                 filename (char []) : name of file to read
//
//  Return values:  0 : success or empty file 
//                 -1 : failed to open file 
//
****************************************************************/

int readfile(struct record **start, char filename[])
{
    FILE *fp;
    int accountno;
    char name[25];
    char address[45];
    char line[100];
    int result;

    result = 0;

    if (debugmode)
    {
        printf("--------------------------------------------------\n");
        printf("[DEBUG] readfile called\n");
        printf("[DEBUG] Parameters:\n");
        printf("[DEBUG]   filename = \"%s\"\n", filename);
        printf("--------------------------------------------------\n");
        fflush(stdout);
    }

    fp = fopen(filename, "r");

    if (fp == NULL)
    {
        if (debugmode)
        {
            printf("--------------------------------------------------\n");
            printf("[DEBUG] readfile: file not found or cannot open\n");
            printf("[DEBUG]   filename = \"%s\"\n", filename);
            printf("[DEBUG]   action   = start with empty database\n");
            printf("--------------------------------------------------\n");
            fflush(stdout);
        }
        return 0;
    }

    while (fscanf(fp, "%d\n", &accountno) == 1)
    {
        if (fgets(name, sizeof(name), fp) == NULL)
        {
            break;
        }
        name[strcspn(name, "\n")] = '\0';

        address[0] = '\0';
        while (fgets(line, sizeof(line), fp) != NULL)
        {
            if (line[0] == '#')
            {
                break;
            }

            line[strcspn(line, "\n")] = '\0';

            if (strlen(address) > 0)
            {
                strcat(address, "\n");
            }
            strcat(address, line);
        }

        if (debugmode)
        {
            printf("--------------------------------------------------\n");
            printf("[DEBUG] readfile: parsed one record\n");
            printf("[DEBUG]   accountno = %d\n", accountno);
            printf("[DEBUG]   name      = \"%s\"\n", name);
            printf("[DEBUG]   address   = \"%s\"\n", address);
            printf("--------------------------------------------------\n");
            fflush(stdout);
        }

        addRecord(start, accountno, name, address);
    }

    fclose(fp);

    if (debugmode)
    {
        printf("--------------------------------------------------\n");
        printf("[DEBUG] readfile: finished reading \"%s\"\n", filename);
        printf("--------------------------------------------------\n");
        fflush(stdout);
    }

    return result;
}

/*****************************************************************
//
//  Function name: writefile
//
//  DESCRIPTION:   Writes all records in the linked list to the
//                 specified file.
//
//  Parameters:    start (struct record *) : pointer to head of list
//                 filename (char [])      : name of file to write
//
//  Return values:  0 : success
//                 -1 : failed to open file
//
****************************************************************/

int writefile(struct record *start, char filename[])
{
    FILE *fp;
    struct record *curr;
    int result;

    result = 0;
    curr = start;

    if (debugmode)
    {
        printf("--------------------------------------------------\n");
        printf("[DEBUG] writefile called\n");
        printf("[DEBUG] Parameters:\n");
        printf("[DEBUG]   filename = \"%s\"\n", filename);
        printf("--------------------------------------------------\n");
    }

    fp = fopen(filename, "w");

    if (fp == NULL)
    {
        if (debugmode)
        {
            printf("[DEBUG] Failed to open \"%s\" for writing.\n", filename);
        }
        return -1;
    }

    while (curr != NULL)
    {
        fprintf(fp, "%d\n", curr->accountno);
        fprintf(fp, "%s\n", curr->name);
        fprintf(fp, "%s\n", curr->address);
        fprintf(fp, "#\n");
        curr = curr->next;
    }

    fclose(fp);

    if (debugmode)
    {
        printf("[DEBUG] Finished writing file \"%s\".\n", filename);
        printf("--------------------------------------------------\n");
    }

    return result;
}

/*****************************************************************
//
//  Function name: cleanup
//
//  DESCRIPTION:   Frees all allocated nodes in the linked list
//                 and sets the start pointer to null. Prints debug
//                 information when in debug mode.
//
//  Parameters:    start (struct record **) : pointer to head pointer
//
//  Return values: None
//
****************************************************************/

void cleanup(struct record **start)
{
    struct record *curr;
    struct record *temp;

    curr = *start;

    if (debugmode)
    {
        printf("--------------------------------------------------\n");
        printf("[DEBUG] cleanup called\n");
        printf("[DEBUG] Parameters:\n");
        printf("[DEBUG]   start = %p\n", (void *) *start);
        printf("--------------------------------------------------\n");
    }

    while (curr != NULL)
    {
        temp = curr;
        curr = curr->next;
        free(temp);
    }

    *start = NULL;

    if (debugmode)
    {
        printf("[DEBUG] cleanup finished, start set to null.\n");
        printf("--------------------------------------------------\n");
    }
}

