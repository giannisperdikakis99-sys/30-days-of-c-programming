#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NOTES_FILE "notes.txt"
#define TEMP_FILE  "notes.tmp"

static void add_note(void) {
    char line[256];

    printf("Note: ");
    if (fgets(line, sizeof(line), stdin) == NULL) {
        return;
    }
    line[strcspn(line, "\n")] = '\0';

    if (line[0] == '\0') {
        printf("empty note, not added.\n");
        return;
    }

    FILE *fp = fopen(NOTES_FILE, "a");
    if (fp == NULL) {
        perror("fopen");
        return;
    }
    fprintf(fp, "%s\n", line);
    fclose(fp);

    printf("added.\n");
}

static void list_notes(void) {
    FILE *fp = fopen(NOTES_FILE, "r");
    if (fp == NULL) {
        printf("no notes yet.\n");
        return;
    }

    char line[256];
    int n = 1;
    while (fgets(line, sizeof(line), fp) != NULL) {
        printf("%d) %s", n++, line);
    }
    fclose(fp);

    if (n == 1) {
        printf("no notes yet.\n");
    }
}

static void delete_note(int number) {
    FILE *src = fopen(NOTES_FILE, "r");
    if (src == NULL) {
        printf("no notes yet.\n");
        return;
    }

    FILE *dst = fopen(TEMP_FILE, "w");
    if (dst == NULL) {
        perror("fopen");
        fclose(src);
        return;
    }

    char line[256];
    int n = 1;
    int found = 0;
    while (fgets(line, sizeof(line), src) != NULL) {
        if (n == number) {
            found = 1;
        } else {
            fputs(line, dst);
        }
        n++;
    }

    fclose(src);
    fclose(dst);

    if (found) {
        remove(NOTES_FILE);
        rename(TEMP_FILE, NOTES_FILE);
        printf("deleted note %d.\n", number);
    } else {
        remove(TEMP_FILE);
        printf("no note numbered %d.\n", number);
    }
}

int main(void) {
    char choice[16];

    for (;;) {
        printf("\n(a)dd, (l)ist, (d)elete, (q)uit: ");
        if (fgets(choice, sizeof(choice), stdin) == NULL) {
            break;
        }

        if (choice[0] == 'a') {
            add_note();
        } else if (choice[0] == 'l') {
            list_notes();
        } else if (choice[0] == 'd') {
            char num_buf[16];
            printf("note number to delete: ");
            if (fgets(num_buf, sizeof(num_buf), stdin) != NULL) {
                delete_note(atoi(num_buf));
            }
        } else if (choice[0] == 'q') {
            break;
        } else {
            printf("unknown choice\n");
        }
    }

    return 0;
}
