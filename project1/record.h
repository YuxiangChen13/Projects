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
//  FILE:        record.h
//
//  DESCRIPTION:
//   Defines the record structure of the project database.
//
****************************************************************/

#ifndef RECORD_H
#define RECORD_H

struct record
{
    int accountno;
    char name[25];
    char address[45];
    struct record* next;
};

#endif
