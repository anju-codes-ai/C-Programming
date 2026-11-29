
#include <stdio.h>
#include <stdlib.h>

#define FILE_NAME "inventory.dat"
#define TEMP_FILE "temp.dat"

struct Product {
    int id;
    char name[50];
    int quantity;
    double price;
};

int productExists(int id) {
    struct Product p;
    FILE *fp = fopen(FILE_NAME, "rb");

    if (fp == NULL)
        return 0;

    while (fread(&p, sizeof(p), 1, fp) == 1) {
        if (p.id == id) {
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

void addProduct(void) {
    struct Product p;

    printf("\nEnter Product ID: ");
    scanf("%d", &p.id);

    if (p.id <= 0 || productExists(p.id)) {
        printf("Invalid or duplicate product ID!\n");
        return;
    }

    printf("Enter Product Name: ");
    scanf(" %49[^\n]", p.name);

    printf("Enter Quantity: ");
    scanf("%d", &p.quantity);

    printf("Enter Price: ");
    scanf("%lf", &p.price);

    if (p.quantity < 0 || p.price < 0) {
        printf("Invalid quantity or price!\n");
        return;
    }

    FILE *fp = fopen(FILE_NAME, "ab");

    if (fp == NULL) {
        printf("Unable to open file!\n");
        return;
    }

    if (fwrite(&p, sizeof(p), 1, fp) == 1)
        printf("\nProduct added successfully!\n");
    else
        printf("Unable to save product.\n");

    fclose(fp);
}

void displayProducts(void) {
    struct Product p;

    FILE *fp = fopen(FILE_NAME, "rb");

    if (fp == NULL) {
        printf("\nNo products found.\n");
        return;
    }

    printf("\n========== INVENTORY RECORDS ==========\n");

    while (fread(&p, sizeof(p), 1, fp) == 1) {
        printf("\nProduct ID: %d\n", p.id);
        printf("Product Name: %s\n", p.name);
        printf("Quantity: %d\n", p.quantity);
        printf("Price: Rs. %.2f\n", p.price);
        printf("Stock Value: Rs. %.2f\n",
               p.quantity * p.price);
    }

    fclose(fp);
}

void searchProduct(void) {
    struct Product p;
    int id, found = 0;

    FILE *fp = fopen(FILE_NAME, "rb");

    if (fp == NULL) {
        printf("No inventory records available.\n");
        return;
    }

    printf("\nEnter Product ID: ");
    scanf("%d", &id);

    while (fread(&p, sizeof(p), 1, fp) == 1) {
        if (p.id == id) {
            printf("\nProduct Found!\n");
            printf("Name: %s\n", p.name);
            printf("Quantity: %d\n", p.quantity);
            printf("Price: Rs. %.2f\n", p.price);
            printf("Stock Value: Rs. %.2f\n",
                   p.quantity * p.price);

            found = 1;
            break;
        }
    }

    if (!found)
        printf("Product not found!\n");

    fclose(fp);
}

void updateProduct(void) {
    struct Product p;
    int id, found = 0;

    FILE *fp = fopen(FILE_NAME, "rb+");

    if (fp == NULL) {
        printf("No inventory records available.\n");
        return;
    }

    printf("\nEnter Product ID to update: ");
    scanf("%d", &id);

    while (fread(&p, sizeof(p), 1, fp) == 1) {
        if (p.id == id) {
            printf("Enter New Product Name: ");
            scanf(" %49[^\n]", p.name);

            printf("Enter New Quantity: ");
            scanf("%d", &p.quantity);

            printf("Enter New Price: ");
            scanf("%lf", &p.price);

            if (p.quantity < 0 || p.price < 0) {
                printf("Invalid quantity or price!\n");
                fclose(fp);
                return;
            }

            fseek(fp, -(long)sizeof(p), SEEK_CUR);

            if (fwrite(&p, sizeof(p), 1, fp) == 1)
                printf("Product updated successfully!\n");
            else
                printf("Unable to update product.\n");

            found = 1;
            break;
        }
    }

    if (!found)
        printf("Product not found!\n");

    fclose(fp);
}

void addStock(void) {
    struct Product p;
    int id, extra, found = 0;

    FILE *fp = fopen(FILE_NAME, "rb+");

    if (fp == NULL) {
        printf("No inventory records available.\n");
        return;
    }

    printf("\nEnter Product ID: ");
    scanf("%d", &id);

    while (fread(&p, sizeof(p), 1, fp) == 1) {
        if (p.id == id) {
            printf("Current Quantity: %d\n", p.quantity);

            printf("Enter Additional Stock: ");
            scanf("%d", &extra);

            if (extra <= 0) {
                printf("Enter a positive quantity!\n");
                fclose(fp);
                return;
            }

            p.quantity += extra;

            fseek(fp, -(long)sizeof(p), SEEK_CUR);

            if (fwrite(&p, sizeof(p), 1, fp) == 1)
                printf("Stock updated! New Quantity: %d\n",
                       p.quantity);
            else
                printf("Unable to update stock.\n");

            found = 1;
            break;
        }
    }

    if (!found)
        printf("Product not found!\n");

    fclose(fp);
}

void deleteProduct(void) {
    struct Product p;
    int id, found = 0;

    FILE *fp = fopen(FILE_NAME, "rb");

    if (fp == NULL) {
        printf("No inventory records available.\n");
        return;
    }

    FILE *temp = fopen(TEMP_FILE, "wb");

    if (temp == NULL) {
        printf("Unable to create temporary file.\n");
        fclose(fp);
        return;
    }

    printf("\nEnter Product ID to delete: ");
    scanf("%d", &id);

    while (fread(&p, sizeof(p), 1, fp) == 1) {
        if (p.id == id) {
            found = 1;
            continue;
        }

        if (fwrite(&p, sizeof(p), 1, temp) != 1) {
            printf("Error writing temporary file.\n");
            fclose(fp);
            fclose(temp);
            remove(TEMP_FILE);
            return;
        }
    }

    fclose(fp);

    if (fclose(temp) != 0) {
        printf("Error closing temporary file.\n");
        remove(TEMP_FILE);
        return;
    }

    if (!found) {
        remove(TEMP_FILE);
        printf("Product not found!\n");
        return;
    }

    if (remove(FILE_NAME) != 0) {
        printf("Could not replace inventory file.\n");
        return;
    }

    if (rename(TEMP_FILE, FILE_NAME) != 0) {
        printf("Replacement failed. Recovery file: temp.dat\n");
        return;
    }

    printf("Product deleted successfully!\n");
}

void calculateInventoryValue(void) {
    struct Product p;
    double total = 0;

    FILE *fp = fopen(FILE_NAME, "rb");

    if (fp == NULL) {
        printf("No inventory records available.\n");
        return;
    }

    while (fread(&p, sizeof(p), 1, fp) == 1) {
        total += p.quantity * p.price;
    }

    fclose(fp);

    printf("\nTotal Inventory Value: Rs. %.2f\n", total);
}

int main(void) {
    int choice;

    do {
        printf("\n================================\n");
        printf("    INVENTORY MANAGEMENT SYSTEM\n");
        printf("================================\n");
        printf("1. Add Product\n");
        printf("2. Display Products\n");
        printf("3. Search Product\n");
        printf("4. Update Product\n");
        printf("5. Add Stock\n");
        printf("6. Delete Product\n");
        printf("7. Calculate Inventory Value\n");
        printf("8. Exit\n");

        printf("\nEnter Your Choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addProduct();
                break;

            case 2:
                displayProducts();
                break;

            case 3:
                searchProduct();
                break;

            case 4:
                updateProduct();
                break;

            case 5:
                addStock();
                break;

            case 6:
                deleteProduct();
                break;

            case 7:
                calculateInventoryValue();
                break;

            case 8:
                printf("Exiting Inventory Management System.\n");
                break;

            default:
                printf("Invalid choice! Try again.\n");
        }

    } while (choice != 8);

    return 0;
}
