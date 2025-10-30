#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Attendance {
    int studentID;
    char date[15];
    char status[10]; // Present or Absent
    struct Attendance *next;
} Attendance;

Attendance *head = NULL;

// Function to add attendance record
void addRecord(int id, char date[], char status[]) {
    Attendance *newNode = (Attendance *)malloc(sizeof(Attendance));
    newNode->studentID = id;
    strcpy(newNode->date, date);
    strcpy(newNode->status, status);
    newNode->next = NULL;

    if (head == NULL)
        head = newNode;
    else {
        Attendance *temp = head;
        while (temp->next != NULL)
            temp = temp->next;
        temp->next = newNode;
    }
    printf("✅ Record added successfully!\n");
}

// Function to delete a record
void deleteRecord(int id, char date[]) {
    Attendance *temp = head, *prev = NULL;
    while (temp != NULL) {
        if (temp->studentID == id && strcmp(temp->date, date) == 0) {
            if (prev == NULL)
                head = temp->next;
            else
                prev->next = temp->next;
            free(temp);
            printf("🗑️ Record deleted successfully!\n");
            return;
        }
        prev = temp;
        temp = temp->next;
    }
    printf("⚠️ Record not found!\n");
}

// Function to search record
void searchRecord(int id, char date[]) {
    Attendance *temp = head;
    while (temp != NULL) {
        if (temp->studentID == id && strcmp(temp->date, date) == 0) {
            printf("\nRecord Found:\n");
            printf("Student ID: %d | Date: %s | Status: %s\n",
                   temp->studentID, temp->date, temp->status);
            return;
        }
        temp = temp->next;
    }
    printf("⚠️ Record not found!\n");
}

// Display attendance for a specific date
void displayByDate(char date[]) {
    Attendance *temp = head;
    int found = 0;
    printf("\nAttendance on %s:\n", date);
    while (temp != NULL) {
        if (strcmp(temp->date, date) == 0) {
            printf("Student ID: %d | Status: %s\n", temp->studentID, temp->status);
            found = 1;
        }
        temp = temp->next;
    }
    if (!found)
        printf("No records found for this date.\n");
}

// Reverse display of attendance records
void reverseDisplay(Attendance *node) {
    if (node == NULL)
        return;
    reverseDisplay(node->next);
    printf("Student ID: %d | Date: %s | Status: %s\n",
           node->studentID, node->date, node->status);
}

// Clone attendance list
Attendance *cloneList() {
    if (head == NULL)
        return NULL;

    Attendance *cloneHead = NULL, *cloneTail = NULL, *temp = head;

    while (temp != NULL) {
        Attendance *newNode = (Attendance *)malloc(sizeof(Attendance));
        newNode->studentID = temp->studentID;
        strcpy(newNode->date, temp->date);
        strcpy(newNode->status, temp->status);
        newNode->next = NULL;

        if (cloneHead == NULL)
            cloneHead = cloneTail = newNode;
        else {
            cloneTail->next = newNode;
            cloneTail = newNode;
        }
        temp = temp->next;
    }
    printf("✅ Attendance list cloned successfully!\n");
    return cloneHead;
}

void displayAll() {
    Attendance *temp = head;
    if (temp == NULL) {
        printf("⚠️ No records to display!\n");
        return;
    }
    printf("\nAll Attendance Records:\n");
    while (temp != NULL) {
        printf("Student ID: %d | Date: %s | Status: %s\n",
               temp->studentID, temp->date, temp->status);
        temp = temp->next;
    }
}

int main() {
    int choice, id;
    char date[15], status[10];
    Attendance *clonedList = NULL;

    while (1) {
        printf("\n===== STUDENT ATTENDANCE MONITORING SYSTEM =====\n");
        printf("1. Add Attendance Record\n");
        printf("2. Delete Attendance Record\n");
        printf("3. Search Attendance Record\n");
        printf("4. Display Attendance for a Date\n");
        printf("5. Display All Records\n");
        printf("6. Reverse Display\n");
        printf("7. Clone Attendance List\n");
        printf("8. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("Enter Student ID: ");
            scanf("%d", &id);
            printf("Enter Date (DD-MM-YYYY): ");
            scanf("%s", date);
            printf("Enter Status (Present/Absent): ");
            scanf("%s", status);
            addRecord(id, date, status);
            break;
        case 2:
            printf("Enter Student ID to delete: ");
            scanf("%d", &id);
            printf("Enter Date: ");
            scanf("%s", date);
            deleteRecord(id, date);
            break;
        case 3:
            printf("Enter Student ID to search: ");
            scanf("%d", &id);
            printf("Enter Date: ");
            scanf("%s", date);
            searchRecord(id, date);
            break;
        case 4:
            printf("Enter Date to display attendance: ");
            scanf("%s", date);
            displayByDate(date);
            break;
        case 5:
            displayAll();
            break;
        case 6:
            printf("\nReversed Attendance Records:\n");
            reverseDisplay(head);
            break;
        case 7:
            clonedList = cloneList();
            break;
        case 8:
            printf("👋 Exiting... Thank you!\n");
            exit(0);
        default:
            printf("⚠️ Invalid choice! Try again.\n");
        }
    }

    return 0;
}
