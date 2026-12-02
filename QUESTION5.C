#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

struct Seat {
    char *studentName;
    char rollNumber[15];
    char seatNumber[12];
    int hallNumber;
};

int isValidRoll(const char *roll)
{
    int len = strlen(roll);

    if (len < 6 || len > 12)
        return 0;

    for(int i = 0; i < len; i++){
        if(!isalnum((unsigned char)roll[i]))
            return 0;
    }

    return 1;
}

int compareIgnoreCase(char a[], char b[])
{
    for(int i = 0; a[i] && b[i]; i++){
        if(tolower((unsigned char)a[i]) !=
            tolower((unsigned char)b[i]))
            return 0;
    }

    return a[strlen(b)] == '\0' &&
           b[strlen(a)] == '\0';
}

void sortStudents(struct Seat s[], int n)
{
    struct Seat temp;

    for(int i = 0; i < n - 1; i++) {
        for(int j = i + 1; j < n; j++) {
            if(strcmp(s[i].rollNumber,
                       s[j].rollNumber) > 0) {
                temp = s[i];
                s[i] = s[j];
                s[j] = temp;
            }
        }
    }
}

void generateSeats(struct Seat s[], int n, int capacity)
{
    for (int i = 0; i < n; i++) {
        s[i].hallNumber = i / capacity + 1;

        int seat = i % capacity + 1;

        sprintf(s[i].seatNumber, "H%d-S%02d",
                s[i].hallNumber, seat);
    }
}

int main()
{
    struct Seat *s;
    int n = 0, capacity, choice;
    char roll[15], name[100];

    printf("Enter hall capacity: ");
    scanf("%d", &capacity);

    if(capacity <= 0){
        printf("Invalid capacity!");
        return 0;
    }

    s = (struct Seat *)malloc(sizeof(struct Seat));

    if(s == NULL){
        printf("Memory allocation failed!");
        return 0;
    }

    do{
        printf("\n===== STUDENT EXAM SEATING =====\n");
        printf("1. Add Student\n");
        printf("2. Remove Student\n");
        printf("3. Search Student\n");
        printf("4. Display Seating Plan\n");
        printf("5. Exit\n");

        printf("Enter choice: ");
        scanf("%d", &choice);

        if(choice == 1){

            printf("Enter student name: ");
            scanf(" %99[^\n]", name);

            printf("Enter roll number: ");
            scanf("%14s", roll);

            if(!isValidRoll(roll)){
                printf("Invalid roll number!\n");
                continue;
            }

            int duplicate = 0;

            for(int i = 0; i < n; i++){
                if (compareIgnoreCase(s[i].rollNumber, roll)) {
                    duplicate = 1;
                    break;
                }
            }

            if(duplicate){
                printf("Duplicate roll number!\n");
                continue;
            }

            struct Seat *temp;

            temp = (struct Seat *)realloc(
                s, (n + 1) * sizeof(struct Seat));

            if(temp == NULL){
                printf("Memory allocation failed!\n");
                continue;
            }

            s = temp;

            s[n].studentName =
                (char *)malloc(strlen(name) + 1);

            if(s[n].studentName == NULL){
                printf("Memory allocation failed!\n");
                continue;
            }

            strcpy(s[n].studentName, name);
            strcpy(s[n].rollNumber, roll);

            n++;

            sortStudents(s, n);
            generateSeats(s, n, capacity);

            printf("Student added successfully!\n");
        }

        else if(choice == 2){

            printf("Enter roll number to remove: ");
            scanf("%14s", roll);

            int found = -1;

            for(int i = 0; i < n; i++){
                if (compareIgnoreCase(s[i].rollNumber, roll)) {
                    found = i;
                    break;
                }
            }

            if(found == -1){
                printf("Student not found!\n");
            }
            else{
                free(s[found].studentName);

                for (int i = found; i < n - 1; i++) {
                    s[i] = s[i + 1];
                }

                n--;

                if(n > 0){
                    struct Seat *temp = realloc(
                        s, n * sizeof(struct Seat));

                    if (temp != NULL)
                        s = temp;

                    generateSeats(s, n, capacity);
                }

                printf("Student removed successfully!\n");
            }
        }

        else if(choice == 3){

            printf("Enter roll number to search: ");
            scanf("%14s", roll);

            int found = 0;

            for(int i = 0; i < n; i++){
                if(compareIgnoreCase(s[i].rollNumber, roll)){

                    printf("\nStudent Name: %s\n",
                           s[i].studentName);

                    printf("Roll Number: %s\n",
                           s[i].rollNumber);

                    printf("Seat Number: %s\n",
                           s[i].seatNumber);

                    printf("Hall Number: %d\n",
                           s[i].hallNumber);

                    found = 1;
                    break;
                }
            }

            if(!found){
                printf("Student not found!\n");
            }
        }

        else if(choice == 4){

            sortStudents(s, n);
            generateSeats(s, n, capacity);

            printf("\n===== FINAL SEATING PLAN =====\n");

            for (int i = 0; i < n; i++) {

                if(i == 0 ||
                    s[i].hallNumber != s[i - 1].hallNumber) {
                    printf("\nHall %d:\n", s[i].hallNumber);
                }

                printf("Name: %s | Roll: %s | Seat: %s\n",
                       s[i].studentName,
                       s[i].rollNumber,
                       s[i].seatNumber);
            }

            if(n == 0)
                printf("No students registered.\n");
        }

        else if(choice == 5){
            printf("Exiting program...\n");
        }

        else{
            printf("Invalid choice!\n");
        }

    } while (choice != 5);

    for(int i = 0; i < n; i++){
        free(s[i].studentName);
    }

    free(s);

    return 0;
}