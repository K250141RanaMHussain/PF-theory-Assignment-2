#include <stdio.h>
#define maxRow 4
#define maxCol 4
#define POWER 0
#define OVERLOAD 1
#define MAINTENANCE 2

void displayMenu();
void updateSectorStatus(int grid[][maxCol]);
void querySectorStatus(int grid[][maxCol]);
void runSystemDiagnostic(int grid[][maxCol]);

int main() {
    int grid[maxRow][maxCol] = {0};
    int choice = 0;

    printf("\n--------------------------------------------------\n");
    printf("--------------------------------------------------\n");
    printf("------- IESCO Power Grid Monitoring System -------\n");
    printf("--------------------------------------------------\n");
    printf("--------------------------------------------------\n");

    while (1) {
        displayMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                updateSectorStatus(grid);
                break;

            case 2:
                querySectorStatus(grid);
                break;

            case 3:
                runSystemDiagnostic(grid);
                break;

            case 4:
                printf("\nExiting program.\n");
                return 0;

            default:
                printf("Invalid choice!\n");
        }
    }
}

// ---------- Menu ----------
void displayMenu() {
    printf("\n----------------------------------------\n");
    printf("1. Update Sector Status\n");
    printf("2. Query Sector Status\n");
    printf("3. Run System Diagnostic\n");
    printf("4. Exit Program\n");
    printf("----------------------------------------\n");
}

// ---------- Update ----------
void updateSectorStatus(int grid[][maxCol]) {
    int row, col, flag, action;
    char more;

    printf("\nEnter sector coordinates\n");
    printf("Enter row(0-3): ");
    scanf("%d", &row);
    printf("Enter column(0-3): ");
    scanf("%d", &col);

    if (row < 0 || row >= maxRow || col < 0 || col >= maxCol) {
        printf("Invalid sector coordinates!\n");
        return;
    }

    do {
        printf("\nAt cell {%d,%d} \n", row, col);
        printf("Choose status to modify:\n");
        printf("1. Power\n");
        printf("2. Overload Warning\n");
        printf("3. Maintenance Required\n");
        printf("Enter your choice: ");
        scanf("%d", &flag);

        printf("Enter 1 to SET or 0 to CLEAR this status: ");
        scanf("%d", &action);

        if (action == 1)
            grid[row][col] |= (1 << (flag - 1));  // Set bit
        else
            grid[row][col] &= ~(1 << (flag - 1)); // Clear bit

        printf("Flag updated. Current status code = %d\n", grid[row][col]);

        printf("\nModify another flag for this sector? (y/n): ");
        scanf(" %c", &more);  // space before %c to skip newline
    } while (more == 'y' || more == 'Y');

    printf("Sector (%d,%d) update complete.\n", row, col);
}

// ---------- Query ----------
void querySectorStatus(int grid[][maxCol]) {
    int row, col;
    printf("\nEnter sector coordinates\n");
    printf("Enter row(0-3): ");
    scanf("%d", &row);
    printf("Enter column(0-3): ");
    scanf("%d", &col);

    if (row < 0 || row >= maxRow || col < 0 || col >= maxCol) {
        printf("Invalid sector coordinates!\n");
        return;
    }

    int status = grid[row][col];
    printf("\nStatus Report for Sector (%d,%d):\n", row, col);
    printf("----------------------------------\n");
    printf("Power Status        : %s\n", (status & (1 << POWER)) ? "ON" : "OFF");
    printf("Overload Warning    : %s\n", (status & (1 << OVERLOAD)) ? "OVERLOADED" : "NORMAL");
    printf("Maintenance Required: %s\n", (status & (1 << MAINTENANCE)) ? "YES" : "NO");
}

// ---------- Diagnostic ----------
void runSystemDiagnostic(int grid[][maxCol]) {
    int count =0, overloadedCount = 0, maintenanceCount = 0;

    for (int i = 0; i < maxRow; i++) {
        for (int j = 0; j < maxCol; j++) {
            count++;
            if (grid[i][j] & (1 << OVERLOAD))
                overloadedCount++;
            if (grid[i][j] & (1 << MAINTENANCE))
                maintenanceCount++;
        }
    }

    printf("\n--- System Diagnostic Report ---\n");
    printf("Total sectors: %d \n", count);
    printf("Total Overloaded Sectors   : %d\n", overloadedCount);
    printf("Total Maintenance Required : %d\n", maintenanceCount);
    printf("--------------------------------\n");
}
