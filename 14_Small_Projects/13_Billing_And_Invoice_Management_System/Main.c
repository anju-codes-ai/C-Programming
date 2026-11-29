
#include <stdio.h>
#include <string.h>

#define MAX_ITEMS 10
#define TAX_RATE 0.05

struct Item {
    char name[40];
    int quantity;
    float price;
    float amount;
};

struct Invoice {
    int invoiceID;
    char customerName[50];
    int itemCount;
    struct Item items[MAX_ITEMS];
    float subtotal;
    float discount;
    float tax;
    float total;
};

void createInvoice();
void displayInvoice(struct Invoice inv);
void displayAllInvoices();
void searchInvoice();

int getNextInvoiceID() {
    FILE *fp;
    struct Invoice inv;
    int id = 1001;

    fp = fopen("invoices.dat", "rb");

    if (fp == NULL) {
        return id;
    }

    while (fread(&inv, sizeof(inv), 1, fp) == 1) {
        if (inv.invoiceID >= id) {
            id = inv.invoiceID + 1;
        }
    }

    fclose(fp);
    return id;
}

void createInvoice() {
    FILE *fp;
    struct Invoice inv;
    int i;

    inv.invoiceID = getNextInvoiceID();
    inv.subtotal = 0;

    printf("\nEnter Customer Name: ");
    scanf(" %49[^\n]", inv.customerName);

    printf("Enter Number of Items (1-%d): ", MAX_ITEMS);

    if (scanf("%d", &inv.itemCount) != 1 ||
        inv.itemCount < 1 || inv.itemCount > MAX_ITEMS) {
        printf("Invalid item count!\n");
        return;
    }

    for (i = 0; i < inv.itemCount; i++) {
        printf("\nItem %d\n", i + 1);

        printf("Enter Item Name: ");
        scanf(" %39[^\n]", inv.items[i].name);

        printf("Enter Quantity: ");
        if (scanf("%d", &inv.items[i].quantity) != 1 ||
            inv.items[i].quantity <= 0) {
            printf("Invalid quantity!\n");
            return;
        }

        printf("Enter Price: ");
        if (scanf("%f", &inv.items[i].price) != 1 ||
            inv.items[i].price < 0) {
            printf("Invalid price!\n");
            return;
        }

        inv.items[i].amount =
            inv.items[i].quantity * inv.items[i].price;

        inv.subtotal += inv.items[i].amount;
    }

    printf("\nEnter Discount Amount: ");

    if (scanf("%f", &inv.discount) != 1 ||
        inv.discount < 0 || inv.discount > inv.subtotal) {
        printf("Invalid discount!\n");
        return;
    }

    inv.tax = (inv.subtotal - inv.discount) * TAX_RATE;
    inv.total = inv.subtotal - inv.discount + inv.tax;

    fp = fopen("invoices.dat", "ab");

    if (fp == NULL) {
        printf("Unable to open invoice file!\n");
        return;
    }

    if (fwrite(&inv, sizeof(inv), 1, fp) != 1) {
        printf("Error saving invoice!\n");
        fclose(fp);
        return;
    }

    fclose(fp);

    printf("\nInvoice created successfully!\n");
    displayInvoice(inv);
}

void displayInvoice(struct Invoice inv) {
    int i;

    printf("\n========== INVOICE ==========\n");
    printf("Invoice ID: %d\n", inv.invoiceID);
    printf("Customer: %s\n", inv.customerName);

    printf("\n%-20s %-8s %-10s %-10s\n",
           "Item", "Qty", "Price", "Amount");

    for (i = 0; i < inv.itemCount; i++) {
        printf("%-20s %-8d %-10.2f %-10.2f\n",
               inv.items[i].name,
               inv.items[i].quantity,
               inv.items[i].price,
               inv.items[i].amount);
    }

    printf("\nSubtotal: Rs. %.2f\n", inv.subtotal);
    printf("Discount: Rs. %.2f\n", inv.discount);
    printf("Sample Tax (5%%): Rs. %.2f\n", inv.tax);
    printf("-----------------------------\n");
    printf("Grand Total: Rs. %.2f\n", inv.total);
    printf("=============================\n");
}

void displayAllInvoices() {
    FILE *fp;
    struct Invoice inv;
    int found = 0;

    fp = fopen("invoices.dat", "rb");

    if (fp == NULL) {
        printf("\nNo invoices found!\n");
        return;
    }

    while (fread(&inv, sizeof(inv), 1, fp) == 1) {
        displayInvoice(inv);
        found = 1;
    }

    if (!found) {
        printf("\nNo invoices found!\n");
    }

    fclose(fp);
}

void searchInvoice() {
    FILE *fp;
    struct Invoice inv;
    int id, found = 0;

    printf("\nEnter Invoice ID: ");

    if (scanf("%d", &id) != 1) {
        printf("Invalid ID!\n");
        return;
    }

    fp = fopen("invoices.dat", "rb");

    if (fp == NULL) {
        printf("\nNo invoice records available!\n");
        return;
    }

    while (fread(&inv, sizeof(inv), 1, fp) == 1) {
        if (inv.invoiceID == id) {
            displayInvoice(inv);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("\nInvoice not found!\n");
    }

    fclose(fp);
}

int main() {
    int choice;

    do {
        printf("\n===== BILLING MANAGEMENT SYSTEM =====\n");
        printf("1. Create Invoice\n");
        printf("2. Display All Invoices\n");
        printf("3. Search Invoice\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input! Please enter a number.\n");
            return 1;
        }

        switch (choice) {
            case 1:
                createInvoice();
                break;

            case 2:
                displayAllInvoices();
                break;

            case 3:
                searchInvoice();
                break;

            case 4:
                printf("\nThank you for using the system!\n");
                break;

            default:
                printf("\nInvalid choice! Try again.\n");
        }

    } while (choice != 4);

    return 0;
}
