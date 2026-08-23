#include <stdio.h>
#include <string.h>

typedef struct {
    char title[100];
    char author[100];
    int year;
} Book;

int main(void) {
    Book b;
    strcpy(b.title, "The Hobbit");
    strcpy(b.author, "J.R.R. Tolkien");
    b.year = 1937;

    printf("\"%s\" by %s (%d)\n", b.title, b.author, b.year);

    return 0;
}
