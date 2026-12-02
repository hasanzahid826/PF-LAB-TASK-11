#include<stdio.h>
struct LoyaltyCard
{
    char customerName[30];
    int cardNumber;
    int cupsBought;
    float totalSpent;
};

void printCard(struct LoyaltyCard c)
{
    printf("\n==============================\n");
    printf("   BREW HAVEN LOYALTY CARD\n");
    printf("==============================\n");
    printf("Name   : %s\n", c.customerName);
    printf("Card # : %d\n", c.cardNumber);
    printf("Cups   : %d\n", c.cupsBought);
    printf("Spent  : Rs. %.2f\n", c.totalSpent);
    printf("==============================\n");
}

void addCups(struct LoyaltyCard *c, int cups, float pricePerCup)
{
    int bonus = 0;
    int temp = cups;

    c->totalSpent += cups * pricePerCup;

    while(temp >= 10)
    {
        bonus++;
        temp = temp - 10;
    }

    c->cupsBought += cups + bonus;
}

int main()
{
    struct LoyaltyCard c1, c2;
    float pricePerCup;
    int cups, tier;

    printf("Enter first customer name: ");
    scanf(" %29[^\n]", c1.customerName);

    printf("Enter card number: ");
    scanf("%d", &c1.cardNumber);

    printf("Enter cups bought: ");
    scanf("%d", &c1.cupsBought);

    printf("Enter total amount spent: ");
    scanf("%f", &c1.totalSpent);

    printf("\nEnter second customer name: ");
    scanf(" %29[^\n]", c2.customerName);

    printf("Enter card number: ");
    scanf("%d", &c2.cardNumber);

    printf("Enter cups bought: ");
    scanf("%d", &c2.cupsBought);

    printf("Enter total amount spent: ");
    scanf("%f", &c2.totalSpent);

    if(c1.cupsBought > c2.cupsBought){
        printf("\n%s bought more cups.\n", c1.customerName);
    }
    else if(c2.cupsBought > c1.cupsBought){
        printf("\n%s bought more cups.\n", c2.customerName);
    }
    else{
        printf("\nBoth bought equal cups.\n");
    }

    printCard(c1);

    printCard(c2);

    if(c1.cupsBought > 0){
        printf("\nAverage of first customer: Rs. %.2f\n", c1.totalSpent / c1.cupsBought);
    }

    if(c2.cupsBought > 0){
        printf("Average of second customer: Rs. %.2f\n", c2.totalSpent / c2.cupsBought);
    }

    printf("\nFirst Customer Tier: ");

    if(c1.cupsBought < 10){
        tier = 1;
    }
    else if(c1.cupsBought <= 24){
        tier = 2;
    }
    else if(c1.cupsBought <= 49){
        tier = 3;
    }
    else{
        tier = 4;
    }

    switch(tier)
    {
        case 1:
            printf("Bronze\n");
            break;

        case 2:
            printf("Silver\n");
            break;

        case 3:
            printf("Gold\n");
            break;

        case 4:
            printf("Platinum\n");
            break;
    }

    printf("Second Customer Tier: ");

    if(c2.cupsBought < 10){
        tier = 1;
    }
    else if(c2.cupsBought <= 24){
        tier = 2;
    }
    else if(c2.cupsBought <= 49){
        tier = 3;
    }
    else{
        tier = 4;
    }

    switch(tier)
    {
        case 1:
            printf("Bronze\n");
            break;

        case 2:
            printf("Silver\n");
            break;

        case 3:
            printf("Gold\n");
            break;

        case 4:
            printf("Platinum\n");
            break;
    }

    printf("\nEnter price per cup: ");
    scanf("%f", &pricePerCup);

    printf("Enter additional cups for first customer: ");
    scanf("%d", &cups);
    addCups(&c1, cups, pricePerCup);

    printf("Enter additional cups for second customer: ");
    scanf("%d", &cups);
    addCups(&c2, cups, pricePerCup);

    printf("\nUPDATED LOYALTY CARDS\n");

    printCard(c1);
    printCard(c2);

    return 0;
}