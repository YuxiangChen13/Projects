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
//  FILE:        database.h
//
//  DESCRIPTION:
//   Prototypes for the databse functions. 
//
****************************************************************/

#ifndef DATABASE_H
#define DATABASE_H
#include "record.h"

/* Global debug flag, defined in user_interface.c */
extern int debugmode;

int addRecord(struct record **, int, char[], char[]);
void printAllRecords(struct record *);
int findRecord(struct record *, int);
int deleteRecord(struct record **, int);
int readfile(struct record **, char filename[]);
int writefile(struct record *, char filename[]);
void cleanup(struct record **);


#endif
