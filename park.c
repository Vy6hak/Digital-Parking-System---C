#include <stdio.h>
#include <stdlib.h>

void displaySlots(int slots[]) {
    printf("\n========================================\n");
    printf("           Vacancy Details\n");
    printf("========================================\n");
    for (int i = 0; i < 40; i++)
    {
        printf("B%02d : ",i + 1);
	if(slots[i]==0)
	{
		printf("A+\t"); //available
	}
	else
	{
		printf("N-\t"); //not available
	}
	if((i+1)%4==0)
		printf("\n");
    }
    printf("========================================\n");
}

void loadSlots(int slots[])
{
    FILE *fp = fopen("vacancy.txt", "r");
    if (!fp)
    {
        printf("Error: vacancy.txt not found!\n");
        exit(1);
    }
    for (int i = 0; i < 40; i++)
        fscanf(fp, "%d", &slots[i]);
    fclose(fp);
}

void saveSlots(int slots[])
{
    FILE *fp = fopen("vacancy.txt", "w");
    for (int i = 0; i < 40; i++)
        fprintf(fp, "%d ", slots[i]);
    fclose(fp);
}

void parkVehicle(int slots[])
{
    for (int i = 0; i < 40; i++)
    {
        if (slots[i] == 0)
	{
            slots[i] = 1;
            printf("\nYour allocated position: B%02d\n", i + 1);
            printf("Enter confirmation (y/n): ");
            char confirm;
            scanf(" %c", &confirm);
            if (confirm == 'y' || confirm == 'Y')
	    {
                printf("\nGO AND PARK AT: B%02d\n", i + 1);
                saveSlots(slots);
            }
	    else
	    {
                slots[i] = 0;
                printf("Parking cancelled.\n");
            }
            return;
        }
    }
    printf("\nSorry, parking is full!\n");
}

void removeVehicle(int slots[])
{
    int pos;
    printf("Enter your parking position (1 - 40): ");
    scanf("%d", &pos);
    if (pos < 1 || pos > 40) 
    {
        printf("Invalid position!\n");
        return;
    }
    if (slots[pos - 1] == 0)
    {
        printf("Slot B%02d is already empty.\n", pos);
    }
    else 
    {
        slots[pos - 1] = 0;
        printf("Slot B%02d is freed now. Thank you!\n", pos);
        saveSlots(slots);
    }
}

int main() 
{
    int choice, slots[40];
    loadSlots(slots);

    while (1) 
    {
        displaySlots(slots);
        printf("\nEnter a choice:\n1. ENTER\n2. EXIT\n");
        printf("Choice: ");
        scanf("%d", &choice);

        if (choice == 1)
            parkVehicle(slots);
        else if (choice == 2)
            removeVehicle(slots);
        else 
	{
            printf("Invalid choice!\n");
        }


        char cont;
        printf("\nContinue (y/n)? ");
        scanf(" %c", &cont);
        if (cont == 'n' || cont == 'N')
	       	break;
    }

    printf("\nThank you for using Digital Parking!\n");
    return 0;
}
