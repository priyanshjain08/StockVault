#include "stockvault.h"
#include <stdio.h>
#include <stdlib.h>
#include <conio.h>

void displayMenu();

int main()
{
    displayMenu();
    return 0;
}

void displayMenu()
{
    int choice;
    int continueChoice;

    do
    {
        system("cls");
        printf("\n");
        printf("========================================\n");
        printf("          STOCKVAULT v1.0\n");
        printf("     WAREHOUSE MANAGEMENT SYSTEM\n");
        printf("========================================\n");

        printf("\n1. Dashboard");
        printf("\n2. Product Management");
        printf("\n3. Stock Inward");
        printf("\n4. Stock Outward");
        printf("\n5. Supplier Management");
        printf("\n6. Storage Location Management");
        printf("\n7. Inventory Management");
        printf("\n8. Transaction History");
        printf("\n9. Reports Management");
        printf("\n0. Exit");
        printf("\n\nEnter your choice: ");

        choice = getInteger("", 0, 9);

        switch (choice)
        {
            case 1: dashboard(); break;
            case 2: productMenu(); break;
            case 3: stockInwardMenu(); break;
            case 4: stockOutwardMenu(); break;
            case 5: supplierMenu(); break;
            case 6: storageMenu(); break;
            case 7: inventoryMenu(); break;
            case 8: transactionMenu(); break;
            case 9: reportsMenu(); break;
            case 0:
                printf("\nThanks for using StockVault.\n\n");
                return;
        }

        continueChoice = getInteger(
            "\n\nDo you want to continue? Enter 1 for yes or 0 for no: ",
            0, 1);

    } while (continueChoice == 1);

    printf("\nThanks for using StockVault.\n\n");
}
