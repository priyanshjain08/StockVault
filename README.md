StockVault - patched source

Fixes in this version:
1. Fixed the blank-line validation message appearing immediately after selecting
   a stock inward/outward menu option. Menu character input now consumes the
   rest of its input line before the validation functions use fgets().
2. Applied the same input handling to supplier, storage, inventory and
   transaction menu/confirmation character prompts to prevent the same issue
   elsewhere.
3. Stock inward/outward now opens its transaction-history file before changing
   product stock. If writing the transaction record fails, it attempts to roll
   back the stock change.
4. Removed an unused local variable in suppliers.c.
5. Replaced recursive main-menu repetition with a loop, preventing the call stack
   from growing each time the user chooses to continue.

Build:
- Keep the data folder beside the executable and run the program with the
  StockVault project folder as the working directory.
- In a Windows GCC/MinGW environment that provides conio.h, compile all source
  files together, for example:
  gcc main.c dashboard.c inventory.c products.c reports.c storage.c suppliers.c transactions.c validation.c -o stockvault.exe

The old precompiled stockvault.exe was intentionally not included because it
would still contain the old code and reproduce the input bug. Rebuild it from
these updated source files.
