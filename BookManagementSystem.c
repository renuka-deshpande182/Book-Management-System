#include <stdio.h>
#include <string.h>

#define MAX 100

/* Details of one book */
struct Book
{
    int id;
    char name[100];
    char author[100];
    char category[50];
    float price;
    float rating;
};

/* number of books added so far (all functions can use it) */
int n = 0;

/* Print one book */
void displayBook(struct Book b)
{
    printf("\nBook ID   : %d", b.id);
    printf("\nBook Name : %s", b.name);
    printf("\nAuthor    : %s", b.author);
    printf("\nCategory  : %s", b.category);
    printf("\nPrice     : %g", b.price);
    printf("\nRating    : %g/5\n", b.rating);
}

/* Add a new book (ID must be unique) */
void addBook(struct Book b[])
{
    int i, id = 0;

    if(n >= MAX)
    {
        printf("Book storage is full!\n");
        return;
    }

    printf("Enter Book ID: ");
    scanf("%d", &id);

    if(id <= 0)
    {
        printf("Invalid Book ID!\n");
        return;
    }

    for(i = 0; i < n; i++)
    {
        if(b[i].id == id)
        {
            printf("Book ID already exists!\n");
            return;
        }
    }

    b[n].id = id;

    printf("Enter Book Name: ");
    scanf(" %[^\n]", b[n].name);

    printf("Enter Author Name: ");
    scanf(" %[^\n]", b[n].author);

    printf("Enter Category: ");
    scanf(" %[^\n]", b[n].category);

    printf("Enter Price: ");
    b[n].price = -1;
    scanf("%f", &b[n].price);

    printf("Enter Rating (0-5): ");
    b[n].rating = -1;
    scanf("%f", &b[n].rating);

    if(b[n].price < 0 || b[n].rating < 0 || b[n].rating > 5)
    {
        printf("Invalid price or rating!\n");
        return;
    }

    n++;

    printf("Book Added Successfully!\n");
}

/* Remove a book and shift the remaining books left */
void removeBook(struct Book b[])
{
    int id = 0, i, j;

    printf("Enter Book ID to remove: ");
    scanf("%d", &id);

    for(i = 0; i < n; i++)
    {
        if(b[i].id == id)
        {
            for(j = i; j < n - 1; j++)
            {
                b[j] = b[j + 1];
            }

            n--;

            printf("Book Removed Successfully!\n");
            return;
        }
    }

    printf("Book Not Found!\n");
}

/* Find a book using its ID */
void searchByID(struct Book b[])
{
    int id = 0, i;

    printf("Enter Book ID: ");
    scanf("%d", &id);

    for(i = 0; i < n; i++)
    {
        if(b[i].id == id)
        {
            displayBook(b[i]);
            return;
        }
    }

    printf("Book Not Found!\n");
}

/* Find books using the book name */
void searchByName(struct Book b[])
{
    char name[100];
    int i, found = 0;

    printf("Enter Book Name: ");
    scanf(" %[^\n]", name);

    for(i = 0; i < n; i++)
    {
        if(strcmp(b[i].name, name) == 0)
        {
            displayBook(b[i]);
            found = 1;
        }
    }

    if(found == 0)
        printf("Book Not Found!\n");
}

/* Show all books of one author */
void showAuthorBooks(struct Book b[])
{
    char author[100];
    int i, found = 0;

    printf("Enter Author Name: ");
    scanf(" %[^\n]", author);

    for(i = 0; i < n; i++)
    {
        if(strcmp(b[i].author, author) == 0)
        {
            displayBook(b[i]);
            found = 1;
        }
    }

    if(found == 0)
        printf("No Books Found for this Author!\n");
}

/* Show all books of one category */
void showCategoryBooks(struct Book b[])
{
    char category[50];
    int i, found = 0;

    printf("Enter Category: ");
    scanf(" %[^\n]", category);

    for(i = 0; i < n; i++)
    {
        if(strcmp(b[i].category, category) == 0)
        {
            displayBook(b[i]);
            found = 1;
        }
    }

    if(found == 0)
        printf("No Books Found in this Category!\n");
}

/* Change price and rating of a book */
void updateBook(struct Book b[])
{
    int id = 0, i;
    float price = -1, rating = -1;

    printf("Enter Book ID to update: ");
    scanf("%d", &id);

    for(i = 0; i < n; i++)
    {
        if(b[i].id == id)
        {
            printf("Enter New Price: ");
            scanf("%f", &price);

            printf("Enter New Rating (0-5): ");
            scanf("%f", &rating);

            if(price < 0 || rating < 0 || rating > 5)
            {
                printf("Invalid price or rating!\n");
                return;
            }

            b[i].price = price;
            b[i].rating = rating;

            printf("Book Updated Successfully!\n");
            return;
        }
    }

    printf("Book Not Found!\n");
}

/* Show every book */
void displayAllBooks(struct Book b[])
{
    int i;

    if(n == 0)
    {
        printf("No Books Available!\n");
        return;
    }

    for(i = 0; i < n; i++)
    {
        displayBook(b[i]);
    }
}

/* Bubble sort on a copy, then show the first 'show' books.
   choice: 1/2 = price up/down, 3/4 = rating up/down */
void sortBooks(struct Book b[], int choice, int show)
{
    struct Book temp[MAX];
    struct Book t;
    int i, j;

    if(n == 0)
    {
        printf("No Books Available!\n");
        return;
    }

    for(i = 0; i < n; i++)
        temp[i] = b[i];

    for(i = 0; i < n - 1; i++)
    {
        for(j = 0; j < n - i - 1; j++)
        {
            int swap = 0;

            if(choice == 1 && temp[j].price > temp[j + 1].price)
                swap = 1;

            if(choice == 2 && temp[j].price < temp[j + 1].price)
                swap = 1;

            if(choice == 3 && temp[j].rating > temp[j + 1].rating)
                swap = 1;

            if(choice == 4 && temp[j].rating < temp[j + 1].rating)
                swap = 1;

            if(swap)
            {
                t = temp[j];
                temp[j] = temp[j + 1];
                temp[j + 1] = t;
            }
        }
    }

    printf("\nSorted Books:\n");

    for(i = 0; i < n && i < show; i++)
        displayBook(temp[i]);
}

/* Menu runs until the user chooses 15 */
int main(void)
{
    struct Book b[MAX];
    int choice;

    do
    {
        printf("\n\n===== BOOK MANAGEMENT SYSTEM =====\n");

        printf("\n1. Add Book");
        printf("\n2. Remove Book");
        printf("\n3. Search Book by ID");
        printf("\n4. Search Book by Name");
        printf("\n5. Show Author's Books");
        printf("\n6. Show Category's Books");
        printf("\n7. Update Book Data");
        printf("\n8. Sort Books by Price (Low to High)");
        printf("\n9. Sort Books by Price (High to Low)");
        printf("\n10. Sort Books by Rating (Low to High)");
        printf("\n11. Sort Books by Rating (High to Low)");
        printf("\n12. Top 3 Books by Price");
        printf("\n13. Top 3 Books by Rating");
        printf("\n14. Display All Books");
        printf("\n15. Exit");

        printf("\n\nEnter Your Choice: ");
        if(scanf("%d", &choice) != 1)
        {
            printf("Please enter numbers only!\n");
            break;
        }

        switch(choice)
        {
            case 1:
                addBook(b);
                break;

            case 2:
                removeBook(b);
                break;

            case 3:
                searchByID(b);
                break;

            case 4:
                searchByName(b);
                break;

            case 5:
                showAuthorBooks(b);
                break;

            case 6:
                showCategoryBooks(b);
                break;

            case 7:
                updateBook(b);
                break;

            case 8:
                sortBooks(b, 1, n);
                break;

            case 9:
                sortBooks(b, 2, n);
                break;

            case 10:
                sortBooks(b, 3, n);
                break;

            case 11:
                sortBooks(b, 4, n);
                break;

            case 12:
                sortBooks(b, 2, 3);
                break;

            case 13:
                sortBooks(b, 4, 3);
                break;

            case 14:
                displayAllBooks(b);
                break;

            case 15:
                printf("Thank You!");
                break;

            default:
                printf("Invalid Choice!");
        }

    } while(choice != 15);

    return 0;
}
