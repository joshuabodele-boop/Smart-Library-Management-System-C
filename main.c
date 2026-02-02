#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ---------- STRUCTURE ---------- */
struct Book {
    int id;
    char name[50];
    char author[50];
    int quantity;
};

/* ---------- GLOBAL VARIABLES ---------- */
struct Book books[100];
int count = 0;

/* ---------- FUNCTION DECLARATIONS ---------- */
void loadBooks();
void saveAllBooks();
void addBook();
void viewBooks();
void issueBook();
void returnBook();

/* ---------- MAIN FUNCTION ---------- */
int main() {
    int choice;

    loadBooks();   // Load data from file at start

    while (1) {
        printf("\n===== LIBRARY MANAGEMENT SYSTEM =====\n");
        printf("1. Add Book\n");
        printf("2. View Books\n");
        printf("3. Issue Book\n");
        printf("4. Return Book\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addBook();
                break;
            case 2:
                viewBooks();
                break;
            case 3:
                issueBook();
                break;
            case 4:
                returnBook();
                break;
            case 5:
                printf("Exiting program...\n");
                exit(0);
            default:
                printf("Invalid choice! Try again.\n");
        }
    }

    return 0;
}

/* ---------- LOAD BOOKS FROM FILE ---------- */
void loadBooks() {
    FILE *fp;
    fp = fopen("library.dat", "rb");

    if (fp == NULL)
        return;

    while (fread(&books[count], sizeof(struct Book), 1, fp)) {
        count++;
    }

    fclose(fp);
}

/* ---------- SAVE ALL BOOKS TO FILE ---------- */
void saveAllBooks() {
    FILE *fp;
    int i;

    fp = fopen("library.dat", "wb");

    for (i = 0; i < count; i++) {
        fwrite(&books[i], sizeof(struct Book), 1, fp);
    }

    fclose(fp);
}

/* ---------- ADD BOOK ---------- */
void addBook() {
    printf("\nEnter Book ID: ");
    scanf("%d", &books[count].id);

    printf("Enter Book Name: ");
    scanf(" %[^\n]", books[count].name);

    printf("Enter Author Name: ");
    scanf(" %[^\n]", books[count].author);

    printf("Enter Quantity: ");
    scanf("%d", &books[count].quantity);

    count++;
    saveAllBooks();

    printf("Book added successfully!\n");
}

/* ---------- VIEW BOOKS ---------- */
void viewBooks() {
    int i;

    if (count == 0) {
        printf("\nNo books available.\n");
        return;
    }

    printf("\n----- BOOK LIST -----\n");

    for (i = 0; i < count; i++) {
        printf("\nBook %d\n", i + 1);
        printf("ID       : %d\n", books[i].id);
        printf("Name     : %s\n", books[i].name);
        printf("Author   : %s\n", books[i].author);
        printf("Quantity : %d\n", books[i].quantity);
    }
}

/* ---------- ISSUE BOOK ---------- */
void issueBook() {
    int id, i;

    printf("\nEnter Book ID to issue: ");
    scanf("%d", &id);

    for (i = 0; i < count; i++) {
        if (books[i].id == id) {
            if (books[i].quantity > 0) {
                books[i].quantity--;
                saveAllBooks();
                printf("Book issued successfully!\n");
            } else {
                printf("Book not available!\n");
            }
            return;
        }
    }

    printf("Book ID not found!\n");
}

/* ---------- RETURN BOOK ---------- */
void returnBook() {
    int id, i;

    printf("\nEnter Book ID to return: ");
    scanf("%d", &id);

    for (i = 0; i < count; i++) {
        if (books[i].id == id) {
            books[i].quantity++;
            saveAllBooks();
            printf("Book returned successfully!\n");
            return;
        }
    }

    printf("Book ID not found!\n");
}
