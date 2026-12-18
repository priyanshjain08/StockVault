#include "stockvault.h"
#include <stdio.h>
#include <conio.h>
#include <stdlib.h>
void productMenu()
{
    char choice;

    do
    {
        system("cls");

        printf("\n========== PRODUCT MANAGEMENT ==========\n");

        printf("\n1. Add Product");
        printf("\n2. View Products");
        printf("\n3. Search Product");
        printf("\n4. Delete Product");
        printf("\n5. Recycle Bin");
        printf("\n6. Return to Main Menu");

        printf("\n\nEnter your choice: ");

        choice = getch();

        switch (choice)
        {
        case '1':
            addProduct();
            break;

        case '2':
            viewProducts();
            break;

        case '3':
            searchProduct();
            break;

        case '4':
            deleteProduct();
            break;

        case '5':
            recycleBinMenu();
            break;

        case '6':
            return;

        default:
            printf("\nInvalid Choice!");
        }

        printf("\n\nPress any key to continue...");
        getch();

    } while (1);
}

void addProduct()
{
    struct Product p;
    FILE *fp;
    int nextID = 1;

    // Generate automatic Product ID
    fp = fopen("data/products.txt", "r");

    if (fp != NULL)
    {
        struct Product temp;

        while (fscanf(fp, "%d|%49[^|]|%29[^|]|%d|%f",
                      &temp.productID,
                      temp.productName,
                      temp.category,
                      &temp.quantity,
                      &temp.price) == 5)
        {
            if (temp.productID >= nextID)
            {
                nextID = temp.productID + 1;
            }
        }

        fclose(fp);
    }

    p.productID = nextID;

    printf("\n========== ADD PRODUCT ==========\n");

    printf("\nGenerated Product ID: %d", p.productID);

    printf("\n\nEnter Product Name: ");
    getString("", p.productName, sizeof(p.productName));

    printf("Enter Category: ");
    getString("", p.category, sizeof(p.category));

    printf("Enter Quantity: ");
    p.quantity = getInteger("", 0, 2147483647);

    printf("Enter Price: ");
    p.price = getFloat("", 0.01f, 1000000000.0f);

    fp = fopen("data/products.txt", "a");

    if (fp == NULL)
    {
        printf("\nError opening file!");
        return;
    }

    fprintf(fp, "%d|%s|%s|%d|%.2f\n",
            p.productID,
            p.productName,
            p.category,
            p.quantity,
            p.price);

    fclose(fp);

    printf("\n\nProduct added successfully!");
}

void viewProducts()
{
    struct Product p;
    FILE *fp;

    fp = fopen("data/products.txt", "r");

    if (fp == NULL)
    {
        printf("\nNo products found!");
        return;
    }

    printf("\n========== PRODUCT LIST ==========\n");

    printf("\n%-10s %-20s %-15s %-10s %-10s\n",
           "ID", "Name", "Category", "Quantity", "Price");

    printf("----------------------------------------------------------------\n");

    while (fscanf(fp, "%d|%49[^|]|%29[^|]|%d|%f",
                  &p.productID,
                  p.productName,
                  p.category,
                  &p.quantity,
                  &p.price) == 5)
    {
        printf("%-10d %-20s %-15s %-10d %-10.2f\n",
               p.productID,
               p.productName,
               p.category,
               p.quantity,
               p.price);
    }

    fclose(fp);
}

void searchProduct()
{
    struct Product p;
    FILE *fp;
    int searchID;
    int found = 0;

    printf("\n========== SEARCH PRODUCT ==========\n");

    printf("\nEnter Product ID: ");
    searchID = getInteger("", 1, 2147483647);

    fp = fopen("data/products.txt", "r");

    if (fp == NULL)
    {
        printf("\nNo products available!");
        return;
    }

    while (fscanf(fp, "%d|%49[^|]|%29[^|]|%d|%f",
                  &p.productID,
                  p.productName,
                  p.category,
                  &p.quantity,
                  &p.price) == 5)
    {
        if (p.productID == searchID)
        {
            printf("\nProduct Found!");
            printf("\n----------------------------------");

            printf("\nProduct ID   : %d", p.productID);
            printf("\nProduct Name : %s", p.productName);
            printf("\nCategory     : %s", p.category);
            printf("\nQuantity     : %d", p.quantity);
            printf("\nPrice        : %.2f", p.price);

            printf("\n----------------------------------");

            found = 1;
            break;
        }
    }

    if (found == 0)
    {
        printf("\nProduct with ID %d not found!", searchID);
    }

    fclose(fp);
}

void deleteProduct()
{
    struct Product p;
    FILE *fp, *temp, *recycle;
    int deleteID;
    char choice;
    int found = 0;

    printf("\n========== DELETE PRODUCT ==========");

    printf("\n1. Temporarily Delete");
    printf("\n2. Permanently Delete");

    printf("\n\nEnter your choice: ");
    choice = getch();

    if (choice != '1' && choice != '2')
    {
        printf("\nInvalid Choice!");
        return;
    }

    printf("\nEnter Product ID: ");
    deleteID = getInteger("", 1, 2147483647);

    fp = fopen("data/products.txt", "r");

    if (fp == NULL)
    {
        printf("\nNo products available!");
        return;
    }

    temp = fopen("data/temp.txt", "w");

    if (temp == NULL)
    {
        printf("\nError creating temporary file!");
        fclose(fp);
        return;
    }

    if (choice == '1')
    {
        recycle = fopen("data/deleted_products.txt", "a");

        if (recycle == NULL)
        {
            printf("\nError opening Recycle Bin!");
            fclose(fp);
            fclose(temp);
            remove("data/temp.txt");
            return;
        }
    }

    while (fscanf(fp, "%d|%49[^|]|%29[^|]|%d|%f",
                  &p.productID,
                  p.productName,
                  p.category,
                  &p.quantity,
                  &p.price) == 5)
    {
        if (p.productID == deleteID)
        {
            found = 1;

            if (choice == '1')
            {
                fprintf(recycle, "%d|%s|%s|%d|%.2f\n",
                        p.productID,
                        p.productName,
                        p.category,
                        p.quantity,
                        p.price);
            }
        }
        else
        {
            fprintf(temp, "%d|%s|%s|%d|%.2f\n",
                    p.productID,
                    p.productName,
                    p.category,
                    p.quantity,
                    p.price);
        }
    }

    fclose(fp);
    fclose(temp);

    if (choice == '1')
    {
        fclose(recycle);
    }

    if (found == 0)
    {
        printf("\nProduct not found!");

        remove("data/temp.txt");
        return;
    }

    remove("data/products.txt");

    if (rename("data/temp.txt", "data/products.txt") != 0)
    {
        printf("\nError updating products file!");
        return;
    }

    if (choice == '1')
    {
        printf("\nProduct moved to Recycle Bin successfully!");
    }
    else
    {
        printf("\nProduct permanently deleted!");
    }
}

void restoreProduct()
{
    struct Product p;
    FILE *fp, *temp, *products;

    int restoreID;
    int found = 0;

    printf("\n========== RESTORE PRODUCT ==========");

    printf("\nEnter Product ID to Restore: ");
    restoreID = getInteger("", 1, 2147483647);

    fp = fopen("data/deleted_products.txt", "r");

    if (fp == NULL)
    {
        printf("\nRecycle Bin is empty!");
        return;
    }

    temp = fopen("data/temp.txt", "w");

    if (temp == NULL)
    {
        printf("\nError creating temporary file!");
        fclose(fp);
        return;
    }

    products = fopen("data/products.txt", "a");

    if (products == NULL)
    {
        printf("\nError opening products file!");

        fclose(fp);
        fclose(temp);

        remove("data/temp.txt");

        return;
    }

    while (fscanf(fp, "%d|%49[^|]|%29[^|]|%d|%f",
                  &p.productID,
                  p.productName,
                  p.category,
                  &p.quantity,
                  &p.price) == 5)
    {
        if (p.productID == restoreID)
        {
            fprintf(products, "%d|%s|%s|%d|%.2f\n",
                    p.productID,
                    p.productName,
                    p.category,
                    p.quantity,
                    p.price);

            found = 1;
        }
        else
        {
            fprintf(temp, "%d|%s|%s|%d|%.2f\n",
                    p.productID,
                    p.productName,
                    p.category,
                    p.quantity,
                    p.price);
        }
    }

    fclose(fp);
    fclose(temp);
    fclose(products);

    if (found == 0)
    {
        printf("\nProduct not found in Recycle Bin!");

        remove("data/temp.txt");
        return;
    }

    if (remove("data/deleted_products.txt") != 0)
    {
        perror("\nError updating Recycle Bin!");
        return;
    }

    if (rename("data/temp.txt", "data/deleted_products.txt") != 0)
    {
        perror("\nError updating Recycle Bin!");
        return;
    }

    printf("\nProduct restored successfully!");
}

void viewDeletedProducts()
{
    struct Product p;
    FILE *fp;
    int found = 0;

    fp = fopen("data/deleted_products.txt", "r");

    if (fp == NULL)
    {
        printf("\nRecycle Bin is empty!");
        return;
    }

    printf("\n========== RECYCLE BIN ==========\n");

    printf("\n%-10s %-20s %-15s %-10s %-10s\n",
           "ID", "Name", "Category", "Quantity", "Price");

    printf("----------------------------------------------------------------\n");

    while (fscanf(fp, "%d|%49[^|]|%29[^|]|%d|%f",
                  &p.productID,
                  p.productName,
                  p.category,
                  &p.quantity,
                  &p.price) == 5)
    {
        printf("%-10d %-20s %-15s %-10d %-10.2f\n",
               p.productID,
               p.productName,
               p.category,
               p.quantity,
               p.price);

        found = 1;
    }

    if (found == 0)
    {
        printf("\nRecycle Bin is empty!");
    }

    fclose(fp);
}

void recycleBinMenu()
{
    char choice;

    do
    {
        system("cls");

        printf("\n========== RECYCLE BIN ==========\n");

        printf("\n1. View Deleted Products");
        printf("\n2. Restore Deleted Product");
        printf("\n3. Permanently Delete Product");
        printf("\n4. Empty Recycle Bin");
        printf("\n5. Return to Product Menu");

        printf("\n\nEnter your choice: ");

        choice = getch();

        switch (choice)
        {
        case '1':
            viewDeletedProducts();
            break;

        case '2':
            restoreProduct();
            break;

        case '3':
            permanentlyDeleteProduct();
            break;

        case '4':
            emptyRecycleBin();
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

void permanentlyDeleteProduct()
{
    struct Product p;
    FILE *fp, *temp;

    int deleteID;
    int found = 0;

    printf("\n========== PERMANENTLY DELETE PRODUCT ==========");

    printf("\nEnter Product ID to permanently delete: ");
    deleteID = getInteger("", 1, 2147483647);

    // STEP 1: Open files
    fp = fopen("data/deleted_products.txt", "r");

    if (fp == NULL)
    {
        printf("\nRecycle Bin is empty!");
        return;
    }

    temp = fopen("data/temp.txt", "w");

    if (temp == NULL)
    {
        printf("\nError creating temporary file!");
        fclose(fp);
        return;
    }

    // STEP 2: Read products and skip the selected product
    while (fscanf(fp, "%d|%49[^|]|%29[^|]|%d|%f",
                  &p.productID, p.productName, p.category,
                  &p.quantity, &p.price) == 5)
    {
        if (p.productID == deleteID)
        {
            found = 1;
        }
        else
        {
            fprintf(temp, "%d|%s|%s|%d|%.2f\n",
                    p.productID, p.productName, p.category,
                    p.quantity, p.price);
        }
    }

    fclose(fp);
    fclose(temp);

    if (found == 0)
    {
        printf("\nProduct not found in Recycle Bin!");
        remove("data/temp.txt");
        return;
    }

    if (rename("data/deleted_products.txt", "data/deleted_products_backup.txt") != 0)
    {
        perror("\nError creating backup");
        remove("data/temp.txt");
        return;
    }

    if (rename("data/temp.txt", "data/deleted_products.txt") != 0)
    {
        perror("\nError updating Recycle Bin");

        rename("data/deleted_products_backup.txt", "data/deleted_products.txt");
        return;
    }

    remove("data/deleted_products_backup.txt");

    printf("\nProduct permanently deleted successfully!");
}

void emptyRecycleBin()
{
    FILE *fp;

    char confirm;

    printf("\n========== EMPTY RECYCLE BIN ==========");

    printf("\nAre you sure you want to permanently delete ALL deleted products? (Y/N): ");
    confirm = getch();

    if (confirm == 'Y' || confirm == 'y')
    {
        fp = fopen("data/deleted_products.txt", "w");

        if (fp == NULL)
        {
            printf("\nError opening Recycle Bin!");
            return;
        }

        fclose(fp);

        printf("\nRecycle Bin emptied successfully!");
    }
    else if (confirm == 'N' || confirm == 'n')
    {
        printf("\nOperation cancelled!");
    }
    else
    {
        printf("\nInvalid confirmation!");
    }
}
