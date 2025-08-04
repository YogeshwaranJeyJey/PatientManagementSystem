#include "main.h"
#include "display.h"
#include "menuSelection.h"

int main(){
    while(continueFlag){
        if(firstTimeDisplay){
            displayMenu();
            printf("Your choice: ");
            scanf("%d", &userChoice);
            menuStatus = menuSelection(userChoice);
            if(menuStatus == 1 || menuStatus == -2){
                continueFlag = false;
            }
        }
        printf("Press '1' to continue or press '0' to Exit!\n");
        printf("Your choice: ");
        scanf("%d", &continueChoice);
        if(!continueChoice){
            printf("EXITING!!!\n");
            continueFlag = false;
        }
        else if(continueChoice > 1 || continueChoice < 1){
            printf("Please enter a valid choice!\n");
            firstTimeDisplay = false;
        }
        else{
           firstTimeDisplay = true; 
        }
    }  
    return 0;
}