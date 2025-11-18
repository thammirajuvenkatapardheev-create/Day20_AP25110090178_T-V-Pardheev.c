#include <stdio.h>
#define LIMIT 20
struct Warehouse {
    int code;
    int amount;
    float rate;
} items[LIMIT];
int size = 0;
void insertProduct() {
    if (size >= LIMIT) {
        printf("Storage is full.\n");
        return;
    }
    int code, stock;
    float cost;
    printf("Enter product code: ");
    scanf("%d", &code);
    for (int i = 0; i < size; i++) {
        if (items[i].code == code) {
            printf("Code already exists.\n");
            return;
        }
    }
    printf("Enter stock amount: ");
    scanf("%d", &stock);
    printf("Enter cost per item: ");
    scanf("%f", &cost);
    if (stock <= 0 || cost <= 0) {
        printf("Invalid values.\n");
        return;
    }
    items[size].code = code;
    items[size].amount = stock;
    items[size].rate = cost;
    size++;
    printf("Product added successfully.\n");
}
void findProduct() {
    if (size == 0) {
        printf("No products available.\n");
        return;
    }
    int code;
    printf("Enter product code to find: ");
    scanf("%d", &code);
    for (int i = 0; i < size; i++) {
        if (items[i].code == code) {
            printf("Product found.\n");
            printf("Code: %d, Stock: %d, Price: %.2f\n", items[i].code, items[i].amount, items[i].rate);
            return;
        }
    }
    printf("Product not found.\n");
}
void modifyStock() {
    int code, change;
    printf("Enter product code to modify: ");
    scanf("%d", &code);
    for (int i = 0; i < size; i++) {
        if (items[i].code == code) {
            printf("Current stock: %d\n", items[i].amount);
            printf("Enter amount to add (+) or reduce (-): ");
            scanf("%d", &change);
            if (items[i].amount + change < 0) {
                printf("Insufficient stock.\n");
            } else {
                items[i].amount += change;
                printf("Updated stock: %d\n", items[i].amount);
            }
            return;
        }
    }
    printf("Product not found.\n");
}
void analyzeRack() {
    int matrix[3][3], maxVal = -1, minVal = 1000000, total = 0;
    int maxX, maxY, minX, minY;
    printf("Enter 3x3 rack data:\n");
    for (int x = 0; x < 3; x++) {
        for (int y = 0; y < 3; y++) {
            scanf("%d", &matrix[x][y]);
            total += matrix[x][y];
            if (matrix[x][y] > maxVal) {
                maxVal = matrix[x][y];
                maxX = x; maxY = y;
            }
            if (matrix[x][y] < minVal) {
                minVal = matrix[x][y];
                minX = x; minY = y;
            }
        }
    }
    printf("Max Stock: %d at [%d][%d]\n", maxVal, maxX, maxY);
    printf("Min Stock: %d at [%d][%d]\n", minVal, minX, minY);
    printf("Total items: %d\n", total);
}
float calculateValue(int idx) {
    return items[idx].amount * items[idx].rate;
}
void valuesReport() {
    if (size == 0) {
        printf("No products available.\n");
        return;
    }
    float total = 0, highest = 0, lowest = 1e9;
    int highIndex = 0, lowIndex = 0;
    for (int i = 0; i < size; i++) {
        float value = calculateValue(i);
        printf("Code: %d, Value: %.2f\n", items[i].code, value);
        total += value;
        if (value > highest) {
            highest = value;
            highIndex = i;
        }
        if (value < lowest) {
            lowest = value;
            lowIndex = i;
        }
    }
    printf("\nHighest Value Product: Code %d (%.2f)\n", items[highIndex].code, highest);
    printf("Lowest Value Product: Code %d (%.2f)\n", items[lowIndex].code, lowest);
    printf("Total Warehouse Worth: %.2f\n", total);
}
void showAll() {
    if (size == 0) {
        printf("No products to display.\n");
        return;
    }
    printf("\nCode\tStock\tPrice\tValue\n");
    for (int i = 0; i < size; i++) {
        printf("%d\t%d\t%.2f\t%.2f\n", items[i].code, items[i].amount, items[i].rate, calculateValue(i));
    }
}
int main() {
    int choice;
    while (1) {
        printf("\n=== Warehouse Menu ===\n");
        printf("1. Insert\n2. Search\n3. Modify\n4. Rack Analysis\n5. Value Report\n6. Display\n7. Exit\n");
        printf("Your choice: ");
        scanf("%d", &choice);
        if (choice == 7) {
            printf("Goodbye!\n");
            break;
        }
        switch (choice) {
            case 1: insertProduct(); break;
            case 2: findProduct(); break;
            case 3: modifyStock(); break;
            case 4: analyzeRack(); break;
            case 5: valuesReport(); break;
            case 6: showAll(); break;
            default: printf("Invalid choice.\n");
        }
    }
    return 0;
}
