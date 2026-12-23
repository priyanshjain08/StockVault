#include "stockvault.h"
#include <stdio.h>
#include <conio.h>
#include <stdlib.h>

void storageMenu()
{
    char choice;

    do
    {
        system("cls");

        printf("\n========== STORAGE MANAGEMENT ==========");

        printf("\n\n1. Add Storage Location");
        printf("\n2. View Storage Locations");
        printf("\n3. Search Storage Location");
        printf("\n4. Update Storage Location");
        printf("\n5. Delete Storage Location");
        printf("\n6. Storage Recycle Bin");
        printf("\n7. Return to Main Menu");

        choice = getMenuChoice("\n\nEnter your choice: ");

        switch (choice)
        {
        case '1':
            addLocation();
            break;
        case '2':
            viewLocations();
            break;
        case '3':
            searchLocation();
            break;
        case '4':
            updateLocation();
            break;
        case '5':
            deleteLocation();
            break;
        case '6':
            storageRecycleBinMenu();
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
void addLocation()
{
    struct Location l;
    FILE *fp;

    int maxID = 0;

    printf("\n========== ADD STORAGE LOCATION ==========\n");

    fp = fopen("data/locations.txt", "r");

    if (fp != NULL)
    {
        while (fscanf(fp, "%d|%49[^|]|%29[^|]|%19[^|]|%d",
                      &l.locationID, l.locationName,
                      l.section, l.rackNumber,
                      &l.capacity) == 5)
        {
            if (l.locationID > maxID)
                maxID = l.locationID;
        }

        fclose(fp);
    }

    l.locationID = maxID + 1;

    printf("\nGenerated Location ID: %d", l.locationID);

    getName("\n\nEnter Location Name: ", l.locationName, sizeof(l.locationName));

    getName("Enter Section Name: ", l.section, sizeof(l.section));

    getCode("Enter Rack Number: ", l.rackNumber, sizeof(l.rackNumber));

    l.capacity = getInteger("Enter Storage Capacity: ", 1, 2147483647);

    fp = fopen("data/locations.txt", "a");

    if (fp == NULL)
    {
        printf("\nError opening Locations file!");
        return;
    }

    fprintf(fp, "%d|%s|%s|%s|%d\n",
            l.locationID, l.locationName,
            l.section, l.rackNumber,
            l.capacity);

    fclose(fp);

    printf("\nStorage location added successfully!");
}

void viewLocations()
{
    struct Location l;
    FILE *fp;
    int found = 0;

    printf("\n========== ALL STORAGE LOCATIONS ==========\n");

    fp = fopen("data/locations.txt", "r");

    if (fp == NULL)
    {
        printf("\nNo storage locations available!");
        return;
    }

    printf("\n%-5s %-25s %-20s %-15s %-10s",
           "ID", "LOCATION NAME", "SECTION",
           "RACK NUMBER", "CAPACITY");

    printf("\n--------------------------------------------------------------------------");

    while (fscanf(fp, "%d|%49[^|]|%29[^|]|%19[^|]|%d",
                  &l.locationID, l.locationName,
                  l.section, l.rackNumber,
                  &l.capacity) == 5)
    {
        printf("\n%-5d %-25s %-20s %-15s %-10d",
               l.locationID, l.locationName,
               l.section, l.rackNumber,
               l.capacity);

        found = 1;
    }

    if (found == 0)
        printf("\nNo location records found!");

    fclose(fp);
}

void searchLocation()
{
    struct Location l;
    FILE *fp;

    int searchID;
    int found = 0;

    printf("\n========== SEARCH STORAGE LOCATION ==========");

    searchID = getInteger("\nEnter Location ID: ", 1, 2147483647);

    fp = fopen("data/locations.txt", "r");

    if (fp == NULL)
    {
        printf("\nNo storage locations available!");
        return;
    }

    while (fscanf(fp, "%d|%49[^|]|%29[^|]|%19[^|]|%d",
                  &l.locationID, l.locationName,
                  l.section, l.rackNumber,
                  &l.capacity) == 5)
    {
        if (l.locationID == searchID)
        {
            printf("\n\nLocation Found!");

            printf("\nLocation ID: %d", l.locationID);
            printf("\nLocation Name: %s", l.locationName);
            printf("\nSection: %s", l.section);
            printf("\nRack Number: %s", l.rackNumber);
            printf("\nCapacity: %d", l.capacity);

            found = 1;
            break;
        }
    }

    if (found == 0)
        printf("\nStorage location not found!");

    fclose(fp);
}

void updateLocation()
{
    struct Location l;
    FILE *fp, *temp;

    int updateID;
    int found = 0;
    char choice;

    printf("\n========== UPDATE STORAGE LOCATION ==========");

    updateID = getInteger("\nEnter Location ID: ", 1, 2147483647);

    fp = fopen("data/locations.txt", "r");

    if (fp == NULL)
    {
        printf("\nNo storage locations available!");
        return;
    }

    temp = fopen("data/temp.txt", "w");

    if (temp == NULL)
    {
        printf("\nError creating temporary file!");
        fclose(fp);
        return;
    }
    while (fscanf(fp, "%d|%49[^|]|%29[^|]|%19[^|]|%d",
                  &l.locationID, l.locationName,
                  l.section, l.rackNumber,
                  &l.capacity) == 5)
    {
        if (l.locationID == updateID)
        {
            found = 1;

            printf("\nLocation Found!");

            printf("\nLocation Name: %s", l.locationName);
            printf("\nSection: %s", l.section);
            printf("\nRack Number: %s", l.rackNumber);
            printf("\nCapacity: %d", l.capacity);

            printf("\n\n========== UPDATE OPTIONS ==========");
            printf("\n1. Update Location Name");
            printf("\n2. Update Section");
            printf("\n3. Update Rack Number");
            printf("\n4. Update Capacity");
            printf("\n5. Update All Details");
            printf("\n6. Cancel");

            choice = getMenuChoice("\n\nEnter your choice: ");

            switch (choice)
            {
            case '1':
                getName("\nEnter New Location Name: ", l.locationName, sizeof(l.locationName));
                break;

            case '2':
                getName("\nEnter New Section: ", l.section, sizeof(l.section));
                break;

            case '3':
                getCode("\nEnter New Rack Number: ", l.rackNumber, sizeof(l.rackNumber));
                break;

            case '4':
                l.capacity = getInteger("\nEnter New Capacity: ", 1, 2147483647);
                break;

            case '5':
                getName("\nEnter New Location Name: ", l.locationName, sizeof(l.locationName));

                getName("Enter New Section: ", l.section, sizeof(l.section));

                getCode("Enter New Rack Number: ", l.rackNumber, sizeof(l.rackNumber));

                l.capacity = getInteger("Enter New Capacity: ", 1, 2147483647);
                break;

            case '6':
                printf("\nUpdate cancelled!");
                break;

            default:
                printf("\nInvalid Choice!");
            }

            fprintf(temp, "%d|%s|%s|%s|%d\n",
                    l.locationID, l.locationName,
                    l.section, l.rackNumber,
                    l.capacity);
        }
        else
        {
            fprintf(temp, "%d|%s|%s|%s|%d\n",
                    l.locationID, l.locationName,
                    l.section, l.rackNumber,
                    l.capacity);
        }
    }

    fclose(fp);
    fclose(temp);

    if (found == 0)
    {
        printf("\nStorage location not found!");
        remove("data/temp.txt");
        return;
    }

    if (choice == '6' || (choice != '1' && choice != '2' &&
                          choice != '3' && choice != '4' &&
                          choice != '5'))
    {
        remove("data/temp.txt");
        return;
    }

        remove("data/locations_backup.txt");

    if (rename("data/locations.txt", "data/locations_backup.txt") != 0)
    {
        perror("\nError creating backup");
        remove("data/temp.txt");
        return;
    }

    if (rename("data/temp.txt", "data/locations.txt") != 0)
    {
        perror("\nError updating locations file");

        rename("data/locations_backup.txt", "data/locations.txt");
        return;
    }

    remove("data/locations_backup.txt");

    printf("\nStorage location updated successfully!");
}

void deleteLocation()
{
    struct Location l;
    FILE *fp, *temp;

    int deleteID;
    int found = 0;
    int deleted = 0;
    char choice;
    char confirm;

    printf("\n========== DELETE STORAGE LOCATION ==========");

    deleteID = getInteger("\nEnter Location ID: ", 1, 2147483647);

    fp = fopen("data/locations.txt", "r");

    if (fp == NULL)
    {
        printf("\nNo storage locations available!");
        return;
    }

    temp = fopen("data/temp.txt", "w");

    if (temp == NULL)
    {
        printf("\nError creating temporary file!");
        fclose(fp);
        return;
    }
    while (fscanf(fp, "%d|%49[^|]|%29[^|]|%19[^|]|%d",
                  &l.locationID, l.locationName,
                  l.section, l.rackNumber,
                  &l.capacity) == 5)
    {
        if (l.locationID == deleteID)
        {
            found = 1;

            printf("\nLocation Found!");

            printf("\nLocation Name: %s", l.locationName);
            printf("\nSection: %s", l.section);
            printf("\nRack Number: %s", l.rackNumber);
            printf("\nCapacity: %d", l.capacity);

            printf("\n\n========== DELETE OPTIONS ==========");
            printf("\n1. Temporarily Delete");
            printf("\n2. Permanently Delete");
            printf("\n3. Cancel");

            choice = getMenuChoice("\n\nEnter your choice: ");

            if (choice == '1' || choice == '2')
            {
                confirm = getMenuChoice("\n\nAre you sure? (Y/N): ");

                if (confirm == 'Y' || confirm == 'y')
                {
                    deleted = 1;

                    if (choice == '1')
                    {
                        FILE *dfp = fopen("data/deleted_locations.txt", "a");

                        if (dfp == NULL)
                        {
                            printf("\nError opening deleted locations file!");
                            deleted = 0;
                        }
                        else
                        {
                            fprintf(dfp, "%d|%s|%s|%s|%d\n",
                                    l.locationID, l.locationName,
                                    l.section, l.rackNumber,
                                    l.capacity);

                            fclose(dfp);

                            printf("\nLocation moved to Recycle Bin!");
                        }
                    }
                    else
                    {
                        printf("\nLocation permanently deleted!");
                    }
                }
                else
                {
                    printf("\nDeletion cancelled!");
                }
            }
            else
            {
                printf("\nDeletion cancelled!");
            }
        }
        else
        {
            fprintf(temp, "%d|%s|%s|%s|%d\n",
                    l.locationID, l.locationName,
                    l.section, l.rackNumber,
                    l.capacity);
        }
    }

    fclose(fp);
    fclose(temp);

    if (found == 0)
    {
        printf("\nStorage location not found!");
        remove("data/temp.txt");
        return;
    }

    if (deleted == 0)
    {
        remove("data/temp.txt");
        return;
    }

    remove("data/locations_backup.txt");

    if (rename("data/locations.txt", "data/locations_backup.txt") != 0)
    {
        perror("\nError creating backup");
        remove("data/temp.txt");
        return;
    }

    if (rename("data/temp.txt", "data/locations.txt") != 0)
    {
        perror("\nError updating locations file");

        rename("data/locations_backup.txt", "data/locations.txt");
        return;
    }

    remove("data/locations_backup.txt");

    printf("\nStorage location deleted successfully!");
}

void viewDeletedLocations()
{
    struct Location l;
    FILE *fp;

    int found = 0;

    printf("\n========== DELETED STORAGE LOCATIONS ==========\n");

    fp = fopen("data/deleted_locations.txt", "r");

    if (fp == NULL)
    {
        printf("\nRecycle Bin is empty!");
        return;
    }

    printf("\n%-5s %-25s %-20s %-15s %-10s",
           "ID", "LOCATION NAME", "SECTION",
           "RACK NUMBER", "CAPACITY");

    printf("\n--------------------------------------------------------------------------");

    while (fscanf(fp, "%d|%49[^|]|%29[^|]|%19[^|]|%d",
                  &l.locationID, l.locationName,
                  l.section, l.rackNumber,
                  &l.capacity) == 5)
    {
        printf("\n%-5d %-25s %-20s %-15s %-10d",
               l.locationID, l.locationName,
               l.section, l.rackNumber,
               l.capacity);

        found = 1;
    }

    if (found == 0)
        printf("\nNo deleted locations found!");

    fclose(fp);
}

void restoreLocation()
{
    struct Location l;
    FILE *fp, *temp, *afp;

    int restoreID;
    int found = 0;
    int restored = 0;

    printf("\n========== RESTORE STORAGE LOCATION ==========");

    restoreID = getInteger("\nEnter Location ID: ", 1, 2147483647);

    fp = fopen("data/deleted_locations.txt", "r");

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
    afp = fopen("data/locations.txt", "a");

    if (afp == NULL)
    {
        printf("\nError opening locations file!");
        fclose(fp);
        fclose(temp);
        remove("data/temp.txt");
        return;
    }

    while (fscanf(fp, "%d|%49[^|]|%29[^|]|%19[^|]|%d",
                  &l.locationID, l.locationName,
                  l.section, l.rackNumber,
                  &l.capacity) == 5)
    {
        if (l.locationID == restoreID)
        {
            found = 1;

            printf("\nLocation Found!");
            printf("\nLocation Name: %s", l.locationName);
            printf("\nSection: %s", l.section);
            printf("\nRack Number: %s", l.rackNumber);
            printf("\nCapacity: %d", l.capacity);

            printf("\n\nRestoring location...");
            fprintf(afp, "%d|%s|%s|%s|%d\n",
                    l.locationID, l.locationName,
                    l.section, l.rackNumber,
                    l.capacity);

            restored = 1;

            printf("\nLocation restored successfully!");
        }
        else
        {
            fprintf(temp, "%d|%s|%s|%s|%d\n",
                    l.locationID, l.locationName,
                    l.section, l.rackNumber,
                    l.capacity);
        }
    }
    fclose(fp);
    fclose(temp);
    fclose(afp);

    if (found == 0)
    {
        printf("\nDeleted location not found!");
        remove("data/temp.txt");
        return;
    }

    if (restored == 0)
    {
        remove("data/temp.txt");
        return;
    }
    remove("data/deleted_locations_backup.txt");

    if (rename("data/deleted_locations.txt",
               "data/deleted_locations_backup.txt") != 0)
    {
        perror("\nError creating backup");
        remove("data/temp.txt");
        return;
    }

    if (rename("data/temp.txt", "data/deleted_locations.txt") != 0)
    {
        perror("\nError updating deleted locations file");

        rename("data/deleted_locations_backup.txt",
               "data/deleted_locations.txt");

        return;
    }

    remove("data/deleted_locations_backup.txt");

    printf("\nRecycle Bin updated successfully!");
}

void permanentlyDeleteLocation()
{
    struct Location l;
    FILE *fp, *temp;

    int deleteID;
    int found = 0;
    char confirm;

    printf("\n========== PERMANENTLY DELETE LOCATION ==========");

    deleteID = getInteger("\nEnter Location ID: ", 1, 2147483647);

    fp = fopen("data/deleted_locations.txt", "r");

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
    while (fscanf(fp, "%d|%49[^|]|%29[^|]|%19[^|]|%d",
                  &l.locationID, l.locationName,
                  l.section, l.rackNumber,
                  &l.capacity) == 5)
    {
        if (l.locationID == deleteID)
        {
            found = 1;

            printf("\nLocation Found!");
            printf("\nLocation Name: %s", l.locationName);
            printf("\nSection: %s", l.section);
            printf("\nRack Number: %s", l.rackNumber);
            printf("\nCapacity: %d", l.capacity);

            confirm = getMenuChoice("\n\nAre you sure you want to permanently delete this location? (Y/N): ");
            if (confirm == 'Y' || confirm == 'y')
            {
                printf("\nLocation permanently deleted!");
            }
            else
            {
                printf("\nDeletion cancelled!");

                fprintf(temp, "%d|%s|%s|%s|%d\n",
                        l.locationID, l.locationName,
                        l.section, l.rackNumber,
                        l.capacity);
            }
        }
        else
        {
            fprintf(temp, "%d|%s|%s|%s|%d\n",
                    l.locationID, l.locationName,
                    l.section, l.rackNumber,
                    l.capacity);
        }
    }
    fclose(fp);
    fclose(temp);

    if (found == 0)
    {
        printf("\nDeleted location not found!");
        remove("data/temp.txt");
        return;
    }

    if (confirm != 'Y' && confirm != 'y')
    {
        remove("data/temp.txt");
        return;
    }
    remove("data/deleted_locations_backup.txt");

    if (rename("data/deleted_locations.txt",
               "data/deleted_locations_backup.txt") != 0)
    {
        perror("\nError creating backup");
        remove("data/temp.txt");
        return;
    }

    if (rename("data/temp.txt", "data/deleted_locations.txt") != 0)
    {
        perror("\nError updating deleted locations file");

        rename("data/deleted_locations_backup.txt",
               "data/deleted_locations.txt");

        return;
    }

    remove("data/deleted_locations_backup.txt");

    printf("\nLocation permanently deleted successfully!");
}

void emptyStorageRecycleBin()
{
    FILE *fp;
    char confirm;

    printf("\n========== EMPTY STORAGE RECYCLE BIN ==========");

    fp = fopen("data/deleted_locations.txt", "r");

    if (fp == NULL)
    {
        printf("\nRecycle Bin is already empty!");
        return;
    }

    fclose(fp);

    confirm = getMenuChoice("\nAre you sure you want to permanently delete ALL deleted locations? (Y/N): ");
    if (confirm == 'Y' || confirm == 'y')
    {
        fp = fopen("data/deleted_locations.txt", "w");

        if (fp == NULL)
        {
            printf("\nError emptying Recycle Bin!");
            return;
        }

        fclose(fp);

        printf("\nStorage Recycle Bin emptied successfully!");
    }
    else
    {
        printf("\nOperation cancelled!");
    }
}

void storageRecycleBinMenu()
{
    char choice;

    do
    {
        system("cls");

        printf("\n========== STORAGE RECYCLE BIN ==========");

        printf("\n\n1. View Deleted Locations");
        printf("\n2. Restore Deleted Location");
        printf("\n3. Permanently Delete Location");
        printf("\n4. Empty Recycle Bin");
        printf("\n5. Return to Storage Menu");

        choice = getMenuChoice("\n\nEnter your choice: ");

        switch (choice)
        {
        case '1':
            viewDeletedLocations();
            break;
        case '2':
            restoreLocation();
            break;
        case '3':
            permanentlyDeleteLocation();
            break;
        case '4':
            emptyStorageRecycleBin();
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
