#include "operations.h"

FILE *filePointer;
Node *head = NULL;
patient *p;
int getLastPID(patient *p)
{
    if (p->wardNo == 1)
        filePointer = fopen(FILE_1, "r");
    else
        filePointer = fopen(FILE_2, "r");
    if (filePointer == NULL)
    {
        return 0;
    }
    char line[15];
    int lastId = 0;
    while (fgets(line, sizeof(line), filePointer))
    {
        if (strncmp(line, "Patient ID:", 11) == 0)
        {
            int tempId;
            sscanf(line + 11, "%d", &tempId);
            if (tempId > lastId)
            {
                lastId = tempId;
            }
        }
    }
    fclose(filePointer);
    return lastId;
}

int writeToMasterPatientRecord(patient *p)
{
    filePointer = fopen(FILE_3, "r");

    int isDuplicate = 0;
    char line[20];

    if (filePointer == NULL || fgetc(filePointer) == EOF)
    {
        if (filePointer)
            fclose(filePointer);
        filePointer = fopen(FILE_3, "a");
        if (!filePointer)
        {
            printf("Error creating the Master Patient Record file.\n");
            return 0;
        }

        fprintf(filePointer, "Patient ID: %d\n", p->pid);
        fprintf(filePointer, "Name: %s\n", p->patientName);
        fprintf(filePointer, "Age: %d\n", p->age);
        fprintf(filePointer, "Gender: %s\n", p->gender);
        fprintf(filePointer, "Mobile: %s\n", p->mobileNo);
        fprintf(filePointer, "Admission Date: %s\n", p->date);
        fprintf(filePointer, "Ward: %d\n", p->wardNo);
        fprintf(filePointer, "Diagnosis: %s\n\n", p->diagnosis);
        fclose(filePointer);

        printf("Details added to Master Patient Record\n");
        return 1;
    }

    rewind(filePointer);

    while (fgets(line, sizeof(line), filePointer))
    {
        if (strncmp(line, "Mobile:", 7) == 0)
        {
            char existingMobileNo[CHAR_LIMIT_FOR_MOBILENO + 1];
            sscanf(line + 7, "%s", existingMobileNo);
            if (strcmp(existingMobileNo, p->mobileNo) == 0)
            {
                isDuplicate = 1;
                break;
            }
        }
    }
    fclose(filePointer);

    if (isDuplicate)
    {
        printf("Details already exists in master patient record!\n");
        return 0;
    }

    filePointer = fopen(FILE_3, "a");
    if (!filePointer)
    {
        printf("Error opening the Master Patient Record file for writing.\n");
        return 0;
    }

    fprintf(filePointer, "Patient ID: %d\n", p->pid);
    fprintf(filePointer, "Name: %s\n", p->patientName);
    fprintf(filePointer, "Age: %d\n", p->age);
    fprintf(filePointer, "Gender: %s\n", p->gender);
    fprintf(filePointer, "Mobile: %s\n", p->mobileNo);
    fprintf(filePointer, "Admission Date: %s\n", p->date);
    fprintf(filePointer, "Ward: %d\n", p->wardNo);
    fprintf(filePointer, "Diagnosis: %s\n\n", p->diagnosis);
    fclose(filePointer);

    printf("Details added to Master Patient Record\n");
    return 1;
}

int writeToWardFiles(patient *p)
{
    int isDuplicate = 0;
    char line[20];

    if (p->wardNo == 1)
        filePointer = fopen(FILE_1, "r");
    else
        filePointer = fopen(FILE_2, "r");

    if (filePointer == NULL || fgetc(filePointer) == EOF)
    {
        if (filePointer)
            fclose(filePointer);
        if (p->wardNo == 1)
            filePointer = fopen(FILE_1, "a");
        else
            filePointer = fopen(FILE_2, "a");
        if (filePointer == NULL)
        {
            printf("Error opening the Ward %d file.\n", p->wardNo);
            return 0;
        }
        if (!filePointer)
        {
            printf("Error creating the Ward %d file.\n", p->wardNo);
            return 0;
        }

        fprintf(filePointer, "Patient ID: %d\n", p->pid);
        fprintf(filePointer, "Name: %s\n", p->patientName);
        fprintf(filePointer, "Age: %d\n", p->age);
        fprintf(filePointer, "Gender: %s\n", p->gender);
        fprintf(filePointer, "Mobile: %s\n", p->mobileNo);
        fprintf(filePointer, "Admission Date: %s\n", p->date);
        fprintf(filePointer, "Ward: %d\n", p->wardNo);
        fprintf(filePointer, "Diagnosis: %s\n\n", p->diagnosis);
        fclose(filePointer);

        printf("Details added to Ward %d File\n", p->wardNo);
        return 1;
    }
    rewind(filePointer);

    while (fgets(line, sizeof(line), filePointer))
    {
        if (strncmp(line, "Mobile:", 7) == 0)
        {
            char existingMobileNo[CHAR_LIMIT_FOR_MOBILENO + 1];
            sscanf(line + 7, "%s", existingMobileNo);
            if (strcmp(existingMobileNo, p->mobileNo) == 0)
            {
                isDuplicate = 1;
                break;
            }
        }
    }
    fclose(filePointer);

    if (isDuplicate)
    {
        printf("Data already exists!\n");
        return 0;
    }

    if (p->wardNo == 1)
        filePointer = fopen(FILE_1, "a");
    else
        filePointer = fopen(FILE_2, "a");
    if (!filePointer)
    {
        printf("Error opening the Ward %d file for writing.\n", p->wardNo);
        return 0;
    }

    fprintf(filePointer, "Patient ID: %d\n", p->pid);
    fprintf(filePointer, "Name: %s\n", p->patientName);
    fprintf(filePointer, "Age: %d\n", p->age);
    fprintf(filePointer, "Gender: %s\n", p->gender);
    fprintf(filePointer, "Mobile: %s\n", p->mobileNo);
    fprintf(filePointer, "Admission Date: %s\n", p->date);
    fprintf(filePointer, "Ward: %d\n", p->wardNo);
    fprintf(filePointer, "Diagnosis: %s\n\n", p->diagnosis);
    fclose(filePointer);

    printf("Details added to Ward %d file\n", p->wardNo);
    return 1;
}

void deletePatientByMobileAndWard(const char *mobileToDelete, int wardToDelete) {
    char filename[32];
    snprintf(filename, sizeof(filename), "ward_%d.txt", wardToDelete);

    FILE *src = fopen(filename, "r");
    if (!src) {
        printf("Ward file not found: %s\n", filename);
        return;
    }

    FILE *temp = fopen("temp.txt", "w");
    if (!temp) {
        printf("Unable to create temporary file.\n");
        fclose(src);
        return;
    }

    char line[256];
    char record[2048] = "";
    int isMatchingRecord = 0;
    int recordFound = 0;

    while (fgets(line, sizeof(line), src)) {
        strcat(record, line);

        if (strncmp(line, "Mobile:", 7) == 0) {
            char mobile[20];
            sscanf(line + 7, "%s", mobile);
            if (strcmp(mobile, mobileToDelete) == 0) {
                isMatchingRecord |= 1;
            }
        }

        if (strncmp(line, "Ward:", 5) == 0) {
            int ward;
            sscanf(line + 5, "%d", &ward);
            if (ward == wardToDelete) {
                isMatchingRecord |= 2;
            }
        }
        if (strcmp(line, "\n") == 0 || feof(src)) {
            if (isMatchingRecord == 3) {
                recordFound = 1;
            } else {
                fputs(record, temp);
            }
            record[0] = '\0';
            isMatchingRecord = 0;
        }
    }

    fclose(src);
    fclose(temp);

    if (recordFound) {
        remove(filename);
        rename("temp.txt", filename);
        printf("Record deleted successfully.\n");
    } else {
        remove("temp.txt");
        printf("No matching record found for Mobile: %s and Ward: %d.\n", mobileToDelete, wardToDelete);
    }
}

void searchPatientByMobileAndWard(const char *mobileToSearch, int wardToSearch) {
    char filename[32];
    snprintf(filename, sizeof(filename), "ward_%d.txt", wardToSearch);

    FILE *fp = fopen(filename, "r");
    if (!fp) {
        printf("No record file found for Ward %d.\n", wardToSearch);
        return;
    }

    char line[256];
    char recordBuffer[2048] = "";
    int found = 0;

    while (fgets(line, sizeof(line), fp)) {
        strcat(recordBuffer, line);
        if (strcmp(line, "\n") == 0 || feof(fp)) {
            char mobile[20] = "";
            int ward = -1;

            char *mobileLine = strstr(recordBuffer, "Mobile:");
            if (mobileLine) sscanf(mobileLine + 7, "%s", mobile);

            char *wardLine = strstr(recordBuffer, "Ward:");
            if (wardLine) sscanf(wardLine + 5, "%d", &ward);

            if (strcmp(mobile, mobileToSearch) == 0 && ward == wardToSearch) {
                printf("\nPatient Details Found\n%s", recordBuffer);
                found = 1;
                break;
            }
            recordBuffer[0] = '\0';
        }
    }

    if (!found) {
        printf("No matching patient found with Mobile: %s and Ward: %d.\n", mobileToSearch, wardToSearch);
    }

    fclose(fp);
}

int addPatient()
{
    patient *p = malloc(sizeof(patient));
    if (!p)
    {
        printf("Memory allocation failed.\n");
        return 0;
    }
    int lastPID = 0;
    p->pid = 0;
    p->age = 0;
    p->patientName = malloc(CHAR_LIMIT_FOR_NAME);
    p->gender = malloc(CHAR_LIMIT_FOR_GENDER);
    p->mobileNo = malloc(CHAR_LIMIT_FOR_MOBILENO);
    p->date = malloc(CHAR_LIMIT_FOR_DATE);
    p->wardNo = 0;
    p->diagnosis = malloc(CHAR_LIMIT_FOR_DISEASE);
    if (!p->patientName || !p->gender || !p->date || !p->diagnosis || !p->mobileNo)
    {
        printf("Allocation failed.\n");
        return 0;
    }
    printf("Enter name: ");
    scanf(" %[^\n]", p->patientName);
    printf("Enter age: ");
    scanf("%d", &p->age);
    printf("Enter gender: ");
    scanf(" %[^\n]", p->gender);
    printf("Enter mobile number: ");
    scanf(" %[^\n]", p->mobileNo);
    printf("Enter date of admission (dd-mm-yyyy): ");
    scanf(" %[^\n]", p->date);
    printf("Enter Ward no ('1' or '2'): ");
    scanf("%d", &p->wardNo);
    printf("Enter diagnosis: ");
    scanf(" %[^\n]", p->diagnosis);

    lastPID = getLastPID(p);
    p->pid = lastPID + 1;

    Node *newNode = malloc(sizeof(Node));
    newNode->data = p;
    newNode->next = NULL;
    if (!head)
    {
        head = newNode;
    }
    else
    {
        Node *temp = head;
        while (temp->next)
            temp = temp->next;
        temp->next = newNode;
    }

    if (writeToWardFiles(p) == 0)
        return 0;

    if (writeToMasterPatientRecord(p) == 0)
        return 0;
    return 1;
}

int searchPatient()
{
    char *userEnteredMobileNo = malloc(CHAR_LIMIT_FOR_MOBILENO);
    int userEnteredWardNo = 0;
    printf("Enter the ward no detail to delete: ");
    scanf("%d", &userEnteredWardNo);
    printf("Enter the mobile no to delete the details: ");
    scanf(" %[^\n]", userEnteredMobileNo);
    searchPatientByMobileAndWard(userEnteredMobileNo, userEnteredWardNo);
    return 1;
}

int deletePatient()
{
    char *userEnteredMobileNo = malloc(CHAR_LIMIT_FOR_MOBILENO);
    int userEnteredWardNo = 0;
    printf("Enter the ward no detail to delete: ");
    scanf("%d", &userEnteredWardNo);
    printf("Enter the mobile no to delete the details: ");
    scanf(" %[^\n]", userEnteredMobileNo);
    deletePatientByMobileAndWard(userEnteredMobileNo, userEnteredWardNo);
    return 1;
}

int viewWard_1Details()
{
    char buffer[LINE_LIMIT];
    printf("Viewing ward 1 patient details!\n");
    FILE *filePointer = fopen(FILE_1, "r");
    if (filePointer == NULL)
    {
        printf("Error could not open the file!\n");
        return 0;
    }
    while (fgets(buffer, sizeof(buffer), filePointer))
    {
        printf("%s", buffer);
    }
    fclose(filePointer);
    return 1;
}

int viewWard_2Details()
{
    char buffer[LINE_LIMIT];
    printf("Viewing ward 2 patient details!\n");
    FILE *filePointer = fopen(FILE_2, "r");
    if (filePointer == NULL)
    {
        printf("Error could not open the file!\n");
        return 0;
    }
    while (fgets(buffer, sizeof(buffer), filePointer))
    {
        printf("%s", buffer);
    }
    fclose(filePointer);
    return 1;
}

int viewMasterPatientRecord()
{
    char buffer[LINE_LIMIT];
    printf("Viewing master patient details!\n");
    FILE *filePointer = fopen(FILE_3, "r");
    if (filePointer == NULL)
    {
        printf("Error could not open the file!\n");
        return 0;
    }
    while (fgets(buffer, sizeof(buffer), filePointer))
    {
        printf("%s", buffer);
    }
    fclose(filePointer);
    return 1;
}