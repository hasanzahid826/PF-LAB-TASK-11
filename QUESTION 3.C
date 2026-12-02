#include<stdio.h>
#include<string.h>

struct Character
{
    char name[30];
    char classType;
    int health;
    int attack;
    int defense;
    int speed;
    float powerScore;
};

void printRosterCharacter(struct Character arr[], int n)
{
    int i;

    printf("\n--- Character Roster ---\n");

    for(i = 0; i < n; i++)
    {
        printf("\nName: %s", arr[i].name);
        printf("\nClass: %c", arr[i].classType);
        printf("\nHP: %d", arr[i].health);
        printf("\nAttack: %d", arr[i].attack);
        printf("\nDefense: %d", arr[i].defense);
        printf("\nSpeed: %d", arr[i].speed);
        printf("\nPower Score: %.2f\n", arr[i].powerScore);
    }
}

void printCharacterCard(struct Character *c)
{
    printf("\n===== BEST CHARACTER CARD =====\n");
    printf("Name: %s\n", c->name);
    printf("Class: %c\n", c->classType);
    printf("HP: %d\n", c->health);
    printf("Attack: %d\n", c->attack);
    printf("Defense: %d\n", c->defense);
    printf("Speed: %d\n", c->speed);
    printf("Power Score: %.2f\n", c->powerScore);
}

int main()
{
    struct Character arr[50];
    int n, i, j;
    int warriors = 0, mages = 0, archers = 0;
    int highest = 0;

    printf("Enter number of characters: ");
    scanf("%d", &n);

    if(n < 1 || n > 50){
        printf("Invalid number!");
        return 0;
    }

    for(i = 0; i < n; i++){
        printf("\nEnter details of Character %d\n", i + 1);

        do
        {
            printf("Enter name: ");
            scanf("%29s", arr[i].name);

            for(j = 0; j < i; j++)
            {
                if(strcmp(arr[i].name, arr[j].name) == 0)
                    break;
            }

            if(j < i)
                printf("Duplicate name! Enter again.\n");

        } while(j < i);

        printf("Enter class (W/M/A): ");
        scanf(" %c", &arr[i].classType);

        while(arr[i].classType != 'W' &&
              arr[i].classType != 'M' &&
              arr[i].classType != 'A')
        {
            printf("Invalid class! Enter W, M or A: ");
            scanf(" %c", &arr[i].classType);
        }

        printf("Enter health (100-1000): ");
        scanf("%d", &arr[i].health);

        while(arr[i].health < 100 || arr[i].health > 1000)
        {
            printf("Enter valid health: ");
            scanf("%d", &arr[i].health);
        }

        printf("Enter attack (10-100): ");
        scanf("%d", &arr[i].attack);

        while(arr[i].attack < 10 || arr[i].attack > 100)
        {
            printf("Enter valid attack: ");
            scanf("%d", &arr[i].attack);
        }

        printf("Enter defense (10-100): ");
        scanf("%d", &arr[i].defense);

        while(arr[i].defense < 10 || arr[i].defense > 100)
        {
            printf("Enter valid defense: ");
            scanf("%d", &arr[i].defense);
        }

        printf("Enter speed (10-100): ");
        scanf("%d", &arr[i].speed);

        while(arr[i].speed < 10 || arr[i].speed > 100)
        {
            printf("Enter valid speed: ");
            scanf("%d", &arr[i].speed);
        }
    }

    for(i = 0; i < n; i++){
        arr[i].powerScore =
            (arr[i].health * 0.3) +
            (arr[i].attack * 0.3) +
            (arr[i].defense * 0.2) +
            (arr[i].speed * 0.2);

        if(arr[i].powerScore > arr[highest].powerScore){
            highest = i;
        }
    }

    for(i = 0; i < n; i++){
        if(arr[i].classType == 'W'){
            warriors++;
        }
        else if(arr[i].classType == 'M'){
            mages++;
        }
        else if(arr[i].classType == 'A'){
            archers++;
        }
    }

    printRosterCharacter(arr, n);

    printf("\nWarriors: %d", warriors);
    printf("\nMages: %d", mages);
    printf("\nArchers: %d\n", archers);

    printf("\n--- Warning Characters ---\n");

    for(i = 0; i < n; i++){
        if(arr[i].powerScore > 700 && arr[i].attack > 80){
            printf("%s is an overpowered character!\n", arr[i].name);
        }
    }

    printf("\nHighest Power Score: %.2f\n", arr[highest].powerScore);

    printCharacterCard(&arr[highest]);

    return 0;
}