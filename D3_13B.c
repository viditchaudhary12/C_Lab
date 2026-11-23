#include <stdio.h>
#include <stdlib.h>

struct Product {
    int code;
    char name[100];
    int quantity;
    float price;
};

int main() {
    int n;
    printf("Enter number of products: ");
    fflush(stdout);
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Invalid count.\n");
        return 1;
    }

    struct Product *products[n];

    for (int i = 0; i < n; i++) {
        products[i] = (struct Product *)malloc(sizeof(struct Product));
        if (products[i] == NULL) {
            printf("Memory allocation failed.\n");
            return 1;
        }

        printf("\nEnter details for product %d:\n", i + 1);
        printf("Product Code: ");
        fflush(stdout);
        scanf("%d", &products[i]->code);

        printf("Product Name: ");
        fflush(stdout);
        scanf(" %99[^\n]", products[i]->name);

        printf("Quantity: ");
        fflush(stdout);
        scanf("%d", &products[i]->quantity);

        printf("Price: ");
        fflush(stdout);
        scanf("%f", &products[i]->price);
    }

    printf("\n--- Product Details ---\n");
    for (int i = 0; i < n; i++) {
        printf("Code: %d | Name: %s | Qty: %d | Price: %.2f\n",
               products[i]->code, products[i]->name, products[i]->quantity, products[i]->price);
        free(products[i]);
    }

    return 0;
}