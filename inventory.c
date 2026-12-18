#include "stockvault.h"
#include <stdio.h>
#include <conio.h>
#include <stdlib.h>

// Low stock threshold
#define LOW_STOCK_LIMIT 10


// ==========================================
// INVENTORY DASHBOARD
// ==========================================

void showInventorySummary()
{
    struct Product p;
    FILE *fp;

    int totalProducts = 0;
    int totalStock = 0;
    int lowStock = 0;
    int outOfStock = 0;

    int totalLocations = 0;

    printf("\n========== INVENTORY DASHBOARD ==========");

    fp = fopen("data/products.txt", "r");

    if (fp != NULL)
    {
        while (fscanf(fp, "%d|%49[^|]|%29[^|]|%d|%f",
                      &p.productID, p.productName,
                      p.category, &p.quantity,
                      &p.price) == 5)
        {
            totalProducts++;
            totalStock += p.quantity;

            if (p.quantity == 0)
                outOfStock++;
            else if (p.quantity <= LOW_STOCK_LIMIT)
                lowStock++;
        }

        fclose(fp);
    }

    fp = fopen("data/locations.txt", "r");

    if (fp != NULL)
    {
        struct Location l;

        while (fscanf(fp, "%d|%49[^|]|%29[^|]|%19[^|]|%d",
                      &l.locationID, l.locationName,
                      l.section, l.rackNumber,
                      &l.capacity) == 5)
        {
            totalLocations++;
        }

        fclose(fp);
    }

    printf("\n\nTotal Products       : %d", totalProducts);
    printf("\nTotal Stock Units    : %d", totalStock);
    printf("\nLow Stock Items      : %d", lowStock);
    printf("\nOut of Stock Items   : %d", outOfStock);
    printf("\nStorage Locations    : %d", totalLocations);

    printf("\n-----------------------------------------");
}


// ==========================================
// VIEW COMPLETE INVENTORY
// ==========================================

void viewInventory()
{
    struct Product p;
    FILE *fp;

    int found = 0;

    printf("\n========== COMPLETE INVENTORY ==========\n");

    fp = fopen("data/products.txt", "r");

    if (fp == NULL)
    {
        printf("\nNo products available!");
        return;
    }

    printf("\n%-5s %-25s %-18s %-10s %-10s",
           "ID", "PRODUCT NAME", "CATEGORY",
           "QUANTITY", "PRICE");

    printf("\n--------------------------------------------------------------------------");

    while (fscanf(fp, "%d|%49[^|]|%29[^|]|%d|%f",
                  &p.productID, p.productName,
                  p.category, &p.quantity,
                  &p.price) == 5)
    {
        printf("\n%-5d %-25s %-18s %-10d %-10.2f",
               p.productID, p.productName,
               p.category, p.quantity,
               p.price);

        found = 1;
    }

    if (found == 0)
        printf("\nNo inventory records found!");

    fclose(fp);
}


// ==========================================
// LOW STOCK REPORT
// ==========================================

void lowStockReport()
{
    struct Product p;
    FILE *fp;

    int found = 0;

    printf("\n========== LOW STOCK REPORT ==========\n");

    fp = fopen("data/products.txt", "r");

    if (fp == NULL)
    {
        printf("\nNo products available!");
        return;
    }

    printf("\n%-5s %-25s %-18s %-10s",
           "ID", "PRODUCT NAME", "CATEGORY", "QUANTITY");

    printf("\n------------------------------------------------------------");

    while (fscanf(fp, "%d|%49[^|]|%29[^|]|%d|%f",
                  &p.productID, p.productName,
                  p.category, &p.quantity,
                  &p.price) == 5)
    {
        if (p.quantity > 0 && p.quantity <= LOW_STOCK_LIMIT)
        {
            printf("\n%-5d %-25s %-18s %-10d",
                   p.productID, p.productName,
                   p.category, p.quantity);

            found = 1;
        }
    }

    if (found == 0)
        printf("\nNo low stock products found!");

    fclose(fp);
}


// ==========================================
// OUT OF STOCK REPORT
// ==========================================

void outOfStockReport()
{
    struct Product p;
    FILE *fp;

    int found = 0;

    printf("\n========== OUT OF STOCK REPORT ==========\n");

    fp = fopen("data/products.txt", "r");

    if (fp == NULL)
    {
        printf("\nNo products available!");
        return;
    }

    printf("\n%-5s %-25s %-18s %-10s",
           "ID", "PRODUCT NAME", "CATEGORY", "QUANTITY");

    printf("\n------------------------------------------------------------");

    while (fscanf(fp, "%d|%49[^|]|%29[^|]|%d|%f",
                  &p.productID, p.productName,
                  p.category, &p.quantity,
                  &p.price) == 5)
    {
        if (p.quantity == 0)
        {
            printf("\n%-5d %-25s %-18s %-10d",
                   p.productID, p.productName,
                   p.category, p.quantity);

            found = 1;
        }
    }

    if (found == 0)
        printf("\nNo out of stock products found!");

    fclose(fp);
}


// ==========================================
// INVENTORY SEARCH
// ==========================================

void searchInventory()
{
    struct Product p;
    FILE *fp;

    int searchID;
    int found = 0;

    printf("\n========== SEARCH INVENTORY ==========");

    printf("\nEnter Product ID: ");
    searchID = getInteger("", 1, 2147483647);

    fp = fopen("data/products.txt", "r");

    if (fp == NULL)
    {
        printf("\nNo products available!");
        return;
    }

    while (fscanf(fp, "%d|%49[^|]|%29[^|]|%d|%f",
                  &p.productID, p.productName,
                  p.category, &p.quantity,
                  &p.price) == 5)
    {
        if (p.productID == searchID)
        {
            printf("\n\nProduct Found!");

            printf("\nProduct ID: %d", p.productID);
            printf("\nProduct Name: %s", p.productName);
            printf("\nCategory: %s", p.category);
            printf("\nAvailable Quantity: %d", p.quantity);
            printf("\nPrice: %.2f", p.price);

            if (p.quantity == 0)
                printf("\nStock Status: OUT OF STOCK");
            else if (p.quantity <= LOW_STOCK_LIMIT)
                printf("\nStock Status: LOW STOCK");
            else
                printf("\nStock Status: NORMAL");

            found = 1;
            break;
        }
    }

    if (found == 0)
        printf("\nProduct not found in inventory!");

    fclose(fp);
}


// ==========================================
// STOCK OVERVIEW
// ==========================================

void stockOverview()
{
    struct Product p;
    FILE *fp;

    int totalStock = 0;
    int totalProducts = 0;
    int highestStock = -1;

    char highestProduct[50] = "None";

    printf("\n========== STOCK OVERVIEW ==========\n");

    fp = fopen("data/products.txt", "r");

    if (fp == NULL)
    {
        printf("\nNo products available!");
        return;
    }

    while (fscanf(fp, "%d|%49[^|]|%29[^|]|%d|%f",
                  &p.productID, p.productName,
                  p.category, &p.quantity,
                  &p.price) == 5)
    {
        totalProducts++;
        totalStock += p.quantity;

        if (p.quantity > highestStock)
        {
            highestStock = p.quantity;

            snprintf(highestProduct, sizeof(highestProduct),
                     "%s", p.productName);
        }
    }

    printf("\nTotal Products: %d", totalProducts);
    printf("\nTotal Stock Units: %d", totalStock);

    if (totalProducts > 0)
    {
        printf("\nAverage Stock Per Product: %.2f",
               (float)totalStock / totalProducts);

        printf("\nHighest Stock Product: %s", highestProduct);
        printf("\nHighest Stock Quantity: %d", highestStock);
    }

    fclose(fp);
}


// ==========================================
// INVENTORY MENU
// ==========================================

void inventoryMenu()
{
    char choice;

    do
    {
        system("cls");

        printf("\n========== INVENTORY MANAGEMENT ==========");

        printf("\n\n1. Inventory Dashboard");
        printf("\n2. View Complete Inventory");
        printf("\n3. Low Stock Report");
        printf("\n4. Out of Stock Report");
        printf("\n5. Search Inventory");
        printf("\n6. Stock Overview");
        printf("\n7. Return to Main Menu");

        printf("\n\nEnter your choice: ");
        choice = readCharInput();

        switch (choice)
        {
        case '1':
            showInventorySummary();
            break;

        case '2':
            viewInventory();
            break;

        case '3':
            lowStockReport();
            break;

        case '4':
            outOfStockReport();
            break;

        case '5':
            searchInventory();
            break;

        case '6':
            stockOverview();
            break;

        case '7':
            return;

        default:
            printf("\nInvalid Choice!");
        }

        printf("\n\nPress any key to continue...");
        getch();

    } while (1);
}