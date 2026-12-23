#include <stdio.h>
#include <stdlib.h> // Required for malloc, realloc, free

struct Student {
    int rollNo;
    char name[50];
    float total;
};

int main() {
    int capacity = 2; // Initial small capacity
    int count = 0;    // Current number of students
    char choice;

    // 1. Allocate initial memory on the HEAP using malloc
    struct Student *s = (struct Student *)malloc(capacity * sizeof(struct Student));
    if (s == NULL) {
        printf("Memory allocation failed!\n");
        return 1;
    }

    do {
        // 2. Check if array is full; if so, expand using realloc
        if (count == capacity) {
            capacity *= 2; // Double the capacity (Amortized O(1) growth)
            struct Student *temp = (struct Student *)realloc(s, capacity * sizeof(struct Student));
            
            if (temp == NULL) {
                printf("Memory expansion failed! Keeping existing data.\n");
                break; 
            }
            s = temp; // Point 's' to the newly expanded memory block
            printf("[System: Memory expanded to hold %d students]\n", capacity);
        }

        // 3. Input data using pointer arithmetic or array indexing
        printf("\n--- Enter details for Student %d ---\n", count + 1);
        printf("Roll Number: ");
        scanf("%d", &s[count].rollNo);
        
        printf("Name: ");
        scanf(" %[^\n]s", s[count].name);

        printf("Total Marks: ");
        scanf("%f", &s[count].total);

        count++;

        printf("Add another student? (y/n): ");
        scanf(" %c", &choice);

    } while (choice == 'y' || choice == 'Y');

    // 4. Find Topper using Pointers
    struct Student *topper = &s[0]; // Pointer to the first student
    for (int i = 1; i < count; i++) {
        if ((s + i)->total > topper->total) { // Using -> operator with pointers
            topper = (s + i);
        }
    }

    printf("\n=== TOPPER ===\n");
    printf("Name: %s | Roll: %d | Marks: %.2f\n", topper->name, topper->rollNo, topper->total);

    // 5. CRITICAL: Free the heap memory to prevent memory leaks
    free(s);
    s = NULL; // Avoid dangling pointer

    return 0;
}
