#ifndef OPERATIONS_H
#define OPERATIONS_H

#define FILE_1 "ward_1.txt"
#define FILE_2 "ward_2.txt"
#define FILE_3 "masterPatient_record.txt"
#define LINE_LIMIT 256
#define CHAR_LIMIT_FOR_NAME 30
#define CHAR_LIMIT_FOR_GENDER   7
#define CHAR_LIMIT_FOR_DATE 12
#define CHAR_LIMIT_FOR_DISEASE  20
#define CHAR_LIMIT_FOR_MOBILENO 11

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct patientDetails{
    int pid;
    char *patientName;
    int age;
    char *gender;
    char *mobileNo;
    char *date;
    int wardNo;
    char *diagnosis;
}patient;

typedef struct node{
    patient *data;
    struct node *next;
}Node;

extern Node *head;
extern patient *p;

int addPatient();
int searchPatient();
int deletePatient();
int viewWard_1Details();
int viewWard_2Details();
int viewMasterPatientRecord();
int getLastPID(patient *p);
int writeToMasterPatientRecord(patient *p);
int writeToWardFiles(patient *p);
void deletePatientByMobileAndWard(const char *mobileToDelete, int wardToDelete);
void searchPatientByMobileAndWard(const char *mobileToSearch, int wardToSearch);
#endif