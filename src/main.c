#include "stockvault.h"
#include <stdio.h>
#include <stdlib.h>
#include <conio.h>

void displayMenu();
void dashboard();
void productMenu();
void stockInwardMenu();
void stockOutwardMenu();
void supplierMenu();
void storageMenu();
void reportsMenu();
void transactionMenu();

int main()
{
    displayMenu();

    return 0;
}

void displayMenu()
{
    int choice;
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
    choice = getInteger("\n\nEnter your choice: ", 0, 9);

    if (choice == 1)
    {
        dashboard();
    }
    else if (choice == 2)
    {
        productMenu();
    }
    else if (choice == 3)
    {
        stockInwardMenu();
    }
    else if (choice == 4)
    {
        stockOutwardMenu();
    }
    else if (choice == 5)
    {
        supplierMenu();
    }
    else if (choice == 6)
    {
        storageMenu();
    }
    else if (choice == 7)
    {
        inventoryMenu();
    }

    else if (choice == 8)
    {
        transactionMenu();
    }

    else if (choice == 9)
    {
        reportsMenu();
    }

    else if (choice == 0)
    {
        printf("\nThanks for using StockVault.\n\n");
        exit(0);
    }
    choice = getInteger("\n\nDo you want to continue? Enter 1 for yes or 0 for no: ", 0, 1);
    if (choice == 1)
        displayMenu();
}
