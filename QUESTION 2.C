#include<stdio.h>

struct Address
{
    char street[40];
    char city[30];
    char postalCode[10];
};

struct TimeStamp
{
    int hour;
    int minute;
    int second;
};

struct PizzaOrder
{
    int orderID;
    char customerName[30];
    struct Address address;
    struct TimeStamp orderTime;
    struct TimeStamp deliveryTime;
    char pizzaSize;
    float price;
};

int main()
{
    struct PizzaOrder a, b;
    int i = 0, j;
    int valid1 = 1, valid2 = 1;
    int time1, time2;

    printf("Enter first order details:\n");
    scanf("%d", &a.orderID);
    scanf("%s", a.customerName);
    scanf("%s", a.address.street);
    scanf("%s", a.address.city);
    scanf("%s", a.address.postalCode);

    scanf("%d %d %d", &a.orderTime.hour, &a.orderTime.minute, &a.orderTime.second);

    printf("Enter second order details:\n");
    scanf("%d", &b.orderID);
    scanf("%s", b.customerName);
    scanf("%s", b.address.street);
    scanf("%s", b.address.city);
    scanf("%s", b.address.postalCode);

    scanf("%d %d %d", &b.orderTime.hour, &b.orderTime.minute, &b.orderTime.second);

    while (a.address.postalCode[i] != '\0')
    {
        if (a.address.postalCode[i] < '0' ||
            a.address.postalCode[i] > '9')
        {
            valid1 = 0;
        }
        i++;
    }

    j = 0;

    while (b.address.postalCode[j] != '\0')
    {
        if (b.address.postalCode[j] < '0' ||
            b.address.postalCode[j] > '9')
        {
            valid2 = 0;
        }
        j++;
    }

    if(valid1 == 0){
        printf("First postal code: Invalid\n");
    }
    else{
        printf("First postal code: Valid\n");
    }

    if(valid2 == 0){
        printf("Second postal code: Invalid\n");
    }
    else{
        printf("Second postal code: Valid\n");
    }

    time1 = a.orderTime.hour * 3600 +
            a.orderTime.minute * 60 +
            a.orderTime.second;

    time2 = b.orderTime.hour * 3600 +
            b.orderTime.minute * 60 +
            b.orderTime.second;

    if(time1 < time2){
        printf("First order was placed earlier.\n");
    }
    else if(time2 < time1){
        printf("Second order was placed earlier.\n");
    }
    else{
        printf("Both orders were placed at the same time.\n");
    }

    return 0;
}