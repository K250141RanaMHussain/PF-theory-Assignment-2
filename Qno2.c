#include <stdio.h>
#include <string.h>
#define Max 5

struct Product {
    int code;
    int quantity;
    float price;
};

struct Customer {
    char name[50];
    char cnic[20];
};

void displayMenu();
void getCustomerInfo(struct Customer *cust);
void displayInventory(struct Product inventory[], int size);
void addItemToCart(struct Product inventory[], int size, int cart[], int *cartCount);
void displayTotalBill(struct Product inventory[], int cart[], int cartCount, float *totalBill);
void showInvoice(struct Customer cust, float totalBill, float discountedBill);

int main() {
    struct Product inventory[Max] = {
        {101, 20, 120.50},
        {102, 15, 85.75},
        {103, 10, 250.00},
        {104, 25, 60.00},
        {105, 30, 40.00}
    };

    struct Customer cust;
    int cart[Max] = {0};
    int cartCount = 0;
    int choice;
    float totalBill = 0.0, discountedBill = 0.0;

    
    int customerEntered = 0, inventoryShown = 0, cartAdded = 0, billGenerated = 0;

    printf("\n==================================================\n");
    printf("=====SUPERMARKET INVENTORY AND BILLING SYSTEM=====\n");
    printf("==================================================\n");
    while (1) {
        displayMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                getCustomerInfo(&cust);
                customerEntered = 1;
                break;

            case 2:
                if (!customerEntered)
                    printf("\n----Please enter customer information first!----\n");
                else {
                    displayInventory(inventory, Max);
                    inventoryShown = 1;
                }
                break;

            case 3:
                if (!customerEntered)
                    printf("\n----Please enter customer information first!----\n");
                else if (!inventoryShown)
                    printf("\n----Please view inventory before adding items!----\n");
                else {
                    addItemToCart(inventory, Max, cart, &cartCount);
                    cartAdded = 1;
                }
                break;

            case 4:
                if (!cartAdded)
                    printf("\n----Please add items to cart before viewing total bill!----\n");
                else {
                    displayTotalBill(inventory, cart, cartCount, &totalBill);
                    char promo[20];
                    printf("Do you have a promo code (y/n)? ");
                    char ans;
                    scanf(" %c", &ans);
                    if (ans == 'y' || ans == 'Y') {
                        printf("Enter promo code: ");
                        scanf("%s", promo);
                        if (strcmp(promo, "Eid2025") == 0) {
                            discountedBill = totalBill * 0.75;
                            printf(" Promo code applied (25%% off)\n");
                        } else {
                            printf("Invalid code. No discount applied.\n");
                            discountedBill = totalBill;
                        }
                    } else {
                        discountedBill = totalBill;
                    }
                    billGenerated = 1;
                }
                break;

            case 5:
                if (!billGenerated)
                    printf("\n----Please generate the bill before showing invoice!----\n");
                else
                    showInvoice(cust, totalBill, discountedBill);
                break;

            case 6:
                printf("\nExited system\n");
                return 0;

            default:
                printf("\nInvalid choice!\n");
        }
    }
}


void displayMenu() {
    printf("\n---------------------------------------------\n");
    printf("1. Enter Customer Information\n");
    printf("2. Display Inventory\n");
    printf("3. Add Item to Cart\n");
    printf("4. Display Total Bill (with optional promo)\n");
    printf("5. Show Invoice\n");
    printf("6. Exit\n");
    printf("---------------------------------------------\n");
}


void getCustomerInfo(struct Customer *cust) {
    printf("\nEnter Customer Name: ");
    scanf(" %[^\n]", cust->name); // reads full name with spaces
    printf("Enter CNIC: ");
    scanf("%s", cust->cnic);
    printf("\nCustomer info recorded successfully.\n");
}

void displayInventory(struct Product inventory[], int size) {
    printf("\n------------------------------------------------------\n");
    printf("Product Code | Quantity in Stock | Price per Product\n");
    printf("------------------------------------------------------\n");
    for (int i = 0; i < size; i++) {
        printf("%12d | %17d | PKR %15.2f\n", 
               inventory[i].code, inventory[i].quantity, inventory[i].price);
    }
    printf("------------------------------------------------------\n");
}

void addItemToCart(struct Product inventory[], int size, int cart[], int *cartCount) {
    int code, quantity;
    displayInventory(inventory, size);

    printf("\nEnter Product Code to add: ");
    scanf("%d", &code);
    printf("Enter Quantity: ");
    scanf("%d", &quantity);

    for (int i = 0; i < size; i++) {
        if (inventory[i].code == code) {
            if (quantity > inventory[i].quantity) {
                printf("Not enough stock available!\n");
                return;
            } else {
                cart[i] += quantity;
                inventory[i].quantity -= quantity;
                (*cartCount)++;
                printf("Added %d items of product %d to cart.\n", quantity, code);
                return;
            }
        }
    }
    printf("Invalid Product Code!\n");
}

void updateInventory(struct Product inventory[], int size, int code, int quantity) {
    for (int i = 0; i < size; i++) {
        if (inventory[i].code == code) {
            inventory[i].quantity -= quantity;
            return;
        }
    }
}


void displayTotalBill(struct Product inventory[], int cart[], int cartCount, float *total) {
    *total = 0.0;
    printf("\n---------------------------------------------\n");
    printf("Product Code | Quantity | Price | Total\n");
    printf("---------------------------------------------\n");
    for (int i = 0; i < Max; i++) {
        if (cart[i] > 0) {
            float subtotal = cart[i] * inventory[i].price;
            printf("%12d | %8d | %6.2f | %6.2f\n", 
                   inventory[i].code, cart[i], inventory[i].price, subtotal);
            *total += subtotal;
        }
    }
    printf("---------------------------------------------\n");
    printf("Total Bill: %.2f\n", *total);
    printf("---------------------------------------------\n");
}

void showInvoice(struct Customer cust, float total, float discountedTotal) {
    printf("\n============== INVOICE ==============\n");
    printf("Customer Name : %s\n", cust.name);
    printf("Customer CNIC : %s\n", cust.cnic);
    printf("------------------------------------\n");
    printf("Total Bill (Without Discount): %.2f\n", total);
    printf("Final Bill (After Discount)  : %.2f\n", discountedTotal);
    printf("====================================\n");
}
