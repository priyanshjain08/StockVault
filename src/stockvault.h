#ifndef STOCKVAULT_H
#define STOCKVAULT_H

struct Product
{
    int productID;
    char productName[50];
    char category[30];
    int quantity;
    float price;
};

struct Supplier
{
    int supplierID;
    char supplierName[50];
    char contactPerson[50];
    char phone[15];
    char email[50];
};

struct Location
{
    int locationID;
    char locationName[50];
    char section[30];
    char rackNumber[20];
    int capacity;
};

// Dashboard
void dashboard();

// Inventory
void showInventorySummary();

// Products
void productMenu();
void addProduct();
void viewProducts();
void searchProduct();
void deleteProduct();
void restoreProduct();
void viewDeletedProducts();
void recycleBinMenu();
void permanentlyDeleteProduct();
void emptyRecycleBin();

// Suppliers
void supplierMenu();
void addSupplier();
void viewSuppliers();
void searchSupplier();
void updateSupplier();
void deleteSupplier();

void supplierRecycleBinMenu();
void viewDeletedSuppliers();
void restoreSupplier();
void permanentlyDeleteSupplier();
void emptySupplierRecycleBin();

// Storage Management
void storageMenu();
void addLocation();
void viewLocations();
void searchLocation();
void updateLocation();
void deleteLocation();
void storageRecycleBinMenu();
void viewDeletedLocations();
void restoreLocation();
void permanentlyDeleteLocation();
void emptyStorageRecycleBin();

// Inventory Management
void inventoryMenu();
void showInventorySummary();
void viewInventory();
void lowStockReport();
void outOfStockReport();
void searchInventory();
void stockOverview();

// Transactions
void stockInwardMenu();
void stockOutwardMenu();
void transactionMenu();

// Reports
void reportsMenu();

int getInteger(char message[], int min, int max);
float getFloat(char message[], float min, float max);
void getString(char message[], char input[], int size);
void getName(char message[], char input[], int size);
void getPersonName(char message[], char input[], int size);
void getCategory(char message[], char input[], int size);
void getCode(char message[], char input[], int size);
void getPhone(char message[], char input[], int size);
void getEmail(char message[], char input[], int size);
char getMenuChoice(char message[]);

#endif