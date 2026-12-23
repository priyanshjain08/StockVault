#include "stockvault.h"
#include <stdio.h>
#include <conio.h>
#include <stdlib.h>

void dashboard()
{
    system("cls");

    printf("\n====================================");
    printf("\n          STOCKVAULT DASHBOARD");
    printf("\n====================================");

    printf("\n\nWelcome to StockVault!");

    showInventorySummary();

    printf("\n\n====================================");
    printf("\nPress any key to return...");
    
    getch();
}