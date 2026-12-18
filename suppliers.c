#include "stockvault.h"
#include <stdio.h>
#include <conio.h>
#include <stdlib.h>

void supplierMenu()
{
    char choice;

    do
    {
        system("cls");

        printf("\n========== SUPPLIER MANAGEMENT ==========");

        printf("\n\n1. Add Supplier");
        printf("\n2. View Suppliers");
        printf("\n3. Search Supplier");
        printf("\n4. Update Supplier Details");
        printf("\n5. Delete Supplier");
        printf("\n6. Supplier Recycle Bin");
        printf("\n7. Return to Main Menu");

        printf("\n\nEnter your choice: ");

        choice = readCharInput();
        // printf("\n");

        switch (choice)
        {
        case '1':
            addSupplier();
            break;

        case '2':
            viewSuppliers();
            break;

        case '3':
            searchSupplier();
            break;

        case '4':
            updateSupplier();
            break;

        case '5':
            deleteSupplier();
            break;

        case '6':
            supplierRecycleBinMenu();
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

void addSupplier()
{
    struct Supplier s;

    FILE *fp;

    int maxID = 0;

    printf("\n========== ADD NEW SUPPLIER ==========\n");
    fp = fopen("data/suppliers.txt", "r");

    if (fp != NULL)
    {
        while (fscanf(fp, "%d|%49[^|]|%49[^|]|%14[^|]|%49[^\n]",
                      &s.supplierID, s.supplierName,
                      s.contactPerson, s.phone, s.email) == 5)
        {
            if (s.supplierID > maxID)
            {
                maxID = s.supplierID;
            }
        }

        fclose(fp);
    }

    s.supplierID = maxID + 1;

    printf("\nGenerated Supplier ID: %d", s.supplierID);
    printf("\n\nEnter Supplier Name: ");
    getString("", s.supplierName, sizeof(s.supplierName));

    printf("Enter Contact Person: ");
    getString("", s.contactPerson, sizeof(s.contactPerson));

    printf("Enter Phone Number: ");
    getString("", s.phone, sizeof(s.phone));

    printf("Enter Email Address: ");
    getString("", s.email, sizeof(s.email));

    fp = fopen("data/suppliers.txt", "a");

    if (fp == NULL)
    {
        printf("\nError opening Suppliers file!");
        return;
    }

    fprintf(fp, "%d|%s|%s|%s|%s\n",
            s.supplierID,
            s.supplierName,
            s.contactPerson,
            s.phone,
            s.email);

    fclose(fp);

    printf("\nSupplier added successfully!");
}

void viewSuppliers()
{
    struct Supplier s;

    FILE *fp;

    int found = 0;

    printf("\n========== ALL SUPPLIERS ==========\n");
    fp = fopen("data/suppliers.txt", "r");

    if (fp == NULL)
    {
        printf("\nNo suppliers available!");
        return;
    }
    printf("\n%-5s %-25s %-20s %-15s %-30s",
           "ID", "SUPPLIER NAME", "CONTACT PERSON",
           "PHONE", "EMAIL");

    printf("\n-------------------------------------------------------------------------------");

    while (fscanf(fp, "%d|%49[^|]|%49[^|]|%14[^|]|%49[^\n]",
                  &s.supplierID,
                  s.supplierName,
                  s.contactPerson,
                  s.phone,
                  s.email) == 5)
    {
        printf("\n%-5d %-25s %-20s %-15s %-30s",
               s.supplierID,
               s.supplierName,
               s.contactPerson,
               s.phone,
               s.email);

        found = 1;
    }
    if (found == 0)
    {
        printf("\nNo supplier records found!");
    }

    fclose(fp);
}

void searchSupplier()
{
    struct Supplier s;

    FILE *fp;

    int searchID;
    int found = 0;

    printf("\n========== SEARCH SUPPLIER ==========");

    printf("\nEnter Supplier ID: ");
    searchID = getInteger("", 1, 2147483647);
    fp = fopen("data/suppliers.txt", "r");

    if (fp == NULL)
    {
        printf("\nNo suppliers available!");
        return;
    }

    while (fscanf(fp, "%d|%49[^|]|%49[^|]|%14[^|]|%49[^\n]",
                  &s.supplierID,
                  s.supplierName,
                  s.contactPerson,
                  s.phone,
                  s.email) == 5)
    {
        if (s.supplierID == searchID)
        {
            printf("\nSupplier Found!");

            printf("\nSupplier ID: %d", s.supplierID);
            printf("\nSupplier Name: %s", s.supplierName);
            printf("\nContact Person: %s", s.contactPerson);
            printf("\nPhone: %s", s.phone);
            printf("\nEmail: %s", s.email);

            found = 1;
            break;
        }
    }

    if (found == 0)
    {
        printf("\nSupplier not found!");
    }

    fclose(fp);
}

void updateSupplier()
{
    struct Supplier s;

    FILE *fp, *temp;

    int updateID;
    int found = 0;
    char choice;

    printf("\n========== UPDATE SUPPLIER ==========");

    printf("\nEnter Supplier ID: ");
    updateID = getInteger("", 1, 2147483647);
    fp = fopen("data/suppliers.txt", "r");

    if (fp == NULL)
    {
        printf("\nNo suppliers available!");
        return;
    }

    temp = fopen("data/temp.txt", "w");

    if (temp == NULL)
    {
        printf("\nError creating temporary file!");
        fclose(fp);
        return;
    }
    while (fscanf(fp, "%d|%49[^|]|%49[^|]|%14[^|]|%49[^\n]",
                  &s.supplierID,
                  s.supplierName,
                  s.contactPerson,
                  s.phone,
                  s.email) == 5)
    {
        if (s.supplierID == updateID)
        {
            found = 1;

            printf("\nSupplier Found!");
            printf("\nSupplier Name: %s", s.supplierName);
            printf("\nContact Person: %s", s.contactPerson);
            printf("\nPhone: %s", s.phone);
            printf("\nEmail: %s", s.email);

            // add the update menu here next.
            printf("\n\n========== UPDATE OPTIONS ==========");

            printf("\n1. Update Supplier Name");
            printf("\n2. Update Contact Person");
            printf("\n3. Update Phone Number");
            printf("\n4. Update Email Address");
            printf("\n5. Update All Details");
            printf("\n6. Cancel");

            printf("\n\nEnter your choice: ");
            choice = readCharInput();
            printf("\n");

            switch (choice)
            {
            case '1':
                printf("\nEnter New Supplier Name: ");
                getString("", s.supplierName, sizeof(s.supplierName));
                break;

            case '2':
                printf("\nEnter New Contact Person: ");
                getString("", s.contactPerson, sizeof(s.contactPerson));
                break;

            case '3':
                printf("\nEnter New Phone Number: ");
                getString("", s.phone, sizeof(s.phone));
                break;

            case '4':
                printf("\nEnter New Email Address: ");
                getString("", s.email, sizeof(s.email));
                break;

            case '5':
                printf("\nEnter New Supplier Name: ");
                getString("", s.supplierName, sizeof(s.supplierName));

                printf("Enter New Contact Person: ");
                getString("", s.contactPerson, sizeof(s.contactPerson));

                printf("Enter New Phone Number: ");
                getString("", s.phone, sizeof(s.phone));

                printf("Enter New Email Address: ");
                getString("", s.email, sizeof(s.email));
                break;

            case '6':
                printf("\nUpdate cancelled!");
                break;

            default:
                printf("\nInvalid Choice!");
            }

            fprintf(temp, "%d|%s|%s|%s|%s\n",
                    s.supplierID,
                    s.supplierName,
                    s.contactPerson,
                    s.phone,
                    s.email);
        }
        else
        {
            fprintf(temp, "%d|%s|%s|%s|%s\n",
                    s.supplierID,
                    s.supplierName,
                    s.contactPerson,
                    s.phone,
                    s.email);
        }
    }
    fclose(fp);
    fclose(temp);

    if (found == 0)
    {
        printf("\nSupplier not found!");
        remove("data/temp.txt");
        return;
    }

    remove("data/suppliers_backup.txt");

    if (rename("data/suppliers.txt", "data/suppliers_backup.txt") != 0)
    {
        perror("\nError creating backup");
        remove("data/temp.txt");
        return;
    }

    if (rename("data/temp.txt", "data/suppliers.txt") != 0)
    {
        perror("\nError updating suppliers file");
        rename("data/suppliers_backup.txt", "data/suppliers.txt");
        return;
    }

    remove("data/suppliers_backup.txt");

    printf("\nSupplier details updated successfully!");
}

void deleteSupplier()
{
    struct Supplier s;
    FILE *fp, *temp;

    int deleteID;
    int found = 0;
    int deleted = 0;
    char choice;
    char confirm;

    printf("\n========== DELETE SUPPLIER ==========");

    printf("\nEnter Supplier ID: ");
    deleteID = getInteger("", 1, 2147483647);

    fp = fopen("data/suppliers.txt", "r");

    if (fp == NULL)
    {
        printf("\nNo suppliers available!");
        return;
    }

    temp = fopen("data/temp.txt", "w");

    if (temp == NULL)
    {
        printf("\nError creating temporary file!");
        fclose(fp);
        return;
    }

    while (fscanf(fp, "%d|%49[^|]|%49[^|]|%14[^|]|%49[^\n]",
                  &s.supplierID, s.supplierName,
                  s.contactPerson, s.phone, s.email) == 5)
    {
        if (s.supplierID == deleteID)
        {
            found = 1;

            printf("\nSupplier Found!");
            printf("\nSupplier Name: %s", s.supplierName);
            printf("\nContact Person: %s", s.contactPerson);
            printf("\nPhone: %s", s.phone);
            printf("\nEmail: %s", s.email);

            printf("\n\n========== DELETE OPTIONS ==========");
            printf("\n1. Temporarily Delete");
            printf("\n2. Permanently Delete");
            printf("\n3. Cancel");

            printf("\n\nEnter your choice: ");
            choice = readCharInput();
            // printf("%c", choice);
            if (choice == '1' || choice == '2')
            {
                printf("\n\nAre you sure? (Y/N): ");
                confirm = readCharInput();
                // printf("%c", confirm);

                if (confirm == 'Y' || confirm == 'y')
                {
                    deleted = 1;

                    if (choice == '1')
                    {
                        FILE *dfp = fopen("data/deleted_suppliers.txt", "a");

                        if (dfp == NULL)
                        {
                            printf("\nError opening deleted suppliers file!");

                            fprintf(temp, "%d|%s|%s|%s|%s\n",
                                    s.supplierID, s.supplierName,
                                    s.contactPerson, s.phone, s.email);

                            deleted = 0;
                        }
                        else
                        {
                            fprintf(dfp, "%d|%s|%s|%s|%s\n",
                                    s.supplierID, s.supplierName,
                                    s.contactPerson, s.phone, s.email);

                            fclose(dfp);
                            printf("\nSupplier moved to Recycle Bin!");
                        }
                    }
                    else
                    {
                        printf("\nSupplier permanently deleted!");
                    }
                }
                else
                {
                    printf("\nDeletion cancelled!");

                    fprintf(temp, "%d|%s|%s|%s|%s\n",
                            s.supplierID, s.supplierName,
                            s.contactPerson, s.phone, s.email);

                    deleted = 0;
                }
            }
            else
            {
                printf("\nDeletion cancelled!");

                fprintf(temp, "%d|%s|%s|%s|%s\n",
                        s.supplierID, s.supplierName,
                        s.contactPerson, s.phone, s.email);

                deleted = 0;
            }
        }
        else
        {
            fprintf(temp, "%d|%s|%s|%s|%s\n",
                    s.supplierID, s.supplierName,
                    s.contactPerson, s.phone, s.email);
        }
    }

    fclose(fp);
    fclose(temp);

    if (found == 0)
    {
        printf("\nSupplier not found!");
        remove("data/temp.txt");
        return;
    }

    if (deleted == 0)
    {
        remove("data/temp.txt");
        return;
    }

    remove("data/suppliers_backup.txt");

    if (rename("data/suppliers.txt", "data/suppliers_backup.txt") != 0)
    {
        perror("\nError creating backup");
        remove("data/temp.txt");
        return;
    }

    if (rename("data/temp.txt", "data/suppliers.txt") != 0)
    {
        perror("\nError updating suppliers file");
        rename("data/suppliers_backup.txt", "data/suppliers.txt");
        return;
    }

    remove("data/suppliers_backup.txt");
}

void viewDeletedSuppliers()
{
    struct Supplier s;
    FILE *fp;
    int found = 0;

    printf("\n========== DELETED SUPPLIERS ==========");

    fp = fopen("data/deleted_suppliers.txt", "r");

    if (fp == NULL)
    {
        printf("\nRecycle Bin is empty!");
        return;
    }

    printf("\n\n%-5s %-25s %-20s %-15s %-30s",
           "ID", "SUPPLIER NAME", "CONTACT PERSON",
           "PHONE", "EMAIL");

    printf("\n-------------------------------------------------------------------------------");

    while (fscanf(fp, "%d|%49[^|]|%49[^|]|%14[^|]|%49[^\n]",
                  &s.supplierID, s.supplierName,
                  s.contactPerson, s.phone, s.email) == 5)
    {
        printf("\n%-5d %-25s %-20s %-15s %-30s",
               s.supplierID, s.supplierName,
               s.contactPerson, s.phone, s.email);

        found = 1;
    }

    if (found == 0)
        printf("\nNo deleted supplier records found!");

    fclose(fp);
}

void restoreSupplier()
{
    struct Supplier s;
    FILE *fp, *temp;

    int restoreID;
    int found = 0;

    printf("\n========== RESTORE DELETED SUPPLIER ==========");

    printf("\nEnter Supplier ID to restore: ");
    restoreID = getInteger("", 1, 2147483647);

    fp = fopen("data/deleted_suppliers.txt", "r");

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

    while (fscanf(fp, "%d|%49[^|]|%49[^|]|%14[^|]|%49[^\n]",
                  &s.supplierID, s.supplierName,
                  s.contactPerson, s.phone, s.email) == 5)
    {
        if (s.supplierID == restoreID)
        {
            found = 1;

            printf("\nSupplier Found!");
            printf("\nSupplier Name: %s", s.supplierName);

            printf("\n\nRestoring supplier...");

            FILE *sf = fopen("data/suppliers.txt", "a");

            if (sf == NULL)
            {
                printf("\nError opening suppliers file!");

                fprintf(temp, "%d|%s|%s|%s|%s\n",
                        s.supplierID, s.supplierName,
                        s.contactPerson, s.phone, s.email);
            }
            else
            {
                fprintf(sf, "%d|%s|%s|%s|%s\n",
                        s.supplierID, s.supplierName,
                        s.contactPerson, s.phone, s.email);

                fclose(sf);
                printf("\nSupplier restored successfully!");
            }
        }
        else
        {
            fprintf(temp, "%d|%s|%s|%s|%s\n",
                    s.supplierID, s.supplierName,
                    s.contactPerson, s.phone, s.email);
        }
    }

    fclose(fp);
    fclose(temp);

    if (found == 0)
    {
        printf("\nSupplier not found in Recycle Bin!");
        remove("data/temp.txt");
        return;
    }

    remove("data/deleted_suppliers_backup.txt");

    if (rename("data/deleted_suppliers.txt",
               "data/deleted_suppliers_backup.txt") != 0)
    {
        perror("\nError creating backup");
        remove("data/temp.txt");
        return;
    }

    if (rename("data/temp.txt",
               "data/deleted_suppliers.txt") != 0)
    {
        perror("\nError updating Recycle Bin");

        rename("data/deleted_suppliers_backup.txt",
               "data/deleted_suppliers.txt");
        return;
    }

    remove("data/deleted_suppliers_backup.txt");

    printf("\nRecycle Bin updated successfully!");
}

void supplierRecycleBinMenu()
{
    char choice;

    do
    {
        system("cls");

        printf("\n========== SUPPLIER RECYCLE BIN ==========");

        printf("\n\n1. View Deleted Suppliers");
        printf("\n2. Restore Deleted Supplier");
        printf("\n3. Permanently Delete Supplier");
        printf("\n4. Empty Recycle Bin");
        printf("\n5. Return to Supplier Menu");

        printf("\n\nEnter your choice: ");

        choice = readCharInput();

        switch (choice)
        {
        case '1':
            viewDeletedSuppliers();
            break;

        case '2':
            restoreSupplier();
            break;

        case '3':
            permanentlyDeleteSupplier();
            break;

        case '4':
            emptySupplierRecycleBin();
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

void permanentlyDeleteSupplier()
{
    struct Supplier s;
    FILE *fp, *temp;

    int deleteID;
    int found = 0;

    printf("\n========== PERMANENTLY DELETE SUPPLIER ==========");

    printf("\nEnter Supplier ID: ");
    deleteID = getInteger("", 1, 2147483647);

    fp = fopen("data/deleted_suppliers.txt", "r");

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

    while (fscanf(fp, "%d|%49[^|]|%49[^|]|%14[^|]|%49[^\n]",
                  &s.supplierID, s.supplierName,
                  s.contactPerson, s.phone, s.email) == 5)
    {
        if (s.supplierID == deleteID)
        {
            found = 1;

            printf("\nSupplier Found!");
            printf("\nSupplier Name: %s", s.supplierName);
            printf("\nContact Person: %s", s.contactPerson);
            printf("\nPhone: %s", s.phone);
            printf("\nEmail: %s", s.email);

            printf("\n\nAre you sure you want to permanently delete this supplier? (Y/N): ");

            char confirm = getch();

            if (confirm == 'Y' || confirm == 'y')
            {
                printf("\n\nSupplier permanently deleted!");
            }
            else
            {
                printf("\n\nDeletion cancelled!");

                fprintf(temp, "%d|%s|%s|%s|%s\n",
                        s.supplierID, s.supplierName,
                        s.contactPerson, s.phone, s.email);
            }
        }
        else
        {
            fprintf(temp, "%d|%s|%s|%s|%s\n",
                    s.supplierID, s.supplierName,
                    s.contactPerson, s.phone, s.email);
        }
    }

    fclose(fp);
    fclose(temp);

    if (found == 0)
    {
        printf("\nSupplier not found in Recycle Bin!");
        remove("data/temp.txt");
        return;
    }

    remove("data/deleted_suppliers_backup.txt");

    if (rename("data/deleted_suppliers.txt",
               "data/deleted_suppliers_backup.txt") != 0)
    {
        perror("\nError creating backup");
        remove("data/temp.txt");
        return;
    }

    if (rename("data/temp.txt",
               "data/deleted_suppliers.txt") != 0)
    {
        perror("\nError updating Recycle Bin");

        rename("data/deleted_suppliers_backup.txt",
               "data/deleted_suppliers.txt");
        return;
    }

    remove("data/deleted_suppliers_backup.txt");

    printf("\nRecycle Bin updated successfully!");
}

void emptySupplierRecycleBin()
{
    FILE *fp;
    char confirm;

    printf("\n========== EMPTY SUPPLIER RECYCLE BIN ==========");

    printf("\n\nAre you sure you want to permanently delete ALL deleted suppliers? (Y/N): ");

    confirm = readCharInput();

    if (confirm == 'Y' || confirm == 'y')
    {
        fp = fopen("data/deleted_suppliers.txt", "w");

        if (fp == NULL)
        {
            printf("\nError emptying Recycle Bin!");
            return;
        }

        fclose(fp);

        printf("\nSupplier Recycle Bin emptied successfully!");
    }
    else
    {
        printf("\nOperation cancelled!");
    }
}