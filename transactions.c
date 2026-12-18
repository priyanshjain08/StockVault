#include "stockvault.h"
#include <stdio.h>
#include <conio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

void recordStockInward();
void recordStockOutward();

void viewInwardTransactions();
void viewOutwardTransactions();

void searchInwardTransaction();
void searchOutwardTransaction();

int getNextTransactionID(char filename[]);
int updateProductStock(int productID, int quantity, int inward);
int getProductDetails(int productID, struct Product *p);

void getCurrentDateTime(char dateTime[]);
void displayTransactionHistory(char filename[], char heading[]);
void searchTransaction(char filename[], char heading[]);


// ==========================================
// GET CURRENT DATE AND TIME
// ==========================================

void getCurrentDateTime(char dateTime[])
{
    time_t now;
    struct tm *local;

    time(&now);
    local = localtime(&now);

    strftime(dateTime, 25, "%Y-%m-%d_%H:%M:%S", local);
}


// ==========================================
// GENERATE NEXT TRANSACTION ID
// ==========================================

int getNextTransactionID(char filename[])
{
    FILE *fp;
    int id, productID, quantity;
    int maxID = 0;
    char dateTime[25];

    fp = fopen(filename, "r");

    if (fp == NULL)
    {
        return 1;
    }

    while (fscanf(fp, "%d|%d|%d|%24s",
                  &id, &productID, &quantity, dateTime) == 4)
    {
        if (id > maxID)
        {
            maxID = id;
        }
    }

    fclose(fp);

    return maxID + 1;
}


// ==========================================
// GET PRODUCT DETAILS
// ==========================================

int getProductDetails(int productID, struct Product *p)
{
    FILE *fp;

    fp = fopen("data/products.txt", "r");

    if (fp == NULL)
    {
        return 0;
    }

    while (fscanf(fp, "%d|%49[^|]|%29[^|]|%d|%f",
                  &p->productID,
                  p->productName,
                  p->category,
                  &p->quantity,
                  &p->price) == 5)
    {
        if (p->productID == productID)
        {
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);

    return 0;
}


// ==========================================
// UPDATE PRODUCT STOCK
// inward = 1  : Increase stock
// inward = 0  : Decrease stock
// ==========================================

int updateProductStock(int productID, int quantity, int inward)
{
    struct Product p;

    FILE *fp, *temp;

    int found = 0;
    int newQuantity;

    fp = fopen("data/products.txt", "r");

    if (fp == NULL)
    {
        printf("\nUnable to open products file!");
        return 0;
    }

    temp = fopen("data/temp.txt", "w");

    if (temp == NULL)
    {
        printf("\nUnable to create temporary file!");
        fclose(fp);
        return 0;
    }

    while (fscanf(fp, "%d|%49[^|]|%29[^|]|%d|%f",
                  &p.productID,
                  p.productName,
                  p.category,
                  &p.quantity,
                  &p.price) == 5)
    {
        if (p.productID == productID)
        {
            found = 1;

            if (inward)
            {
                newQuantity = p.quantity + quantity;
            }
            else
            {
                if (p.quantity < quantity)
                {
                    fclose(fp);
                    fclose(temp);
                    remove("data/temp.txt");

                    printf("\nInsufficient stock available!");
                    return 0;
                }

                newQuantity = p.quantity - quantity;
            }

            p.quantity = newQuantity;
        }

        fprintf(temp, "%d|%s|%s|%d|%.2f\n",
                p.productID,
                p.productName,
                p.category,
                p.quantity,
                p.price);
    }

    fclose(fp);
    fclose(temp);

    if (!found)
    {
        remove("data/temp.txt");
        printf("\nProduct not found!");
        return 0;
    }

    remove("data/products_backup.txt");

    if (rename("data/products.txt",
               "data/products_backup.txt") != 0)
    {
        remove("data/temp.txt");
        printf("\nError creating backup file!");
        return 0;
    }

    if (rename("data/temp.txt",
               "data/products.txt") != 0)
    {
        rename("data/products_backup.txt",
               "data/products.txt");

        printf("\nError updating product stock!");
        return 0;
    }

    remove("data/products_backup.txt");

    return 1;
}


// ==========================================
// RECORD STOCK INWARD
// ==========================================

void recordStockInward()
{
    struct Product p;

    FILE *fp;

    int productID;
    int quantity;
    int transactionID;

    char dateTime[25];

    printf("\n========== RECORD STOCK INWARD ==========");

    printf("\n\nEnter Product ID: ");
    productID = getInteger("", 1, 2147483647);

    if (!getProductDetails(productID, &p))
    {
        printf("\nProduct not found!");
        return;
    }

    printf("\nProduct Name: %s", p.productName);
    printf("\nCurrent Stock: %d", p.quantity);

    printf("\n\nEnter Incoming Quantity: ");
    quantity = getInteger("", 0, 2147483647);

    if (quantity <= 0)
    {
        printf("\nInvalid quantity!");
        return;
    }

    if (p.quantity > 2147483647 - quantity)
    {
        printf("\nQuantity exceeds the supported limit!");
        return;
    }

    transactionID = getNextTransactionID("data/inward.txt");

    getCurrentDateTime(dateTime);

    /* Open the history file before changing stock, so a file-open failure
       cannot leave the inventory changed without a matching transaction. */
    fp = fopen("data/inward.txt", "a");
    if (fp == NULL)
    {
        printf("\nUnable to open inward transaction history!");
        return;
    }

    if (!updateProductStock(productID, quantity, 1))
    {
        fclose(fp);
        printf("\nStock inward failed!");
        return;
    }

    if (fprintf(fp, "%d|%d|%d|%s\n",
                transactionID, productID, quantity, dateTime) < 0)
    {
        fclose(fp);
        updateProductStock(productID, quantity, 0); /* Roll back stock change. */
        printf("\nCould not save transaction. Stock change was rolled back.");
        return;
    }

    fclose(fp);

    printf("\n\nStock Inward Recorded Successfully!");

    printf("\nTransaction ID: %d", transactionID);
    printf("\nProduct Name: %s", p.productName);
    printf("\nQuantity Received: %d", quantity);
    printf("\nPrevious Stock: %d", p.quantity);
    printf("\nUpdated Stock: %d", p.quantity + quantity);
}


// ==========================================
// RECORD STOCK OUTWARD
// ==========================================

void recordStockOutward()
{
    struct Product p;

    FILE *fp;

    int productID;
    int quantity;
    int transactionID;

    char dateTime[25];

    printf("\n========== RECORD STOCK OUTWARD ==========");

    printf("\n\nEnter Product ID: ");
    productID = getInteger("", 1, 2147483647);

    if (!getProductDetails(productID, &p))
    {
        printf("\nProduct not found!");
        return;
    }

    printf("\nProduct Name: %s", p.productName);
    printf("\nAvailable Stock: %d", p.quantity);

    printf("\n\nEnter Outgoing Quantity: ");
    quantity = getInteger("", 0, 2147483647);

    if (quantity <= 0)
    {
        printf("\nInvalid quantity!");
        return;
    }

    if (quantity > p.quantity)
    {
        printf("\nInsufficient stock!");
        printf("\nAvailable Quantity: %d", p.quantity);
        return;
    }

    transactionID = getNextTransactionID("data/outward.txt");

    getCurrentDateTime(dateTime);

    /* Open the history file before changing stock. */
    fp = fopen("data/outward.txt", "a");
    if (fp == NULL)
    {
        printf("\nUnable to open outward transaction history!");
        return;
    }

    if (!updateProductStock(productID, quantity, 0))
    {
        fclose(fp);
        printf("\nStock outward failed!");
        return;
    }

    if (fprintf(fp, "%d|%d|%d|%s\n",
                transactionID, productID, quantity, dateTime) < 0)
    {
        fclose(fp);
        updateProductStock(productID, quantity, 1); /* Roll back stock change. */
        printf("\nCould not save transaction. Stock change was rolled back.");
        return;
    }

    fclose(fp);

    printf("\n\nStock Outward Recorded Successfully!");

    printf("\nTransaction ID: %d", transactionID);
    printf("\nProduct Name: %s", p.productName);
    printf("\nQuantity Issued: %d", quantity);
    printf("\nPrevious Stock: %d", p.quantity);
    printf("\nRemaining Stock: %d", p.quantity - quantity);
}


// ==========================================
// DISPLAY TRANSACTION HISTORY
// ==========================================

void displayTransactionHistory(char filename[], char heading[])
{
    FILE *fp;

    struct Product p;

    int id;
    int productID;
    int quantity;

    int found = 0;

    char dateTime[25];

    printf("\n========== %s ==========\n", heading);

    fp = fopen(filename, "r");

    if (fp == NULL)
    {
        printf("\nNo transactions available!");
        return;
    }

    printf("\n%-8s %-10s %-25s %-12s %-22s",
           "TRANS ID",
           "PROD ID",
           "PRODUCT NAME",
           "QUANTITY",
           "DATE & TIME");

    printf("\n--------------------------------------------------------------------------------");

    while (fscanf(fp, "%d|%d|%d|%24s",
                  &id,
                  &productID,
                  &quantity,
                  dateTime) == 4)
    {
        if (getProductDetails(productID, &p))
        {
            printf("\n%-8d %-10d %-25s %-12d %-22s",
                   id,
                   productID,
                   p.productName,
                   quantity,
                   dateTime);
        }
        else
        {
            printf("\n%-8d %-10d %-25s %-12d %-22s",
                   id,
                   productID,
                   "Deleted Product",
                   quantity,
                   dateTime);
        }

        found = 1;
    }

    if (!found)
    {
        printf("\nNo transaction records found!");
    }

    fclose(fp);
}


// ==========================================
// SEARCH TRANSACTION
// ==========================================

void searchTransaction(char filename[], char heading[])
{
    FILE *fp;

    struct Product p;

    int searchID;
    int id;
    int productID;
    int quantity;

    int found = 0;

    char dateTime[25];

    printf("\n========== %s ==========", heading);

    printf("\n\nEnter Transaction ID: ");
    searchID = getInteger("", 1, 2147483647);

    fp = fopen(filename, "r");

    if (fp == NULL)
    {
        printf("\nNo transactions available!");
        return;
    }

    while (fscanf(fp, "%d|%d|%d|%24s",
                  &id,
                  &productID,
                  &quantity,
                  dateTime) == 4)
    {
        if (id == searchID)
        {
            printf("\n\nTransaction Found!");

            printf("\nTransaction ID: %d", id);
            printf("\nProduct ID: %d", productID);

            if (getProductDetails(productID, &p))
            {
                printf("\nProduct Name: %s", p.productName);
            }
            else
            {
                printf("\nProduct Name: Deleted Product");
            }

            printf("\nQuantity: %d", quantity);
            printf("\nDate & Time: %s", dateTime);

            found = 1;
            break;
        }
    }

    if (!found)
    {
        printf("\nTransaction not found!");
    }

    fclose(fp);
}


// ==========================================
// INWARD TRANSACTION HISTORY
// ==========================================

void viewInwardTransactions()
{
    displayTransactionHistory(
        "data/inward.txt",
        "STOCK INWARD HISTORY"
    );
}


// ==========================================
// OUTWARD TRANSACTION HISTORY
// ==========================================

void viewOutwardTransactions()
{
    displayTransactionHistory(
        "data/outward.txt",
        "STOCK OUTWARD HISTORY"
    );
}


// ==========================================
// SEARCH INWARD TRANSACTION
// ==========================================

void searchInwardTransaction()
{
    searchTransaction(
        "data/inward.txt",
        "SEARCH INWARD TRANSACTION"
    );
}


// ==========================================
// SEARCH OUTWARD TRANSACTION
// ==========================================

void searchOutwardTransaction()
{
    searchTransaction(
        "data/outward.txt",
        "SEARCH OUTWARD TRANSACTION"
    );
}


// ==========================================
// STOCK INWARD MENU
// ==========================================

void stockInwardMenu()
{
    char choice;

    do
    {
        system("cls");

        printf("\n========== STOCK INWARD ==========");

        printf("\n\n1. Record Stock Inward");
        printf("\n2. View Inward Transactions");
        printf("\n3. Search Inward Transaction");
        printf("\n4. Return to Main Menu");

        printf("\n\nEnter your choice: ");
        choice = readCharInput();

        switch (choice)
        {
        case '1':
            recordStockInward();
            break;

        case '2':
            viewInwardTransactions();
            break;

        case '3':
            searchInwardTransaction();
            break;

        case '4':
            return;

        default:
            printf("\nInvalid Choice!");
        }

        printf("\n\nPress any key to continue...");
        getch();

    } while (1);
}


// ==========================================
// STOCK OUTWARD MENU
// ==========================================

void stockOutwardMenu()
{
    char choice;

    do
    {
        system("cls");

        printf("\n========== STOCK OUTWARD ==========");

        printf("\n\n1. Record Stock Outward");
        printf("\n2. View Outward Transactions");
        printf("\n3. Search Outward Transaction");
        printf("\n4. Return to Main Menu");

        printf("\n\nEnter your choice: ");
        choice = readCharInput();

        switch (choice)
        {
        case '1':
            recordStockOutward();
            break;

        case '2':
            viewOutwardTransactions();
            break;

        case '3':
            searchOutwardTransaction();
            break;

        case '4':
            return;

        default:
            printf("\nInvalid Choice!");
        }

        printf("\n\nPress any key to continue...");
        getch();

    } while (1);
}


// ==========================================
// TRANSACTION HISTORY MENU
// ==========================================

void transactionMenu()
{
    char choice;

    do
    {
        system("cls");

        printf("\n========== TRANSACTION HISTORY ==========");

        printf("\n\n1. View Inward Transactions");
        printf("\n2. View Outward Transactions");
        printf("\n3. Search Inward Transaction");
        printf("\n4. Search Outward Transaction");
        printf("\n5. Return to Main Menu");

        printf("\n\nEnter your choice: ");
        choice = readCharInput();

        switch (choice)
        {
        case '1':
            viewInwardTransactions();
            break;

        case '2':
            viewOutwardTransactions();
            break;

        case '3':
            searchInwardTransaction();
            break;

        case '4':
            searchOutwardTransaction();
            break;

        case '5':
            return;

        default:
            printf("\nInvalid Choice!");
        }

        printf("\n\nPress any key to continue...");
        getch();

    } while (1);
}