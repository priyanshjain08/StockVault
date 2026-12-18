# StockVault 📦

### Warehouse & Inventory Management System

StockVault is a menu-driven **C console application** for managing
warehouse inventory. It brings product, supplier, storage-location, and
stock-transaction operations together in one place, with text-file
storage so records remain available between runs.

> **Project:** StockVault\
> **Version:** 1.0\
> **Language:** C\
> **Application type:** Console-based warehouse management system

------------------------------------------------------------------------

## ✨ Features

### 📊 Dashboard

-   View a quick inventory summary.
-   See total products and stock units.
-   Monitor low-stock and out-of-stock items.
-   View the number of registered storage locations.

### 📦 Product Management

-   Add products with automatically generated product IDs.
-   View and search product records.
-   Delete products using the recycle-bin workflow.
-   Restore deleted products.
-   Permanently delete selected products or empty the recycle bin.

### 📥 Stock Inward

-   Record incoming stock for existing products.
-   View inward transaction history.
-   Search inward transactions.

### 📤 Stock Outward

-   Record outgoing stock.
-   View outward transaction history.
-   Search outward transactions.

### 🏢 Supplier Management

-   Add, view, and search suppliers.
-   Update supplier information.
-   Delete and restore supplier records.
-   Manage the supplier recycle bin.

### 🗄️ Storage Location Management

-   Add and view warehouse locations.
-   Search, update, and delete locations.
-   Restore deleted locations.
-   Manage the storage recycle bin.

### 📋 Inventory Management

-   View the complete inventory.
-   Search inventory records.
-   Generate low-stock and out-of-stock views.
-   View an overall stock overview.

### 📑 Reports

Generate reports for: - Complete inventory - Low-stock products -
Out-of-stock products - Stock inward transactions - Stock outward
transactions - Product valuation - Supplier directory - Stock movement
summary

------------------------------------------------------------------------

## 🛠️ Built With

-   **C** -- application logic and data handling
-   **Standard C libraries** -- input/output and file operations
-   **`conio.h`** -- console input functions used by the application
-   **Text files** -- local record storage

------------------------------------------------------------------------

## 📁 Project Structure

``` text
StockVault/
│
├── main.c
├── stockvault.h
├── dashboard.c
├── products.c
├── suppliers.c
├── storage.c
├── inventory.c
├── transactions.c
├── reports.c
├── validation.c
│
└── data/
    ├── products.txt
    ├── deleted_products.txt
    ├── suppliers.txt
    ├── deleted_suppliers.txt
    ├── locations.txt
    ├── deleted_locations.txt
    ├── inward.txt
    └── outward.txt
```

Each source file handles a separate part of the application. The `data/`
directory contains the text files used to store records and transaction
history.

------------------------------------------------------------------------

## ⚙️ Getting Started

### Requirements

-   Windows
-   A C compiler such as **GCC/MinGW**
-   A terminal or IDE configured to compile C programs

> **Note:** This project uses `conio.h` and Windows console commands
> such as `cls`. It is intended to run in a compatible Windows C
> environment. It may require changes to run natively on Linux or macOS.

### Compile

Open a terminal in the project directory (the directory containing
`main.c`) and run:

``` bash
gcc main.c dashboard.c inventory.c products.c reports.c storage.c suppliers.c transactions.c validation.c -o stockvault.exe
```

### Run

``` bash
stockvault.exe
```

Run the program with the **project directory as the working directory**
so it can find the `data/` folder.

------------------------------------------------------------------------

## 💾 Data Storage

StockVault stores its records locally in plain-text files inside
`data/`.

-   Product, supplier, and location records are stored separately.
-   Deleted records are moved to their corresponding recycle-bin files
    when using the temporary-delete option.
-   Inward and outward stock transactions are stored in separate history
    files.

Keep the `data/` folder alongside the application when running the
program. Back it up regularly if you want to preserve your records.

------------------------------------------------------------------------

## 🧪 Input Validation

StockVault includes reusable input-validation functions for integer,
decimal, and text input. These help reject invalid or out-of-range
entries and make menu and record entry more reliable.

------------------------------------------------------------------------

## 🚀 Future Improvements

Possible directions for future versions:

-   A graphical user interface
-   Database integration (SQLite or MySQL)
-   User login and role-based access
-   Exportable PDF/CSV reports
-   Barcode support
-   Cross-platform console support

------------------------------------------------------------------------

## 👨‍💻 About

StockVault is a C programming project built to demonstrate modular
programming, structures, functions, input validation, file handling, and
practical inventory-management workflows.

If you find the project useful, feel free to ⭐ the repository!

------------------------------------------------------------------------

## 📄 License

No license has been specified yet. If you plan to allow others to use,
modify, or distribute this project, consider adding a `LICENSE` file to
the repository.
