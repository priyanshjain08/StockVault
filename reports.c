#include "stockvault.h"
#include <stdio.h>
#include <stdlib.h>

#define LOW_STOCK_LIMIT 10

// ==========================================
// 1. COMPLETE INVENTORY REPORT
// ==========================================

void completeInventoryReport()
{
    struct Product p;
    FILE *fp;

    int found = 0;
    int totalProducts = 0;
    int totalStock = 0;

    printf("\n\n========== COMPLETE INVENTORY REPORT ==========\n");

    fp = fopen("data/products.txt", "r");

    if (fp == NULL)
    {
        printf("\nNo product records found!");
        return;
    }

    printf("\n%-10s %-20s %-15s %-10s %-12s",
           "ID", "PRODUCT", "CATEGORY", "QUANTITY", "PRICE");

    printf("\n---------------------------------------------------------------");

    while (fscanf(fp, "%d|%49[^|]|%29[^|]|%d|%f\n",
                  &p.productID,
                  p.productName,
                  p.category,
                  &p.quantity,
                  &p.price) == 5)
    {
        printf("\n%-10d %-20s %-15s %-10d Rs.%-10.2f",
               p.productID,
               p.productName,
               p.category,
               p.quantity,
               p.price);

        totalProducts++;
        totalStock += p.quantity;
        found = 1;
    }

    fclose(fp);

    if (!found)
    {
        printf("\nNo products available!");
    }

    printf("\n\n-----------------------------------------------");
    printf("\nTotal Products: %d", totalProducts);
    printf("\nTotal Stock Units: %d", totalStock);
    printf("\n===============================================\n");
}


// ==========================================
// 2. LOW STOCK REPORT
// ==========================================

void reportLowStock()
{
    struct Product p;
    FILE *fp;

    int found = 0;

    printf("\n\n========== LOW STOCK REPORT ==========\n");

    fp = fopen("data/products.txt", "r");

    if (fp == NULL)
    {
        printf("\nUnable to open products file!");
        return;
    }

    printf("\nProducts with stock between 1 and %d units:\n",
           LOW_STOCK_LIMIT);

    while (fscanf(fp, "%d|%49[^|]|%29[^|]|%d|%f\n",
                  &p.productID,
                  p.productName,
                  p.category,
                  &p.quantity,
                  &p.price) == 5)
    {
        if (p.quantity > 0 && p.quantity <= LOW_STOCK_LIMIT)
        {
            printf("\nProduct ID: %d", p.productID);
            printf("\nProduct Name: %s", p.productName);
            printf("\nCategory: %s", p.category);
            printf("\nRemaining Stock: %d", p.quantity);
            printf("\n-----------------------------------");

            found = 1;
        }
    }

    fclose(fp);

    if (!found)
    {
        printf("\nNo low stock products found!");
    }

    printf("\n=====================================\n");
}


// ==========================================
// 3. OUT OF STOCK REPORT
// ==========================================

void reportOutOfStock()
{
    struct Product p;
    FILE *fp;

    int found = 0;

    printf("\n\n========== OUT OF STOCK REPORT ==========\n");

    fp = fopen("data/products.txt", "r");

    if (fp == NULL)
    {
        printf("\nUnable to open products file!");
        return;
    }

    while (fscanf(fp, "%d|%49[^|]|%29[^|]|%d|%f\n",
                  &p.productID,
                  p.productName,
                  p.category,
                  &p.quantity,
                  &p.price) == 5)
    {
        if (p.quantity == 0)
        {
            printf("\nProduct ID: %d", p.productID);
            printf("\nProduct Name: %s", p.productName);
            printf("\nCategory: %s", p.category);
            printf("\nStatus: OUT OF STOCK");
            printf("\n-----------------------------------");

            found = 1;
        }
    }

    fclose(fp);

    if (!found)
    {
        printf("\nNo out-of-stock products found!");
    }

    printf("\n=========================================\n");
}


// ==========================================
// 4. STOCK INWARD REPORT
// ==========================================

void reportInwardTransactions()
{
    FILE *fp;

    int transactionID;
    int productID;
    int quantity;
    int found = 0;

    char dateTime[30];

    printf("\n\n========== STOCK INWARD REPORT ==========\n");

    fp = fopen("data/inward.txt", "r");

    if (fp == NULL)
    {
        printf("\nNo inward transactions available!");
        return;
    }

    printf("\n%-15s %-15s %-15s %-25s",
           "TRANS. ID", "PRODUCT ID", "QUANTITY", "DATE & TIME");

    printf("\n--------------------------------------------------------------------------");

    while (fscanf(fp, "%d|%d|%d|%29s\n",
                  &transactionID,
                  &productID,
                  &quantity,
                  dateTime) == 4)
    {
        printf("\n%-15d %-15d %-15d %-25s",
               transactionID,
               productID,
               quantity,
               dateTime);

        found = 1;
    }

    fclose(fp);

    if (!found)
    {
        printf("\nNo inward transactions found!");
    }

    printf("\n==========================================\n");
}


// ==========================================
// 5. STOCK OUTWARD REPORT
// ==========================================

void reportOutwardTransactions()
{
    FILE *fp;

    int transactionID;
    int productID;
    int quantity;
    int found = 0;

    char dateTime[30];

    printf("\n\n========== STOCK OUTWARD REPORT ==========\n");

    fp = fopen("data/outward.txt", "r");

    if (fp == NULL)
    {
        printf("\nNo outward transactions available!");
        return;
    }

    printf("\n%-15s %-15s %-15s %-25s",
           "TRANS. ID", "PRODUCT ID", "QUANTITY", "DATE & TIME");

    printf("\n--------------------------------------------------------------------------");

    while (fscanf(fp, "%d|%d|%d|%29s\n",
                  &transactionID,
                  &productID,
                  &quantity,
                  dateTime) == 4)
    {
        printf("\n%-15d %-15d %-15d %-25s",
               transactionID,
               productID,
               quantity,
               dateTime);

        found = 1;
    }

    fclose(fp);

    if (!found)
    {
        printf("\nNo outward transactions found!");
    }

    printf("\n===========================================\n");
}


// ==========================================
// 6. PRODUCT VALUATION REPORT
// ==========================================

void productValuationReport()
{
    struct Product p;
    FILE *fp;

    int found = 0;

    double totalValue = 0;
    double productValue;

    printf("\n\n========== PRODUCT VALUATION REPORT ==========\n");

    fp = fopen("data/products.txt", "r");

    if (fp == NULL)
    {
        printf("\nUnable to open products file!");
        return;
    }

    printf("\n%-10s %-20s %-12s %-15s",
           "ID", "PRODUCT", "QUANTITY", "TOTAL VALUE");

    printf("\n------------------------------------------------------------");

    while (fscanf(fp, "%d|%49[^|]|%29[^|]|%d|%f\n",
                  &p.productID,
                  p.productName,
                  p.category,
                  &p.quantity,
                  &p.price) == 5)
    {
        productValue = p.quantity * p.price;

        printf("\n%-10d %-20s %-12d Rs.%-12.2f",
               p.productID,
               p.productName,
               p.quantity,
               productValue);

        totalValue += productValue;
        found = 1;
    }

    fclose(fp);

    if (!found)
    {
        printf("\nNo products available!");
    }

    printf("\n\n-----------------------------------------------");
    printf("\nTOTAL INVENTORY VALUE: Rs. %.2f", totalValue);
    printf("\n===============================================\n");
}


// ==========================================
// 7. SUPPLIER DIRECTORY REPORT
// ==========================================

void supplierDirectoryReport()
{
    struct Supplier s;
    FILE *fp;

    int found = 0;
    int totalSuppliers = 0;

    printf("\n\n========== SUPPLIER DIRECTORY REPORT ==========\n");

    fp = fopen("data/suppliers.txt", "r");

    if (fp == NULL)
    {
        printf("\nNo supplier records available!");
        return;
    }

    while (fscanf(fp, "%d|%49[^|]|%49[^|]|%14[^|]|%49[^\n]\n",
                  &s.supplierID,
                  s.supplierName,
                  s.contactPerson,
                  s.phone,
                  s.email) == 5)
    {
        printf("\nSupplier ID: %d", s.supplierID);
        printf("\nSupplier Name: %s", s.supplierName);
        printf("\nContact Person: %s", s.contactPerson);
        printf("\nPhone: %s", s.phone);
        printf("\nEmail: %s", s.email);
        printf("\n---------------------------------------------");

        totalSuppliers++;
        found = 1;
    }

    fclose(fp);

    if (!found)
    {
        printf("\nNo suppliers found!");
    }

    printf("\nTotal Registered Suppliers: %d", totalSuppliers);
    printf("\n===============================================\n");
}


// ==========================================
// 8. STOCK MOVEMENT SUMMARY
// ==========================================

void stockMovementSummary()
{
    FILE *fp;

    int transactionID;
    int productID;
    int quantity;

    int inwardTransactions = 0;
    int outwardTransactions = 0;

    int totalInward = 0;
    int totalOutward = 0;

    char dateTime[30];

    printf("\n\n========== STOCK MOVEMENT SUMMARY ==========\n");

    // Reading inward transactions

    fp = fopen("data/inward.txt", "r");

    if (fp != NULL)
    {
        while (fscanf(fp, "%d|%d|%d|%29s\n",
                      &transactionID,
                      &productID,
                      &quantity,
                      dateTime) == 4)
        {
            inwardTransactions++;
            totalInward += quantity;
        }

        fclose(fp);
    }

    // Reading outward transactions

    fp = fopen("data/outward.txt", "r");

    if (fp != NULL)
    {
        while (fscanf(fp, "%d|%d|%d|%29s\n",
                      &transactionID,
                      &productID,
                      &quantity,
                      dateTime) == 4)
        {
            outwardTransactions++;
            totalOutward += quantity;
        }

        fclose(fp);
    }

    printf("\nTotal Inward Transactions: %d", inwardTransactions);
    printf("\nTotal Outward Transactions: %d", outwardTransactions);

    printf("\n--------------------------------------------");

    printf("\nTotal Units Received: %d", totalInward);
    printf("\nTotal Units Issued: %d", totalOutward);

    printf("\n--------------------------------------------");

    printf("\nNet Stock Movement: %d", totalInward - totalOutward);

    printf("\n============================================\n");
}


// ==========================================
// 9. REPORTS MAIN MENU
// ==========================================

void reportsMenu()
{
    int choice;

    do
    {
        system("cls");

        printf("\n======================================");
        printf("\n          REPORTS MANAGEMENT");
        printf("\n======================================");

        printf("\n\n1. Complete Inventory Report");
        printf("\n2. Low Stock Report");
        printf("\n3. Out of Stock Report");
        printf("\n4. Stock Inward Report");
        printf("\n5. Stock Outward Report");
        printf("\n6. Product Valuation Report");
        printf("\n7. Supplier Directory Report");
        printf("\n8. Stock Movement Summary");
        printf("\n9. Return to Main Menu");

        printf("\n\nEnter your choice: ");
        choice = getInteger("", 1, 2147483647);

        switch (choice)
        {
            case 1:
                completeInventoryReport();
                break;

            case 2:
                reportLowStock();
                break;

            case 3:
                reportOutOfStock();
                break;

            case 4:
                reportInwardTransactions();
                break;

            case 5:
                reportOutwardTransactions();
                break;

            case 6:
                productValuationReport();
                break;

            case 7:
                supplierDirectoryReport();
                break;

            case 8:
                stockMovementSummary();
                break;

            case 9:
                printf("\nReturning to Main Menu...");
                break;

            default:
                printf("\nInvalid choice! Please try again.");
        }

        if (choice != 9)
        {
            printf("\n\nPress Enter to continue...");
            getchar();
            getchar();
        }

    } while (choice != 9);
}
