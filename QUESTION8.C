#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Rental {
    char customerName[50];
    char carType;
    int duration;
    char unit;
    float totalCost;
};

int main()
{
    struct Rental *r = NULL;

    int n = 0, choice;

    int economy = 5;
    int sedan = 5;
    int luxury = 5;

    float hourlyRate, dailyRate;
    float discount, tax, finalAmount;

    do {

        printf("\n===== CAR RENTAL SYSTEM =====\n");
        printf("1. Add New Rental\n");
        printf("2. Display All Invoices\n");
        printf("3. Display Daily Summary\n");
        printf("4. Exit\n");

        printf("Enter choice: ");
        scanf("%d", &choice);

        if (choice == 1) {

            struct Rental *temp;

            char name[50], type, unit;
            int duration;

            printf("Enter Customer Name: ");
            scanf(" %49[^\n]", name);

            printf("Enter Car Type (E/S/L): ");
            scanf(" %c", &type);

            if (type >= 'a' && type <= 'z')
                type = type - 32;

            if (type != 'E' && type != 'S' && type != 'L') {
                printf("Invalid car type!\n");
                continue;
            }

            if ((type == 'E' && economy == 0) ||
                (type == 'S' && sedan == 0) ||
                (type == 'L' && luxury == 0)) {

                printf("Sorry! No car available.\n");
                continue;
            }

            printf("Enter Duration: ");
            scanf("%d", &duration);

            if (duration <= 0) {
                printf("Invalid duration!\n");
                continue;
            }

            printf("Enter Unit (H for Hours, D for Days): ");
            scanf(" %c", &unit);

            if (unit >= 'a' && unit <= 'z')
                unit = unit - 32;

            if (unit != 'H' && unit != 'D') {
                printf("Invalid unit!\n");
                continue;
            }

            if (type == 'E') {
                hourlyRate = 500;
                dailyRate = 8000;
                economy--;
            }
            else if (type == 'S') {
                hourlyRate = 700;
                dailyRate = 11000;
                sedan--;
            }
            else {
                hourlyRate = 1200;
                dailyRate = 18000;
                luxury--;
            }

            int totalHours;

            if (unit == 'D')
                totalHours = duration * 24;
            else
                totalHours = duration;

            float rent;

            if (unit == 'D')
                rent = duration * dailyRate;
            else
                rent = duration * hourlyRate;

            if (totalHours > 168)
                discount = rent * 0.10;
            else if (totalHours > 72)
                discount = rent * 0.05;
            else
                discount = 0;

            float afterDiscount = rent - discount;

            tax = afterDiscount * 0.16;

            finalAmount = afterDiscount + tax;

            temp = (struct Rental *)realloc(
                r, (n + 1) * sizeof(struct Rental));

            if (temp == NULL) {
                printf("Memory allocation failed!\n");

                if (type == 'E') economy++;
                else if (type == 'S') sedan++;
                else luxury++;

                continue;
            }

            r = temp;

            strcpy(r[n].customerName, name);
            r[n].carType = type;
            r[n].duration = duration;
            r[n].unit = unit;
            r[n].totalCost = finalAmount;

            n++;

            printf("\n===== CUSTOMER INVOICE =====\n");
            printf("Customer Name: %s\n", name);
            printf("Car Type: %c\n", type);
            printf("Duration: %d %s\n",
                   duration,
                   unit == 'H' ? "Hours" : "Days");

            printf("Rental Cost: Rs. %.2f\n", rent);
            printf("Discount: Rs. %.2f\n", discount);
            printf("Sales Tax (16%%): Rs. %.2f\n", tax);
            printf("Final Amount: Rs. %.2f\n", finalAmount);

            printf("Rental successful!\n");
        }

        else if (choice == 2) {

            printf("\n===== ALL CUSTOMER INVOICES =====\n");

            for (int i = 0; i < n; i++) {

                printf("\nCustomer: %s\n",
                       r[i].customerName);

                printf("Car Type: %c\n",
                       r[i].carType);

                printf("Duration: %d %c\n",
                       r[i].duration, r[i].unit);

                printf("Total Amount: Rs. %.2f\n",
                       r[i].totalCost);
            }

            if (n == 0)
                printf("No rental records!\n");
        }

        else if (choice == 3) {

            if (n == 0) {
                printf("No rental records available!\n");
                continue;
            }

            float totalRevenue = 0;
            float totalHours = 0;

            float revenueE = 0;
            float revenueS = 0;
            float revenueL = 0;

            int maxIndex = 0;

            struct Rental *ptr = r;

            for (int i = 0; i < n; i++) {

                float hours;

                if (ptr->unit == 'D')
                    hours = ptr->duration * 24;
                else
                    hours = ptr->duration;

                totalHours += hours;

                totalRevenue += ptr->totalCost;

                if (ptr->totalCost > 0) {
                    if (ptr->carType == 'E')
                        revenueE += ptr->totalCost;

                    else if (ptr->carType == 'S')
                        revenueS += ptr->totalCost;

                    else
                        revenueL += ptr->totalCost;
                }

                if (hours >
                    (r[maxIndex].unit == 'D' ?
                     r[maxIndex].duration * 24 :
                     r[maxIndex].duration)) {

                    maxIndex = i;
                }

                ptr++;
            }

            printf("\n===== DAILY BUSINESS SUMMARY =====\n");

            printf("Total Customers: %d\n", n);

            printf("Total Rental Time: %.2f Hours\n",
                   totalHours);

            printf("Average Rental Duration: %.2f Hours\n",
                   totalHours / n);

            printf("Total Revenue: Rs. %.2f\n",
                   totalRevenue);

            printf("\nHighest Rental Duration:\n");

            printf("Customer: %s\n",
                   r[maxIndex].customerName);

            if (r[maxIndex].unit == 'D')
                printf("Duration: %d Hours\n",
                       r[maxIndex].duration * 24);
            else
                printf("Duration: %d Hours\n",
                       r[maxIndex].duration);

            printf("\n===== REVENUE BY CAR TYPE =====\n");

            printf("Economy Revenue: Rs. %.2f\n", revenueE);
            printf("Sedan Revenue: Rs. %.2f\n", revenueS);
            printf("Luxury Revenue: Rs. %.2f\n", revenueL);

            printf("\n===== AVAILABLE CARS =====\n");

            printf("Economy: %d\n", economy);
            printf("Sedan: %d\n", sedan);
            printf("Luxury: %d\n", luxury);
        }

        else if (choice == 4) {
            printf("Exiting program...\n");
        }

        else {
            printf("Invalid choice!\n");
        }

    } while (choice != 4);

    free(r);

    return 0;
}