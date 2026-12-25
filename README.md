# StockVault 📦

### Warehouse & Inventory Management System

StockVault is a menu-driven **C console application** for managing warehouse inventory. It brings product, supplier, storage-location and stock-transaction operations together in one place, with text-file storage so records remain available between runs. It also runs in the browser through WebAssembly.

**[Try the live demo](https://stockvault-08.web.app)**

> **Version:** 1.0 · **Language:** C · **Type:** Console-based warehouse management system

---

## ✨ Features

### 📊 Dashboard
- View a quick inventory summary with total products and stock units.
- Monitor low-stock and out-of-stock items.
- View the number of registered storage locations.

### 📦 Product Management
- Add products with automatically generated IDs.
- View and search product records.
- Delete, restore or permanently remove products using the recycle bin.

### 📥 Stock Inward
- Record incoming stock for existing products.
- View and search inward transactions.

### 📤 Stock Outward
- Record outgoing stock.
- View and search outward transactions.

### 🏢 Supplier Management
- Add, view, search and update suppliers.
- Delete and restore supplier records through the recycle bin.

### 🗄️ Storage Location Management
- Add, view, search, update and delete warehouse locations.
- Restore deleted locations from the recycle bin.

### 📋 Inventory Management
- View and search the complete inventory.
- See low-stock, out-of-stock and overall stock views.

### 📑 Reports
Complete inventory, low stock, out of stock, stock inward, stock outward, product valuation, supplier directory and stock movement summary.

---

## 🛠️ Built With

- **C** and the standard C libraries for application logic and file handling
- **`conio.h`** for console input
- **Text files** for local record storage
- **WebAssembly, HTML, CSS and JavaScript** for the browser version
- **Firebase Hosting** for the live demo

---
## 📁 Project Structure

```text
StockVault-website/
├── index.html              # Web page
├── style.css               # Page styling
├── app.js                  # Web app logic
├── runtime.js              # WebAssembly runtime support
├── stockvault.wasm         # Compiled C program
├── build.sh                # WebAssembly build script
├── firebase.json           # Firebase Hosting configuration
├── .firebaserc             # Firebase project settings
├── .gitignore
├── .nojekyll
├── README.md
├── src/
│   ├── main.c              # Entry point and main menu
│   ├── stockvault.h        # Shared declarations
│   ├── dashboard.c         # Inventory summary
│   ├── products.c          # Product management
│   ├── suppliers.c         # Supplier management
│   ├── storage.c           # Storage locations
│   ├── inventory.c         # Inventory views
│   ├── transactions.c      # Stock inward and outward
│   ├── reports.c           # Reports
│   ├── validation.c        # Input validation
│   ├── wasm_shim.c         # WebAssembly compatibility code
│   └── shim/
│       └── conio.h         # Replacement console header
├── data/
│   ├── products.txt
│   ├── deleted_products.txt
│   ├── suppliers.txt
│   ├── deleted_suppliers.txt
│   ├── locations.txt
│   ├── deleted_locations.txt
│   ├── inward.txt
│   └── outward.txt
└── public/                 # Copy of the site files for Firebase Hosting
```

Each source file handles a separate part of the application.

---

## ⚙️ Getting Started

### Requirements
- Windows
- A C compiler such as GCC (MinGW)
- A terminal or IDE that can compile C programs

> The project uses `conio.h` and the Windows `cls` command, so it may need changes to run natively on Linux or macOS.

### Compile and run
In the folder containing `main.c`:

```bash
gcc main.c dashboard.c inventory.c products.c reports.c storage.c suppliers.c transactions.c validation.c -o stockvault.exe
stockvault.exe
```

Keep the `data/` folder in the working directory so the program can find it.

---

## 🌐 Web Version

The same C code is compiled to WebAssembly (WASI), with Binaryen Asyncify so the program can wait for keyboard input. Data is saved in your browser's local storage.

---

## 💾 Data Storage

- Product, supplier and location records are stored in separate text files.
- Temporarily deleted records move to their recycle-bin files.
- Inward and outward transactions have separate history files.

Back up the `data/` folder if you want to preserve your records.

---

## 🧪 Input Validation

Reusable functions check numbers, names, phone numbers and email addresses, rejecting invalid or out-of-range entries.

---

## 🚀 Future Improvements

- Graphical user interface
- Database integration (SQLite or MySQL)
- User login and role-based access
- Exportable PDF/CSV reports
- Barcode support
- Cross-platform console support

---

## 👨‍💻 About

StockVault is a C programming project built to demonstrate modular programming, structures, functions, input validation, file handling and practical inventory-management workflows.

If you find the project useful, feel free to ⭐ the repository!

---

<p align="center">Crafted with ❤️ by <strong>Priyansh Jain</strong></p>
