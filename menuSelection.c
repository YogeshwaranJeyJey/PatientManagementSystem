#include "menuSelection.h"
#include "operations.h"

int menuSelection(int userChoice){
    switch (userChoice)
    {
    case 0:
        printf("EXITING!!!\n");
        return 1;
        break;
    case 1:
        if(addPatient()){
            return 0;
        }else{
            printf("Unexpected Error occurred while adding a new patient details!\n");
            return -2;
        }
        break;
    case 2:
        if(searchPatient()){
            return 0;
        }else{
            printf("Unexpected Error occurred while searching a patient details!\n");
            return -2;
        }
        break;
    case 3:
        if(deletePatient()){
            return 0;
        }else{
            printf("Unexpected Error occurred while deleting a patient details!\n");
            return -2;
        }
        break;
    case 4:
        if(viewWard_1Details()){
            return 0;
        }else{
            printf("Unexpected Error occurred while viewing Ward_1 patient details!\n");
            return -2;
        }
        break;
    case 5:
        if(viewWard_2Details()){
            return 0;
        }else{
            printf("Unexpected Error occurred while viewing Ward_2 patient details!\n");;
            return -2;
        }
        break;
    case 6:
        if(viewMasterPatientRecord()){
            return 0;
        }else{
            printf("Unexpected Error occurred while viewing master patient record details!\n");
            return -2;
        }
        break;
    default:
        printf("Please enter a valid choice!\n");
        return -1;
        break;
    }
}