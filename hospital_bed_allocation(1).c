#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define WARDS 3
#define BEDS_PER_WARD 4
#define MAX_PATIENTS 100
#define NAME_LENGTH 60

/* Each patient is stored once in this array. */
typedef struct {
    int id;
    char name[NAME_LENGTH];
    int age;
    int bedAllocated; /* 1 = admitted, 0 = waiting, 2 = discharged */
    int ward;         /* 1-based ward number; 0 if no bed */
    int bed;          /* 1-based bed number; 0 if no bed */
} Patient;

Patient patients[MAX_PATIENTS];
int patientCount = 0;

/* 2D array: beds[ward][bed] stores a patient-array index.
   -1 means that the bed is empty. */
int beds[WARDS][BEDS_PER_WARD];

/* Circular queue stores patient-array indexes for waiting patients. */
int waitingQueue[MAX_PATIENTS];
int front = 0;
int rear = -1;
int queueCount = 0;

void initializeBeds(void) {
    int i, j;
    for (i = 0; i < WARDS; i++) {
        for (j = 0; j < BEDS_PER_WARD; j++) {
            beds[i][j] = -1;
        }
    }
}

int readInteger(const char *message) {
    char line[100];
    char *end;
    long value;

    while (1) {
        printf("%s", message);
        if (fgets(line, sizeof(line), stdin) == NULL) {
            printf("\nInput ended. Exiting program.\n");
            exit(0);
        }
        value = strtol(line, &end, 10);
        if (end == line) {
            printf("Please enter a valid whole number.\n");
            continue;
        }
        while (*end == ' ' || *end == '\t' || *end == '\n' || *end == '\r') {
            end++;
        }
        if (*end != '\0') {
            printf("Please enter numbers only.\n");
            continue;
        }
        return (int)value;
    }
}

void readName(char name[], int size) {
    size_t length;
    while (1) {
        printf("Enter patient name: ");
        if (fgets(name, size, stdin) == NULL) {
            printf("\nInput ended. Exiting program.\n");
            exit(0);
        }
        length = strlen(name);
        if (length > 0 && name[length - 1] == '\n') {
            name[length - 1] = '\0';
        } else {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) { }
        }
        if (strlen(name) > 0) {
            return;
        }
        printf("Name cannot be empty. Please try again.\n");
    }
}

int searchPatientIndex(int id) {
    int i;
    /* Linear searching: check patient records one by one. */
    for (i = 0; i < patientCount; i++) {
        if (patients[i].id == id) {
            return i;
        }
    }
    return -1;
}

int findFreeBed(int *wardFound, int *bedFound) {
    int i, j;
    for (i = 0; i < WARDS; i++) {
        for (j = 0; j < BEDS_PER_WARD; j++) {
            if (beds[i][j] == -1) {
                *wardFound = i;
                *bedFound = j;
                return 1;
            }
        }
    }
    return 0;
}

int enqueue(int patientIndex) {
    if (queueCount == MAX_PATIENTS) {
        return 0;
    }
    rear = (rear + 1) % MAX_PATIENTS;
    waitingQueue[rear] = patientIndex;
    queueCount++;
    return 1;
}

int dequeue(void) {
    int patientIndex;
    if (queueCount == 0) {
        return -1;
    }
    patientIndex = waitingQueue[front];
    front = (front + 1) % MAX_PATIENTS;
    queueCount--;
    return patientIndex;
}

void allocateNextWaitingPatient(void) {
    int patientIndex;
    int ward, bed;

    while (queueCount > 0 && findFreeBed(&ward, &bed)) {
        patientIndex = dequeue();
        if (patientIndex >= 0 && patients[patientIndex].bedAllocated == 0) {
            beds[ward][bed] = patientIndex;
            patients[patientIndex].bedAllocated = 1;
            patients[patientIndex].ward = ward + 1;
            patients[patientIndex].bed = bed + 1;
            printf("Waiting patient %s (ID: %d) got Ward %d, Bed %d.\n",
                   patients[patientIndex].name, patients[patientIndex].id,
                   ward + 1, bed + 1);
            return;
        }
    }
}

void addPatient(void) {
    int id, age, ward, bed;
    int index;

    if (patientCount >= MAX_PATIENTS) {
        printf("Patient record limit reached.\n");
        return;
    }

    id = readInteger("Enter patient ID: ");
    if (searchPatientIndex(id) != -1) {
        printf("This patient ID already exists. Use a unique ID.\n");
        return;
    }

    readName(patients[patientCount].name, NAME_LENGTH);
    age = readInteger("Enter patient age: ");
    if (age < 0 || age > 120) {
        printf("Please enter an age between 0 and 120. Patient not added.\n");
        return;
    }

    index = patientCount;
    patients[index].id = id;
    patients[index].age = age;
    patients[index].bedAllocated = 0;
    patients[index].ward = 0;
    patients[index].bed = 0;
    patientCount++;

    if (findFreeBed(&ward, &bed)) {
        beds[ward][bed] = index;
        patients[index].bedAllocated = 1;
        patients[index].ward = ward + 1;
        patients[index].bed = bed + 1;
        printf("Bed allocated successfully! Ward %d, Bed %d.\n", ward + 1, bed + 1);
    } else if (enqueue(index)) {
        printf("All beds are occupied. Patient added to the waiting queue.\n");
    } else {
        patients[index].bedAllocated = 2;
        printf("Waiting queue is full. Patient record was not kept.\n");
    }
}

void displayBeds(void) {
    int i, j, index;
    printf("\n========== HOSPITAL BED STATUS ==========\n");
    for (i = 0; i < WARDS; i++) {
        printf("Ward %d: ", i + 1);
        for (j = 0; j < BEDS_PER_WARD; j++) {
            index = beds[i][j];
            if (index == -1) {
                printf("[Bed %d: EMPTY] ", j + 1);
            } else {
                printf("[Bed %d: %s, ID %d] ", j + 1,
                       patients[index].name, patients[index].id);
            }
        }
        printf("\n");
    }
}

void displayWaitingQueue(void) {
    int i, position;
    printf("\n========== WAITING QUEUE (FIFO) ==========\n");
    if (queueCount == 0) {
        printf("No patients are waiting.\n");
        return;
    }
    for (i = 0; i < queueCount; i++) {
        position = (front + i) % MAX_PATIENTS;
        printf("%d. %s (ID: %d)\n", i + 1,
               patients[waitingQueue[position]].name,
               patients[waitingQueue[position]].id);
    }
}

void searchPatient(void) {
    int id, index;
    id = readInteger("Enter patient ID to search: ");
    index = searchPatientIndex(id);

    if (index == -1 || patients[index].bedAllocated == 2) {
        printf("Patient record not found.\n");
        return;
    }

    printf("\nPatient found!\n");
    printf("Patient ID : %d\n", patients[index].id);
    printf("Name       : %s\n", patients[index].name);
    printf("Age        : %d\n", patients[index].age);
    if (patients[index].bedAllocated == 1) {
        printf("Status     : Admitted\n");
        printf("Ward       : %d\n", patients[index].ward);
        printf("Bed        : %d\n", patients[index].bed);
    } else {
        printf("Status     : Waiting for a bed\n");
    }
}

void dischargePatient(void) {
    int id, index, i, j;
    id = readInteger("Enter patient ID to discharge: ");
    index = searchPatientIndex(id);

    if (index == -1 || patients[index].bedAllocated == 2) {
        printf("Active patient record not found.\n");
        return;
    }
    if (patients[index].bedAllocated == 0) {
        printf("This patient is in the waiting queue, not admitted.\n");
        printf("This simple version only discharges admitted patients.\n");
        return;
    }

    for (i = 0; i < WARDS; i++) {
        for (j = 0; j < BEDS_PER_WARD; j++) {
            if (beds[i][j] == index) {
                beds[i][j] = -1;
                break;
            }
        }
    }

    patients[index].bedAllocated = 2;
    printf("Patient %s (ID: %d) discharged successfully.\n",
           patients[index].name, patients[index].id);
    allocateNextWaitingPatient();
}

void displayAllPatients(void) {
    int i;
    printf("\n========== PATIENT RECORDS ==========\n");
    if (patientCount == 0) {
        printf("No patient records available.\n");
        return;
    }
    for (i = 0; i < patientCount; i++) {
        if (patients[i].bedAllocated == 2) {
            continue;
        }
        printf("ID: %d | Name: %s | Age: %d | ",
               patients[i].id, patients[i].name, patients[i].age);
        if (patients[i].bedAllocated == 1) {
            printf("Admitted | Ward: %d | Bed: %d\n",
                   patients[i].ward, patients[i].bed);
        } else {
            printf("Waiting for bed\n");
        }
    }
}

void showMenu(void) {
    printf("\n\n===========================================\n");
    printf("       HOSPITAL BED ALLOCATION SYSTEM\n");
    printf("===========================================\n");
    printf("1. Add / Admit Patient\n");
    printf("2. Display Bed Status\n");
    printf("3. Display Waiting Queue\n");
    printf("4. Search Patient\n");
    printf("5. Discharge Patient\n");
    printf("6. Display All Active Patients\n");
    printf("0. Exit\n");
    printf("===========================================\n");
}

int main(void) {
    int choice;
    initializeBeds();
    printf("Welcome to the Hospital Bed Allocation System!\n");

    do {
        showMenu();
        choice = readInteger("Enter your choice: ");
        switch (choice) {
            case 1: addPatient(); break;
            case 2: displayBeds(); break;
            case 3: displayWaitingQueue(); break;
            case 4: searchPatient(); break;
            case 5: dischargePatient(); break;
            case 6: displayAllPatients(); break;
            case 0: printf("Thank you for using the system. Goodbye!\n"); break;
            default: printf("Invalid choice. Please select from the menu.\n");
        }
    } while (choice != 0);

    return 0;
}
