#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Product {
    int id;
    char name[50];
    int quantity;
    float price;
    int category;
};

struct Product products[1000];
int productCount = 0;

// Global admin username & password
char adminUsername[20] = "admin";
char adminPassword[20] = "1234";

// Load admin username & password from file
void loadAdminCredentials() {
    FILE *file = fopen("admin.txt", "r");

    if(file == NULL) {
        file = fopen("admin.txt", "w");
        if(file != NULL) {
            fprintf(file, "%s %s", adminUsername, adminPassword);
            fclose(file);
        }
        return;
    }

    fscanf(file, "%s %s", adminUsername, adminPassword);
    fclose(file);
}

// Save admin username & password to file
void saveAdminCredentials() {
    FILE *file = fopen("admin.txt", "w");
    if(file != NULL) {
        fprintf(file, "%s %s", adminUsername, adminPassword);
        fclose(file);
    }
}

// Change admin username & password
void changeAdminCredentials() {
    char currentUsername[20], currentPassword[20];
    char newUsername[20], newPassword[20];

    printf("\n===== CHANGE ADMIN USERNAME & PASSWORD =====\n");

    printf("Enter Current Username: ");
    scanf("%s", currentUsername);

    printf("Enter Current Password: ");
    scanf("%s", currentPassword);

    if(strcmp(currentUsername, adminUsername) == 0 && strcmp(currentPassword, adminPassword) == 0) {
        printf("Enter New Username: ");
        scanf("%s", newUsername);

        printf("Enter New Password: ");
        scanf("%s", newPassword);

        strcpy(adminUsername, newUsername);
        strcpy(adminPassword, newPassword);

        saveAdminCredentials();

        printf("\nAdmin Username and Password Changed Successfully!\n");
    } else {
        printf("\nCurrent Username or Password is incorrect!\n");
    }
}

// Get category file name
char* getCategoryFile(int category) {
    if(category == 1) return "fresh_foods.txt";
    else if(category == 2) return "grocery_essentials.txt";
    else if(category == 3) return "personal_care.txt";
    else if(category == 4) return "household.txt";
    return "";
}

// Get category name
char* getCategoryName(int category) {
    if(category == 1) return "Fresh Foods";
    else if(category == 2) return "Grocery Essentials";
    else if(category == 3) return "Personal Care";
    else if(category == 4) return "Household";
    return "Unknown";
}

// Create category files
void createCategoryFiles() {
    FILE *file;

    file = fopen("fresh_foods.txt", "a");
    if(file != NULL) fclose(file);

    file = fopen("grocery_essentials.txt", "a");
    if(file != NULL) fclose(file);

    file = fopen("personal_care.txt", "a");
    if(file != NULL) fclose(file);

    file = fopen("household.txt", "a");
    if(file != NULL) fclose(file);
}

// Load products from all files
void loadProducts() {
    productCount = 0;
    FILE *file;
    struct Product p;
    int category;

    for(category = 1; category <= 4; category++) {
        file = fopen(getCategoryFile(category), "r");
        if(file == NULL) continue;

        while(fscanf(file, "%d %s %d %f", &p.id, p.name, &p.quantity, &p.price) == 4) {
            p.category = category;
            products[productCount++] = p;
        }

        fclose(file);
    }
}

// Save all products to category-wise files
void saveProducts() {
    FILE *file1 = fopen("fresh_foods.txt", "w");
    FILE *file2 = fopen("grocery_essentials.txt", "w");
    FILE *file3 = fopen("personal_care.txt", "w");
    FILE *file4 = fopen("household.txt", "w");

    int i;
    for(i = 0; i < productCount; i++) {
        if(products[i].category == 1)
            fprintf(file1, "%d %s %d %.2f\n", products[i].id, products[i].name, products[i].quantity, products[i].price);
        else if(products[i].category == 2)
            fprintf(file2, "%d %s %d %.2f\n", products[i].id, products[i].name, products[i].quantity, products[i].price);
        else if(products[i].category == 3)
            fprintf(file3, "%d %s %d %.2f\n", products[i].id, products[i].name, products[i].quantity, products[i].price);
        else if(products[i].category == 4)
            fprintf(file4, "%d %s %d %.2f\n", products[i].id, products[i].name, products[i].quantity, products[i].price);
    }

    fclose(file1);
    fclose(file2);
    fclose(file3);
    fclose(file4);
}

// LOW STOCK ALERT FUNCTION
void showLowStockAlert() {
    int i, found = 0;

    printf("\n========== LOW STOCK ALERT ==========\n");
    printf("ID\tName\t\tStock\tPrice\tCategory\n");

    for(i = 0; i < productCount; i++) {
        if(products[i].quantity < 5) {
            printf("%d\t%s\t\t%d\t%.2f\t%s\n",
                   products[i].id,
                   products[i].name,
                   products[i].quantity,
                   products[i].price,
                   getCategoryName(products[i].category));
            found = 1;
        }
    }

    if(!found) {
        printf("No low stock products.\n");
    }

    printf("=====================================\n");
}

// View all products
void viewProducts() {
    int i;
    printf("\n----- Product List -----\n");
    printf("ID\tName\t\tStock\tPrice\tCategory\n");

    for(i = 0; i < productCount; i++) {
        printf("%d\t%s\t\t%d\t%.2f\t%s\n",
               products[i].id,
               products[i].name,
               products[i].quantity,
               products[i].price,
               getCategoryName(products[i].category));
    }
}

// View products by category
void viewCategoryProducts() {
    int category, i, found = 0;

    printf("\nSelect Category:\n");
    printf("1. Fresh Foods\n");
    printf("2. Grocery Essentials\n");
    printf("3. Personal Care\n");
    printf("4. Household\n");
    printf("Enter Choice: ");
    scanf("%d", &category);

    printf("\n----- %s Products -----\n", getCategoryName(category));
    printf("ID\tName\t\tStock\tPrice\n");

    for(i = 0; i < productCount; i++) {
        if(products[i].category == category) {
            printf("%d\t%s\t\t%d\t%.2f\n",
                   products[i].id,
                   products[i].name,
                   products[i].quantity,
                   products[i].price);
            found = 1;
        }
    }

    if(!found) {
        printf("No products found in this category.\n");
    }
}

// Add product
void addProduct() {
    struct Product p;

    printf("\nSelect Category:\n");
    printf("1. Fresh Foods\n");
    printf("2. Grocery Essentials\n");
    printf("3. Personal Care\n");
    printf("4. Household\n");
    printf("Enter Category Choice: ");
    scanf("%d", &p.category);

    printf("Enter Product ID: ");
    scanf("%d", &p.id);

    printf("Enter Product Name: ");
    scanf("%s", p.name);

    printf("Enter Quantity: ");
    scanf("%d", &p.quantity);

    printf("Enter Price: ");
    scanf("%f", &p.price);

    products[productCount++] = p;
    saveProducts();

    printf("\nProduct Added Successfully to %s!\n", getCategoryName(p.category));
}

// Update product
void updateProduct() {
    int id, i;

    printf("\nEnter Product ID to Update: ");
    scanf("%d", &id);

    for(i = 0; i < productCount; i++) {
        if(products[i].id == id) {
            printf("\n--- Current Details ---\n");
            printf("Name: %s\n", products[i].name);
            printf("Stock: %d\n", products[i].quantity);
            printf("Price: %.2f\n", products[i].price);
            printf("Category: %s\n", getCategoryName(products[i].category));

            printf("\nEnter New Name: ");
            scanf("%s", products[i].name);

            printf("Enter New Stock: ");
            scanf("%d", &products[i].quantity);

            printf("Enter New Price: ");
            scanf("%f", &products[i].price);

            printf("Select New Category:\n");
            printf("1. Fresh Foods\n");
            printf("2. Grocery Essentials\n");
            printf("3. Personal Care\n");
            printf("4. Household\n");
            printf("Enter Choice: ");
            scanf("%d", &products[i].category);

            saveProducts();
            printf("\nProduct Updated Successfully!\n");
            return;
        }
    }

    printf("\nProduct Not Found!\n");
}

// Delete product
void deleteProduct() {
    int id, i, j;

    printf("\nEnter Product ID to Delete: ");
    scanf("%d", &id);

    for(i = 0; i < productCount; i++) {
        if(products[i].id == id) {
            for(j = i; j < productCount - 1; j++) {
                products[j] = products[j + 1];
            }

            productCount--;
            saveProducts();

            printf("\nProduct Deleted Successfully!\n");
            return;
        }
    }

    printf("\nProduct Not Found!\n");
}

// Sell product
void sellProduct() {
    int id, qty, i;

    printf("\nEnter Product ID: ");
    scanf("%d", &id);

    for(i = 0; i < productCount; i++) {
        if(products[i].id == id) {
            printf("Enter Quantity to Buy: ");
            scanf("%d", &qty);

            if(qty > products[i].quantity) {
                printf("\nNot Enough Stock!\n");
                return;
            }

            float bill = qty * products[i].price;
            products[i].quantity -= qty;
            saveProducts();

            printf("\nPurchase Successful!\n");
            printf("Total Bill = %.2f\n", bill);
            return;
        }
    }

    printf("\nProduct Not Found!\n");
}

// Admin login
int adminLogin() {
    char username[20], password[20];

    printf("\n===== ADMIN LOGIN =====\n");
    printf("Enter Username: ");
    scanf("%s", username);
    printf("Enter Password: ");
    scanf("%s", password);

    if(strcmp(username, adminUsername) == 0 && strcmp(password, adminPassword) == 0) {
        printf("\nLogin Successful!\n");
        return 1;
    }

    printf("\nInvalid Username or Password!\n");
    return 0;
}

// Show category details
void showCategoryDetails() {
    printf("\n========== PRODUCT CATEGORIES ==========\n");

    printf("\n1. Fresh Foods\n");
    printf("   Meat & Poultry: Beef, mutton, chicken\n");
    printf("   Fish & Seafood: Fresh, frozen, and dry fish options\n");
    printf("   Fruits & Vegetables: Seasonal produce, leafy greens, and fresh herbs\n");
    printf("   Dairy & Eggs: Milk, yogurt, butter, cheese, and farm eggs\n");

    printf("\n2. Grocery Essentials\n");
    printf("   Staples: Rice, dal, maida, and sugar\n");
    printf("   Cooking Ingredients: Soybean oil, mustard oil\n");
    printf("   Breakfast: Bread, honey, and jams\n");
    printf("   Beverages: Tea, coffee, fruit juices\n");
    printf("   Snacks: Biscuits, chocolates, chips\n");

    printf("\n3. Personal Care\n");
    printf("   Beauty: Skincare, body washes, shampoos, soaps\n");

    printf("\n4. Household\n");
    printf("   Home Care: Laundry detergents, dishwashing liquids, and floor cleaners\n");
    printf("   Kitchen & Dining: Hand wash, tissue boxes\n");
    printf("   Stationery: Notebooks, pens\n");
}

// Admin panel
void adminPanel() {
    int choice;

    // Show low stock alert when admin enters panel
    showLowStockAlert();

    do {
        printf("\n===== ADMIN PANEL =====\n");
        printf("1. Add Product\n");
        printf("2. View All Products\n");
        printf("3. View Products by Category\n");
        printf("4. Update Product\n");
        printf("5. Delete Product\n");
        printf("6. View Category Details\n");
        printf("7. Change Admin Username & Password\n");
        printf("8. Back\n");

        printf("Enter Choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                addProduct();
                break;
            case 2:
                viewProducts();
                break;
            case 3:
                viewCategoryProducts();
                break;
            case 4:
                updateProduct();
                break;
            case 5:
                deleteProduct();
                break;
            case 6:
                showCategoryDetails();
                break;
            case 7:
                changeAdminCredentials();
                break;
        }

    } while(choice != 8);
}

// User panel
void userPanel() {
    int choice;

    do {
        printf("\n===== USER PANEL =====\n");
        printf("1. View All Products\n");
        printf("2. View Products by Category\n");
        printf("3. Buy Product\n");
        printf("4. View Category Details\n");
        printf("5. Back\n");

        printf("Enter Choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                viewProducts();
                break;
            case 2:
                viewCategoryProducts();
                break;
            case 3:
                sellProduct();
                break;
            case 4:
                showCategoryDetails();
                break;
        }

    } while(choice != 5);
}

// Main function
int main() {
    int choice;

    loadAdminCredentials();
    createCategoryFiles();
    loadProducts();

    do {
        printf("\n====== SUPER SHOP MANAGEMENT SYSTEM ======\n");
        printf("1. Admin Panel\n");
        printf("2. User Panel\n");
        printf("3. Exit\n");

        printf("Enter Choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                if(adminLogin()) {
                    adminPanel();
                }
                break;
            case 2:
                userPanel();
                break;
        }

    } while(choice != 3);

    printf("\nThank You!\n");
    return 0;
}
