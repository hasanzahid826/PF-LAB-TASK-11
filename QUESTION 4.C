#include<stdio.h>

struct Device
{
    char deviceName[30];
    char deviceType;
    float powerRating;
    int isOn;
    int level;
    float hoursUsed;
};

void toggleDevice(struct Device *d)
{
    d->isOn = 1 - d->isOn;

    if(d->isOn == 1)
        d->level = 3;
    else
        d->level = 0;
}

void setLevel(struct Device *d, int newLevel)
{
    if(newLevel < 0 || newLevel > 5)
    {
        printf("Invalid level!\n");
    }
    else if(d->isOn == 0)
    {
        printf("Turn ON device first!\n");
    }
    else
    {
        d->level = newLevel;
    }
}

float calculatePowerUsage(struct Device *d, float hours)
{
    if(d->isOn == 1)
        return d->powerRating * hours * (d->level / 5.0);

    return 0;
}

void updateHours(struct Device *d, float hours)
{
    if(d->isOn == 1)
        d->hoursUsed += hours;
}

void printDeviceStatus(struct Device *d)
{
    printf("\n%s [%c] : %s | Level: %d | Hours: %.2f hrs",
           d->deviceName,
           d->deviceType,
           d->isOn ? "ON" : "OFF",
           d->level,
           d->hoursUsed);
}

void masterOff(struct Device *devices, int n)
{
    int i;

    for(i = 0; i < n; i++){
        (devices + i)->isOn = 0;
        (devices + i)->level = 0;
    }

    printf("\nAll devices are OFF!\n");
}

int main()
{
    struct Device devices[50];
    struct Device *ptr;

    int n, i, choice, newLevel;
    int onCount = 0;
    int highest = -1;

    float hours;
    float totalPower = 0;
    float power;
    float totalCost;

    printf("Enter number of devices: ");
    scanf("%d", &n);

    if(n < 1 || n > 50){
        printf("Invalid number!");
        return 0;
    }

    for(i = 0; i < n; i++){
        printf("\nEnter Device %d details\n", i + 1);

        printf("Enter device name: ");
        scanf("%29s", devices[i].deviceName);

        printf("Enter type (L/F/C): ");
        scanf(" %c", &devices[i].deviceType);

        printf("Enter power rating: ");
        scanf("%f", &devices[i].powerRating);

        printf("Enter status (1=ON, 0=OFF): ");
        scanf("%d", &devices[i].isOn);

        while(devices[i].isOn != 0 &&
              devices[i].isOn != 1)
        {
            printf("Enter 1 or 0: ");
            scanf("%d", &devices[i].isOn);
        }

        if(devices[i].isOn == 1){
            devices[i].level = 3;
        }
        else{
            devices[i].level = 0;
        }

        devices[i].hoursUsed = 0;

        printf("Enter hours used today: ");
        scanf("%f", &hours);

        updateHours(&devices[i], hours);
    }

    for(i = 0; i < n; i++){
        ptr = &devices[i];

        printf("\nToggle %s? (1=Yes, 0=No): ",
               ptr->deviceName);
        scanf("%d", &choice);

        if(choice == 1){
            toggleDevice(ptr);
        }

        if(ptr->isOn == 1){
            printf("Enter brightness/speed (0-5): ");
            scanf("%d", &newLevel);

            setLevel(ptr, newLevel);
        }
    }

    ptr = devices;

    for(i = 0; i < n; i++){
        if(ptr->isOn == 1){
            onCount++;
        }

        power = calculatePowerUsage(ptr, ptr->hoursUsed);

        totalPower += power;

        if(highest == -1 ||
           power > calculatePowerUsage(&devices[highest],
                                       devices[highest].hoursUsed))
        {
            highest = i;
        }

        ptr++;
    }

    printf("\nNumber of devices ON: %d\n", onCount);

    if(highest != -1){
        printf("Highest power consuming device: %s\n",
               devices[highest].deviceName);
    }

    printf("Total power consumption: %.2f Wh\n", totalPower);

    printf("\n--- Device Status ---\n");

    for(i = 0; i < n; i++){
        printDeviceStatus(&devices[i]);
        printf("\n");
    }

    highest = 0;

    for(i = 1; i < n; i++){
        if(devices[i].hoursUsed > devices[highest].hoursUsed)
            highest = i;
    }

    printf("\nMost used device: %s\n",
           devices[highest].deviceName);

    if(devices[highest].hoursUsed > 8){
        printf("Warning! Device exceeded 8 hours.\n");
    }

    totalCost = (totalPower / 1000) * 15;

    printf("\nTotal daily energy cost: Rs. %.2f\n",
           totalCost);

    masterOff(devices, n);

    return 0;
}