#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Date {
    int day, month, year;
};

struct Checkout {
    char bookTitle[60];
    char memberID[10];
    struct Date checkoutTime;
    int returnDueDays;
    struct Date dueDate;
};

int isLeapYear(int year)
{
    return (year % 4 == 0 && year % 100 != 0) ||
           (year % 400 == 0);
}

int daysInMonth(int month, int year)
{
    int days[] = {31,28,31,30,31,30,31,31,30,31,30,31};

    if (month == 2 && isLeapYear(year))
        return 29;

    return days[month - 1];
}

int validDate(struct Date d)
{
    if (d.year < 1 || d.month < 1 || d.month > 12)
        return 0;

    if (d.day < 1 || d.day > daysInMonth(d.month, d.year))
        return 0;

    return 1;
}

void calculateDueDate(struct Checkout *c)
{
    int days = c->returnDueDays;

    c->dueDate = c->checkoutTime;

    while (days > 0) {

        int remaining = daysInMonth(
            c->dueDate.month, c->dueDate.year)
            - c->dueDate.day;

        if (days <= remaining) {
            c->dueDate.day += days;
            days = 0;
        }
        else {
            days -= remaining + 1;
            c->dueDate.day = 1;
            c->dueDate.month++;

            if (c->dueDate.month > 12) {
                c->dueDate.month = 1;
                c->dueDate.year++;
            }
        }
    }
}

long dateToDays(struct Date d)
{
    long total = 0;

    for (int y = 1; y < d.year; y++) {
        total += isLeapYear(y) ? 366 : 365;
    }

    for (int m = 1; m < d.month; m++) {
        total += daysInMonth(m, d.year);
    }

    total += d.day;

    return total;
}

int main()
{
    struct Checkout *c = NULL;
    int n = 0, choice;

    struct Date today;

    printf("Enter today's date (day month year): ");
    scanf("%d%d%d", &today.day,
          &today.month, &today.year);

    if (!validDate(today)) {
        printf("Invalid date!");
        return 0;
    }

    do {
        printf("\n===== DIGITAL LIBRARY =====\n");
        printf("1. Add Book Checkout\n");
        printf("2. Return Book\n");
        printf("3. Display Overdue Books and Fine\n");
        printf("4. Display Number of Books per Member\n");
        printf("5. Display All Records\n");
        printf("6. Exit\n");

        printf("Enter choice: ");
        scanf("%d", &choice);

        if (choice == 1) {

            struct Checkout *temp;
            char id[10];
            int count = 0;

            printf("Enter Member ID: ");
            scanf("%9s", id);

            for (int i = 0; i < n; i++) {
                if (strcmp(c[i].memberID, id) == 0)
                    count++;
            }

            if (count >= 3) {
                printf("Error! Member already has 3 books.\n");
                continue;
            }

            temp = realloc(c, (n + 1) * sizeof(struct Checkout));

            if (temp == NULL) {
                printf("Memory allocation failed!\n");
                continue;
            }

            c = temp;

            printf("Enter Book Title: ");
            scanf(" %59[^\n]", c[n].bookTitle);

            strcpy(c[n].memberID, id);

            printf("Enter Checkout Date (day month year): ");
            scanf("%d%d%d",
                  &c[n].checkoutTime.day,
                  &c[n].checkoutTime.month,
                  &c[n].checkoutTime.year);

            if (!validDate(c[n].checkoutTime)) {
                printf("Invalid checkout date!\n");
                continue;
            }

            if (dateToDays(c[n].checkoutTime) >
                dateToDays(today)) {
                printf("Checkout date cannot be in the future!\n");
                continue;
            }

            printf("Enter Return Period (days): ");
            scanf("%d", &c[n].returnDueDays);

            if (c[n].returnDueDays <= 0) {
                printf("Invalid return period!\n");
                continue;
            }

            calculateDueDate(&c[n]);

            n++;

            printf("Book checkout successful!\n");
            printf("Due Date: %02d/%02d/%04d\n",
                   c[n-1].dueDate.day,
                   c[n-1].dueDate.month,
                   c[n-1].dueDate.year);
        }

        else if (choice == 2) {

            char id[10], title[60];
            int found = -1;

            printf("Enter Member ID: ");
            scanf("%9s", id);

            printf("Enter Book Title: ");
            scanf(" %59[^\n]", title);

            for (int i = 0; i < n; i++) {
                if (strcmp(c[i].memberID, id) == 0 &&
                    strcmp(c[i].bookTitle, title) == 0) {
                    found = i;
                    break;
                }
            }

            if (found == -1) {
                printf("Book record not found!\n");
            }
            else {

                for (int i = found; i < n - 1; i++) {
                    c[i] = c[i + 1];
                }

                n--;

                if (n == 0) {
                    free(c);
                    c = NULL;
                }
                else {
                    struct Checkout *temp =
                        realloc(c, n * sizeof(struct Checkout));

                    if (temp != NULL)
                        c = temp;
                }

                printf("Book returned successfully!\n");
            }
        }

        else if (choice == 3) {

            long current = dateToDays(today);
            int found = 0;

            printf("\n===== OVERDUE BOOKS =====\n");

            for (int i = 0; i < n; i++) {

                long due = dateToDays(c[i].dueDate);

                if (current > due) {

                    int lateDays = current - due;
                    int fine = lateDays * 20;

                    printf("\nBook: %s\n", c[i].bookTitle);
                    printf("Member: %s\n", c[i].memberID);
                    printf("Late Days: %d\n", lateDays);
                    printf("Fine: Rs. %d\n", fine);

                    found = 1;
                }
            }

            if (!found)
                printf("No overdue books!\n");
        }

        else if (choice == 4) {

            printf("\n===== BOOKS PER MEMBER =====\n");

            for (int i = 0; i < n; i++) {

                int alreadyShown = 0;

                for (int j = 0; j < i; j++) {
                    if (strcmp(c[i].memberID,
                               c[j].memberID) == 0) {
                        alreadyShown = 1;
                        break;
                    }
                }

                if (!alreadyShown) {

                    int count = 0;

                    for (int j = 0; j < n; j++) {
                        if (strcmp(c[i].memberID,
                                   c[j].memberID) == 0)
                            count++;
                    }

                    printf("Member %s: %d books\n",
                           c[i].memberID, count);
                }
            }
        }

        else if (choice == 5) {

            printf("\n===== ALL CHECKOUT RECORDS =====\n");

            printf("%-20s %-12s %-12s %-12s\n",
                   "Book", "Member", "Checkout", "Due Date");

            for (int i = 0; i < n; i++) {

                printf("%-20s %-12s %02d/%02d/%04d  %02d/%02d/%04d\n",
                       c[i].bookTitle,
                       c[i].memberID,
                       c[i].checkoutTime.day,
                       c[i].checkoutTime.month,
                       c[i].checkoutTime.year,
                       c[i].dueDate.day,
                       c[i].dueDate.month,
                       c[i].dueDate.year);
            }

            if (n == 0)
                printf("No checkout records!\n");
        }

        else if (choice == 6) {
            printf("Exiting program...\n");
        }

        else {
            printf("Invalid choice!\n");
        }

    } while (choice != 6);

    free(c);

    return 0;
}