#include <stdio.h>
#include <stdlib.h>

struct Reading {
    int hour;
    int minute;
    float temperature;
};

int main()
{
    struct Reading *r;

    int n = 0, choice;
    int highCount, lowCount;
    int maxIndex, minIndex;
    int current, longest;
    float high, low;
    float sum, average, range;

    r = (struct Reading *)malloc(sizeof(struct Reading));

    if (r == NULL) {
        printf("Memory allocation failed!");
        return 0;
    }

    printf("Enter high alert threshold: ");
    scanf("%f", &high);

    printf("Enter low alert threshold: ");
    scanf("%f", &low);

    do {
        printf("\n===== TEMPERATURE MONITORING =====\n");
        printf("1. Add Reading\n");
        printf("2. Delete Reading\n");
        printf("3. Display Summary\n");
        printf("4. Exit\n");

        printf("Enter choice: ");
        scanf("%d", &choice);

        if (choice == 1) {

            int h, m;
            float t;

            printf("Enter hour (0-23): ");
            scanf("%d", &h);

            printf("Enter minute (0-59): ");
            scanf("%d", &m);

            if (h < 0 || h > 23 ||
                m < 0 || m > 59) {
                printf("Invalid time!\n");
                continue;
            }

            if (n > 0) {
                if (h * 60 + m <
                    r[n - 1].hour * 60 + r[n - 1].minute) {
                    printf("Time must not be earlier than previous reading!\n");
                    continue;
                }
            }

            printf("Enter temperature: ");
            scanf("%f", &t);

            struct Reading *temp;

            temp = (struct Reading *)realloc(
                r, (n + 1) * sizeof(struct Reading));

            if (temp == NULL) {
                printf("Memory allocation failed!\n");
                continue;
            }

            r = temp;

            r[n].hour = h;
            r[n].minute = m;
            r[n].temperature = t;

            n++;

            printf("Reading added successfully!\n");
        }

        else if (choice == 2) {

            int pos;

            printf("Enter reading number to delete: ");
            scanf("%d", &pos);

            if (pos < 1 || pos > n) {
                printf("Invalid reading number!\n");
            }
            else {

                for (int i = pos - 1; i < n - 1; i++) {
                    r[i] = r[i + 1];
                }

                n--;

                if (n > 0) {
                    struct Reading *temp;

                    temp = (struct Reading *)realloc(
                        r, n * sizeof(struct Reading));

                    if (temp != NULL)
                        r = temp;
                }

                printf("Reading deleted successfully!\n");
            }
        }

        else if (choice == 3) {

            if (n == 0) {
                printf("No readings available!\n");
                continue;
            }

            highCount = 0;
            lowCount = 0;
            sum = 0;

            maxIndex = 0;
            minIndex = 0;

            current = 0;
            longest = 0;

            printf("\n===== ALL TEMPERATURE READINGS =====\n");

            for (int i = 0; i < n; i++) {

                printf("%02d:%02d = %.2f C\n",
                       r[i].hour,
                       r[i].minute,
                       r[i].temperature);

                sum += r[i].temperature;

                if (r[i].temperature >
                    r[maxIndex].temperature) {
                    maxIndex = i;
                }

                if (r[i].temperature <
                    r[minIndex].temperature) {
                    minIndex = i;
                }

                if (r[i].temperature > high) {
                    highCount++;
                    current++;

                    if (current > longest)
                        longest = current;
                }
                else {
                    current = 0;
                }

                if (r[i].temperature < low) {
                    lowCount++;
                }

                if (i > 0) {

                    float difference =
                        r[i].temperature - r[i - 1].temperature;

                    if (difference < 0)
                        difference = -difference;

                    if (difference > 5) {
                        printf("Sudden change detected between "
                               "%02d:%02d and %02d:%02d\n",
                               r[i - 1].hour,
                               r[i - 1].minute,
                               r[i].hour,
                               r[i].minute);
                    }
                }
            }

            average = sum / n;

            range = r[maxIndex].temperature -
                    r[minIndex].temperature;

            printf("\n===== DAILY SUMMARY =====\n");

            printf("Highest Temperature: %.2f C\n",
                   r[maxIndex].temperature);

            printf("Time: %02d:%02d\n",
                   r[maxIndex].hour,
                   r[maxIndex].minute);

            printf("\nLowest Temperature: %.2f C\n",
                   r[minIndex].temperature);

            printf("Time: %02d:%02d\n",
                   r[minIndex].hour,
                   r[minIndex].minute);

            printf("\nHigh Alert Readings: %d\n", highCount);

            printf("Low Alert Readings: %d\n", lowCount);

            printf("Average Temperature: %.2f C\n", average);

            printf("Temperature Range: %.2f C\n", range);

            printf("Longest Continuous High Alert Period: %d readings\n",
                   longest);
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