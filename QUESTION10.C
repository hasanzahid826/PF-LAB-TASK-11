#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

struct Date {
    int month;
    int year;
};

struct Medicine {
    char medicineName[40];
    int quantityAvailable;
    float unitPrice;
    int reorderLevel;
    struct Date expiry;
};

int compareIgnoreCase(char a[], char b[])
{
    int i = 0;

    while (a[i] != '\0' && b[i] != '\0') {

        if (tolower((unsigned char)a[i]) !=
            tolower((unsigned char)b[i])) {
            return 0;
        }

        i++;
    }

    return a[i] == '\0' && b[i] == '\0';
}

int main()
{
    struct Medicine *m = NULL;

    int n = 0, choice;

    int currentMonth, currentYear;

    printf("Enter current month (1-12): ");
    scanf("%d", &currentMonth);

    printf("Enter current year: ");
    scanf("%d", &currentYear);

    if (currentMonth < 1 || currentMonth > 12 ||
        currentYear < 1) {
        printf("Invalid date!");
        return 0;
    }

    do {

        printf("\n===== MEDICINE INVENTORY SYSTEM =====\n");

        printf("1. Add Medicine\n");
        printf("2. Remove Medicine\n");
        printf("3. Sell Medicine\n");
        printf("4. Restock Medicine\n");
        printf("5. Display Inventory Value\n");
        printf("6. Display Low Stock Medicines\n");
        printf("7. Display Expired Medicines\n");
        printf("8. Display Medicines Expiring Soon\n");
        printf("9. Highest Stock Value Medicine\n");
        printf("10. Search Medicine\n");
        printf("11. Display Complete Inventory\n");
        printf("12. Exit\n");

        printf("Enter choice: ");
        scanf("%d", &choice);

        if (choice == 1) {

            struct Medicine *temp;

            char name[40];
            int duplicate = 0;

            printf("Enter Medicine Name: ");
            scanf(" %39[^\n]", name);

            for (int i = 0; i < n; i++) {

                if (compareIgnoreCase(m[i].medicineName, name)) {
                    duplicate = 1;
                    break;
                }
            }

            if (duplicate) {
                printf("Medicine already exists!\n");
                continue;
            }

            temp = (struct Medicine *)realloc(
                m, (n + 1) * sizeof(struct Medicine));

            if (temp == NULL) {
                printf("Memory allocation failed!\n");
                continue;
            }

            m = temp;

            strcpy(m[n].medicineName, name);

            printf("Enter Quantity: ");
            scanf("%d", &m[n].quantityAvailable);

            printf("Enter Unit Price: ");
            scanf("%f", &m[n].unitPrice);

            printf("Enter Reorder Level: ");
            scanf("%d", &m[n].reorderLevel);

            printf("Enter Expiry Month (1-12): ");
            scanf("%d", &m[n].expiry.month);

            printf("Enter Expiry Year: ");
            scanf("%d", &m[n].expiry.year);

            if (m[n].quantityAvailable < 0 ||
                m[n].unitPrice < 0 ||
                m[n].reorderLevel < 0 ||
                m[n].expiry.month < 1 ||
                m[n].expiry.month > 12 ||
                m[n].expiry.year < 1) {

                printf("Invalid medicine information!\n");
                continue;
            }

            n++;

            printf("Medicine added successfully!\n");
        }

        else if (choice == 2) {

            char name[40];
            int found = -1;

            printf("Enter Medicine Name to Remove: ");
            scanf(" %39[^\n]", name);

            for (int i = 0; i < n; i++) {

                if (compareIgnoreCase(m[i].medicineName, name)) {
                    found = i;
                    break;
                }
            }

            if (found == -1) {
                printf("Medicine not found!\n");
            }

            else {

                for (int i = found; i < n - 1; i++) {
                    m[i] = m[i + 1];
                }

                n--;

                if (n == 0) {
                    free(m);
                    m = NULL;
                }
                else {
                    struct Medicine *temp =
                        (struct Medicine *)realloc(
                            m, n * sizeof(struct Medicine));

                    if (temp != NULL)
                        m = temp;
                }

                printf("Medicine removed successfully!\n");
            }
        }

        else if (choice == 3) {

            char name[40];
            int quantity, found = -1;

            printf("Enter Medicine Name: ");
            scanf(" %39[^\n]", name);

            for (int i = 0; i < n; i++) {

                if (compareIgnoreCase(m[i].medicineName, name)) {
                    found = i;
                    break;
                }
            }

            if (found == -1) {
                printf("Medicine not found!\n");
                continue;
            }

            printf("Available Quantity: %d\n",
                   m[found].quantityAvailable);

            printf("Enter Quantity to Sell: ");
            scanf("%d", &quantity);

            if (quantity <= 0 ||
                quantity > m[found].quantityAvailable) {

                printf("Not enough stock available!\n");
                continue;
            }

            float bill = quantity * m[found].unitPrice;

            m[found].quantityAvailable -= quantity;

            printf("\n===== SALES BILL =====\n");
            printf("Medicine: %s\n", m[found].medicineName);
            printf("Quantity Sold: %d\n", quantity);
            printf("Unit Price: Rs. %.2f\n", m[found].unitPrice);
            printf("Total Bill: Rs. %.2f\n", bill);

            printf("Sale successful!\n");
        }

        else if (choice == 4) {

            char name[40];
            int quantity, found = -1;

            printf("Enter Medicine Name: ");
            scanf(" %39[^\n]", name);

            for (int i = 0; i < n; i++) {

                if (compareIgnoreCase(m[i].medicineName, name)) {
                    found = i;
                    break;
                }
            }

            if (found == -1) {
                printf("Medicine not found!\n");
                continue;
            }

            printf("Enter Quantity to Add: ");
            scanf("%d", &quantity);

            if (quantity <= 0) {
                printf("Invalid quantity!\n");
                continue;
            }

            m[found].quantityAvailable += quantity;

            printf("Stock updated successfully!\n");

            printf("New Quantity: %d\n",
                   m[found].quantityAvailable);
        }

        else if (choice == 5) {

            float totalValue = 0;

            for (int i = 0; i < n; i++) {

                totalValue +=
                    m[i].quantityAvailable * m[i].unitPrice;
            }

            printf("\nTotal Inventory Value: Rs. %.2f\n",
                   totalValue);
        }

        else if (choice == 6) {

            int found = 0;

            printf("\n===== LOW STOCK ALERT =====\n");

            for (int i = 0; i < n; i++) {

                if (m[i].quantityAvailable < m[i].reorderLevel) {

                    printf("Medicine: %s\n",
                           m[i].medicineName);

                    printf("Available: %d\n",
                           m[i].quantityAvailable);

                    printf("Reorder Level: %d\n",
                           m[i].reorderLevel);

                    found = 1;
                }
            }

            if (!found)
                printf("No low stock medicines!\n");
        }

        else if (choice == 7) {

            int found = 0;

            printf("\n===== EXPIRED MEDICINES =====\n");

            for (int i = 0; i < n; i++) {

                int expiryValue =
                    m[i].expiry.year * 12 +
                    m[i].expiry.month;

                int currentValue =
                    currentYear * 12 + currentMonth;

                if (expiryValue < currentValue) {

                    printf("%s - %02d/%d\n",
                           m[i].medicineName,
                           m[i].expiry.month,
                           m[i].expiry.year);

                    found = 1;
                }
            }

            if (!found)
                printf("No expired medicines!\n");
        }

        else if (choice == 8) {

            int found = 0;

            printf("\n===== EXPIRING WITHIN 3 MONTHS =====\n");

            for (int i = 0; i < n; i++) {

                int expiryValue =
                    m[i].expiry.year * 12 +
                    m[i].expiry.month;

                int currentValue =
                    currentYear * 12 + currentMonth;

                int difference = expiryValue - currentValue;

                if (difference >= 0 && difference <= 3) {

                    printf("Medicine: %s\n",
                           m[i].medicineName);

                    printf("Expiry: %02d/%d\n",
                           m[i].expiry.month,
                           m[i].expiry.year);

                    found = 1;
                }
            }

            if (!found)
                printf("No medicines expiring soon!\n");
        }

        else if (choice == 9) {

            if (n == 0) {
                printf("No medicines available!\n");
                continue;
            }

            int highest = 0;

            for (int i = 1; i < n; i++) {

                float value1 =
                    m[i].quantityAvailable * m[i].unitPrice;

                float value2 =
                    m[highest].quantityAvailable *
                    m[highest].unitPrice;

                if (value1 > value2)
                    highest = i;
            }

            printf("\n===== HIGHEST STOCK VALUE =====\n");

            printf("Medicine: %s\n",
                   m[highest].medicineName);

            printf("Stock Value: Rs. %.2f\n",
                   m[highest].quantityAvailable *
                   m[highest].unitPrice);
        }

        else if (choice == 10) {

            char name[40];
            int found = 0;

            printf("Enter Medicine Name to Search: ");
            scanf(" %39[^\n]", name);

            for (int i = 0; i < n; i++) {

                if (compareIgnoreCase(m[i].medicineName, name)) {

                    printf("\n===== MEDICINE DETAILS =====\n");

                    printf("Name: %s\n", m[i].medicineName);

                    printf("Quantity: %d\n",
                           m[i].quantityAvailable);

                    printf("Unit Price: Rs. %.2f\n",
                           m[i].unitPrice);

                    printf("Reorder Level: %d\n",
                           m[i].reorderLevel);

                    printf("Expiry: %02d/%d\n",
                           m[i].expiry.month,
                           m[i].expiry.year);

                    found = 1;
                    break;
                }
            }

            if (!found)
                printf("Medicine not found!\n");
        }

        else if (choice == 11 || choice == 12) {

            printf("\n===== COMPLETE INVENTORY =====\n");

            printf("%-20s %-10s %-12s %-12s %-12s\n",
                   "Medicine", "Quantity",
                   "Price", "Reorder", "Expiry");

            for (int i = 0; i < n; i++) {

                printf("%-20s %-10d %-12.2f %-12d %02d/%d\n",
                       m[i].medicineName,
                       m[i].quantityAvailable,
                       m[i].unitPrice,
                       m[i].reorderLevel,
                       m[i].expiry.month,
                       m[i].expiry.year);
            }

            if (n == 0)
                printf("Inventory is empty!\n");

            if (choice == 12)
                printf("\nExiting program...\n");
        }

        else {
            printf("Invalid choice!\n");
        }

    } while (choice != 12);

    free(m);

    return 0;
}