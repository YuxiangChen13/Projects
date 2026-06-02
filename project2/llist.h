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
//  FILE:        llist.h
//
//  DESCRIPTION:
//   List headers for bank database.
//   
****************************************************************/

#ifndef LLIST_H
#define LLIST_H

#include "record.h"
#include <ostream>

class llist
{
    private:
        record *    start;
        char        filename[20];
        int         readfile();
        int         writefile();
        void        cleanup();

    public:
        llist();
        llist(char[]);
        llist(const llist &);
        ~llist();
        int addRecord(int, char [], char []);
        int findRecord(int);
        void printAllRecords();
        int deleteRecord(int);
        llist & operator=(const llist &);
        friend std::ostream & operator<<(std::ostream &out, const llist &list);
};

#endif
