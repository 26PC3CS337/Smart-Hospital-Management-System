#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 500
#define FILE_NAME "patients.dat"

typedef struct {
    int id;
    char name[50];
    int age;
    char gender[10];
    char disease[50];
    char doctor[50];
    char phone[20];
    float bill;
} Patient;

Patient patients[MAX];
int count = 0;
int nextID = 1001;

void loadData() {
    FILE *fp = fopen(FILE_NAME, "rb");

    if (fp != NULL) {
        count = fread(patients, sizeof(Patient), MAX, fp);
        fclose(fp);

        for (int i = 0; i < count; i++) {
            if (patients[i].id >= nextID)
                nextID = patients[i].id + 1;
        }
    }
}

void saveData() {
    FILE *fp = fopen(FILE_NAME, "wb");

    if (fp == NULL) {
        printf("\nError saving records!\n");
        return;
    }

    fwrite(patients, sizeof(Patient), count, fp);
    fclose(fp);
}

void registerPatient() {
    if (count >= MAX) {
        printf("\nPatient storage is full!\n");
        return;
    }

    Patient p;

    p.id = nextID++;

    printf("\nEnter Patient Name: ");
    scanf(" %49[^\n]", p.name);

    printf("Enter Age: ");
    if (scanf("%d", &p.age) != 1 || p.age <= 0 || p.age > 120) {
        printf("Invalid age!\n");
        return;
    }

    printf("Enter Gender: ");
    scanf(" %9s", p.gender);

    printf("Enter Phone Number: ");
    scanf(" %19s", p.phone);

    printf("Enter Disease: ");
    scanf(" %49[^\n]", p.disease);

    printf("Enter Doctor Name: ");
    scanf(" %49[^\n]", p.doctor);

    printf("Enter Medical Bill Amount: ");
    if (scanf("%f", &p.bill) != 1 || p.bill < 0) {
        printf("Invalid bill amount!\n");
        return;
    }

    patients[count++] = p;
    saveData();

    printf("\nPatient Registered Successfully!\n");
    printf("Patient ID: %d\n", p.id);
}

void viewPatients() {
    if (count == 0) {
        printf("\nNo patient records found!\n");
        return;
    }

    printf("\n========== PATIENT RECORDS ==========\n");

    for (int i = 0; i < count; i++) {
        printf("\nPatient ID : %d", patients[i].id);
        printf("\nName       : %s", patients[i].name);
        printf("\nAge        : %d", patients[i].age);
        printf("\nGender     : %s", patients[i].gender);
        printf("\nPhone      : %s", patients[i].phone);
        printf("\nDisease    : %s", patients[i].disease);
        printf("\nDoctor     : %s", patients[i].doctor);
        printf("\nBill       : Rs. %.2f\n", patients[i].bill);
    }
}

void searchPatient() {
    int id, found = 0;

    printf("\nEnter Patient ID: ");
    if (scanf("%d", &id) != 1) {
        printf("Invalid ID!\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        if (patients[i].id == id) {
            printf("\nPatient Found!\n");
            printf("Name    : %s\n", patients[i].name);
            printf("Age     : %d\n", patients[i].age);
            printf("Gender  : %s\n", patients[i].gender);
            printf("Phone   : %s\n", patients[i].phone);
            printf("Disease : %s\n", patients[i].disease);
            printf("Doctor  : %s\n", patients[i].doctor);
            printf("Bill    : Rs. %.2f\n", patients[i].bill);
            found = 1;
            break;
        }
    }

    if (!found)
        printf("\nPatient Not Found!\n");
}

void updatePatient() {
    int id, found = 0;

    printf("\nEnter Patient ID to Update: ");
    if (scanf("%d", &id) != 1) {
        printf("Invalid ID!\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        if (patients[i].id == id) {
            printf("\nEnter New Patient Name: ");
            scanf(" %49[^\n]", patients[i].name);

            printf("Enter New Age: ");
            if (scanf("%d", &patients[i].age) != 1 ||
                patients[i].age <= 0 || patients[i].age > 120) {
                printf("Invalid age!\n");
                return;
            }

            printf("Enter New Gender: ");
            scanf(" %9s", patients[i].gender);

            printf("Enter New Phone: ");
            scanf(" %19s", patients[i].phone);

            printf("Enter New Disease: ");
            scanf(" %49[^\n]", patients[i].disease);

            printf("Enter Doctor Name: ");
            scanf(" %49[^\n]", patients[i].doctor);

            printf("Enter Bill Amount: ");
            if (scanf("%f", &patients[i].bill) != 1 ||
                patients[i].bill < 0) {
                printf("Invalid bill!\n");
                return;
            }

            saveData();
            printf("\nPatient Details Updated Successfully!\n");
            found = 1;
            break;
        }
    }

    if (!found)
        printf("\nPatient Not Found!\n");
}

void deletePatient() {
    int id, found = 0;

    printf("\nEnter Patient ID to Delete: ");
    if (scanf("%d", &id) != 1) {
        printf("Invalid ID!\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        if (patients[i].id == id) {
            for (int j = i; j < count - 1; j++)
                patients[j] = patients[j + 1];

            count--;
            saveData();

            printf("\nPatient Record Deleted Successfully!\n");
            found = 1;
            break;
        }
    }

    if (!found)
        printf("\nPatient Not Found!\n");
}

void doctorDetails() {
    printf("\n========== HOSPITAL DOCTORS ==========\n");
    printf("\n1. Dr. Ravi Kumar - Cardiologist");
    printf("\n2. Dr. Priya Sharma - Dermatologist");
    printf("\n3. Dr. Suresh - General Physician");
    printf("\n4. Dr. Anjali - Pediatrician");
    printf("\n5. Dr. Kiran - Orthopedic");
    printf("\n=====================================\n");
}

void bookAppointment() {
    int id, found = 0;
    char date[20];
    char time[20];

    printf("\nEnter Patient ID: ");
    if (scanf("%d", &id) != 1) {
        printf("Invalid ID!\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        if (patients[i].id == id) {
            printf("Enter Appointment Date (DD-MM-YYYY): ");
            scanf("%19s", date);

            printf("Enter Appointment Time: ");
            scanf("%19s", time);

            printf("\nAppointment Booked Successfully!\n");
            printf("Patient: %s\n", patients[i].name);
            printf("Doctor : %s\n", patients[i].doctor);
            printf("Date   : %s\n", date);
            printf("Time   : %s\n", time);

            found = 1;
            break;
        }
    }

    if (!found)
        printf("\nPatient Not Found! Register First.\n");
}

void generateBill() {
    int id, found = 0;

    printf("\nEnter Patient ID: ");
    if (scanf("%d", &id) != 1) {
        printf("Invalid ID!\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        if (patients[i].id == id) {
            printf("\n========== HOSPITAL BILL ==========\n");
            printf("Patient ID : %d\n", patients[i].id);
            printf("Patient    : %s\n", patients[i].name);
            printf("Doctor     : %s\n", patients[i].doctor);
            printf("Disease    : %s\n", patients[i].disease);
            printf("-----------------------------------\n");
            printf("Total Bill : Rs. %.2f\n", patients[i].bill);
            printf("===================================\n");

            found = 1;
            break;
        }
    }

    if (!found)
        printf("\nPatient Not Found!\n");
}

void hospitalDashboard() {
    float totalBills = 0;

    for (int i = 0; i < count; i++)
        totalBills += patients[i].bill;

    printf("\n========== HOSPITAL DASHBOARD ==========\n");
    printf("Total Registered Patients : %d\n", count);
    printf("Total Bill Amount         : Rs. %.2f\n",
           totalBills);
    printf("========================================\n");
}

int main() {
    int choice;

    loadData();

    do {
        printf("\n\n");
        printf("====================================\n");
        printf("   SMART HOSPITAL MANAGEMENT SYSTEM\n");
        printf("====================================\n");
        printf("1. Register Patient\n");
        printf("2. View All Patients\n");
        printf("3. Search Patient\n");
        printf("4. Update Patient Details\n");
        printf("5. Delete Patient Record\n");
        printf("6. View Doctor Details\n");
        printf("7. Book Appointment\n");
        printf("8. Generate Medical Bill\n");
        printf("9. Hospital Dashboard\n");
        printf("10. Exit\n");
        printf("====================================\n");
        printf("Enter Your Choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("\nInvalid input!\n");
            break;
        }

        switch (choice) {
            case 1:
                registerPatient();
                break;

            case 2:
                viewPatients();
                break;

            case 3:
                searchPatient();
                break;

            case 4:
                updatePatient();
                break;

            case 5:
                deletePatient();
                break;

            case 6:
                doctorDetails();
                break;

            case 7:
                bookAppointment();
                break;

            case 8:
                generateBill();
                break;

            case 9:
                hospitalDashboard();
                break;

            case 10:
                printf("\nThank You for Using Hospital Management System!\n");
                break;

            default:
                printf("\nInvalid Choice! Please Try Again.\n");
        }

    } while (choice != 10);

    return 0;
}