#include <stdio.h>
#include <stdlib.h>

struct Gate {
    int gateID;
    int entries;
    int exits;
    int isOpen;
};

int main()
{
    struct Gate *g = NULL;
    int n = 0, choice;
    int capacity;

    printf("Enter maximum venue capacity: ");
    scanf("%d", &capacity);

    if (capacity <= 0) {
        printf("Invalid capacity!");
        return 0;
    }

    int initial;

    printf("Enter number of initial gates: ");
    scanf("%d", &initial);

    if (initial <= 0) {
        printf("Invalid number of gates!");
        return 0;
    }

    g = (struct Gate *)malloc(initial * sizeof(struct Gate));

    if (g == NULL) {
        printf("Memory allocation failed!");
        return 0;
    }

    n = initial;

    for (int i = 0; i < n; i++) {

        g[i].gateID = i + 1;
        g[i].entries = 0;
        g[i].exits = 0;
        g[i].isOpen = 1;
    }

    do {

        printf("\n===== EVENT ATTENDANCE SYSTEM =====\n");
        printf("1. Record Entry\n");
        printf("2. Record Exit\n");
        printf("3. Add New Gate\n");
        printf("4. Open/Close Gate\n");
        printf("5. Display Attendance Report\n");
        printf("6. Exit\n");

        printf("Enter choice: ");
        scanf("%d", &choice);

        if (choice == 1) {

            int id, people;

            printf("Enter Gate ID: ");
            scanf("%d", &id);

            int index = -1;

            for (int i = 0; i < n; i++) {
                if (g[i].gateID == id) {
                    index = i;
                    break;
                }
            }

            if (index == -1) {
                printf("Gate not found!\n");
                continue;
            }

            if (g[index].isOpen == 0) {
                printf("Gate is closed!\n");
                continue;
            }

            printf("Enter number of people entering: ");
            scanf("%d", &people);

            if (people <= 0) {
                printf("Invalid number!\n");
                continue;
            }

            int totalEntries = 0;
            int totalExits = 0;

            for (int i = 0; i < n; i++) {
                totalEntries += g[i].entries;
                totalExits += g[i].exits;
            }

            int inside = totalEntries - totalExits;

            if (inside + people > capacity) {
                printf("Error! Maximum capacity exceeded.\n");
                continue;
            }

            g[index].entries += people;

            inside += people;

            printf("Entry recorded successfully!\n");
            printf("People currently inside: %d\n", inside);

            if (inside >= capacity * 0.90) {
                printf("WARNING! Venue reached 90%% capacity!\n");
            }
        }

        else if (choice == 2) {

            int id, people;

            printf("Enter Gate ID: ");
            scanf("%d", &id);

            int index = -1;

            for (int i = 0; i < n; i++) {
                if (g[i].gateID == id) {
                    index = i;
                    break;
                }
            }

            if (index == -1) {
                printf("Gate not found!\n");
                continue;
            }

            if (g[index].isOpen == 0) {
                printf("Gate is closed!\n");
                continue;
            }

            printf("Enter number of people exiting: ");
            scanf("%d", &people);

            if (people <= 0) {
                printf("Invalid number!\n");
                continue;
            }

            int totalEntries = 0;
            int totalExits = 0;

            for (int i = 0; i < n; i++) {
                totalEntries += g[i].entries;
                totalExits += g[i].exits;
            }

            int inside = totalEntries - totalExits;

            if (people > inside) {
                printf("Error! Not enough people inside.\n");
                continue;
            }

            g[index].exits += people;

            inside -= people;

            printf("Exit recorded successfully!\n");
            printf("People currently inside: %d\n", inside);
        }

        else if (choice == 3) {

            struct Gate *temp;

            temp = (struct Gate *)realloc(
                g, (n + 1) * sizeof(struct Gate));

            if (temp == NULL) {
                printf("Memory allocation failed!\n");
                continue;
            }

            g = temp;

            g[n].gateID = n + 1;
            g[n].entries = 0;
            g[n].exits = 0;
            g[n].isOpen = 1;

            printf("New Gate ID: %d\n", g[n].gateID);

            n++;

            printf("Gate added successfully!\n");
        }

        else if (choice == 4) {

            int id;

            printf("Enter Gate ID: ");
            scanf("%d", &id);

            int found = 0;

            for (int i = 0; i < n; i++) {

                if (g[i].gateID == id) {

                    g[i].isOpen = !g[i].isOpen;

                    if (g[i].isOpen)
                        printf("Gate opened!\n");
                    else
                        printf("Gate closed!\n");

                    found = 1;
                    break;
                }
            }

            if (!found)
                printf("Gate not found!\n");
        }

        else if (choice == 5) {

            int totalEntries = 0;
            int totalExits = 0;
            int highest = 0;

            struct Gate *temp;

            temp = (struct Gate *)malloc(n * sizeof(struct Gate));

            if (temp == NULL) {
                printf("Memory allocation failed!\n");
                continue;
            }

            for (int i = 0; i < n; i++) {

                totalEntries += g[i].entries;
                totalExits += g[i].exits;

                temp[i] = g[i];

                if (g[i].entries > g[highest].entries)
                    highest = i;
            }

            int inside = totalEntries - totalExits;

            printf("\n===== ATTENDANCE REPORT =====\n");

            printf("Total Entries: %d\n", totalEntries);
            printf("Total Exits: %d\n", totalExits);
            printf("People Currently Inside: %d\n", inside);
            printf("Maximum Capacity: %d\n", capacity);

            printf("\nGate With Highest Attendance: %d\n",
                   g[highest].gateID);

            printf("Highest Attendance: %d\n",
                   g[highest].entries);

            printf("\n===== GATE DETAILS =====\n");

            for (int i = 0; i < n; i++) {

                float percentage = 0;

                if (totalEntries > 0) {
                    percentage =
                        (float)g[i].entries / totalEntries * 100;
                }

                printf("\nGate ID: %d\n", g[i].gateID);
                printf("Entries: %d\n", g[i].entries);
                printf("Exits: %d\n", g[i].exits);
                printf("Attendance Share: %.2f%%\n", percentage);

                printf("Status: %s\n",
                       g[i].isOpen ? "Open" : "Closed");
            }

            // Sort gates by attendance (highest first)

            for (int i = 0; i < n - 1; i++) {

                for (int j = i + 1; j < n; j++) {

                    if (temp[i].entries < temp[j].entries) {

                        struct Gate swap = temp[i];
                        temp[i] = temp[j];
                        temp[j] = swap;
                    }
                }
            }

            printf("\n===== SORTED GATES =====\n");

            for (int i = 0; i < n; i++) {

                printf("Gate %d | Attendance: %d\n",
                       temp[i].gateID,
                       temp[i].entries);
            }

            free(temp);
        }

        else if (choice == 6) {
            printf("Exiting program...\n");
        }

        else {
            printf("Invalid choice!\n");
        }

    } while (choice != 6);

    free(g);

    return 0;
}