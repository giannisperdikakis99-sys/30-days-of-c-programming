/*
 * Mini-project: File-based notes app
 *
 * Persist simple text notes to "notes.txt", one note per line.
 * Offer a menu loop with these actions:
 *
 *   a) Add a note    -- append a line to notes.txt
 *   l) List notes    -- print every line with its line number
 *   d) Delete a note -- remove one line by number (rewrite the file
 *                       without that line; see the README's
 *                       copy-and-replace pattern)
 *   q) Quit
 *
 * Notes must persist between runs: add a note, quit, run again, and
 * the note should still be listed.
 */

#include <stdio.h>
#include <string.h>

#define NOTES_FILE "notes.txt"

void add_note(void) {
    /* TODO: read a line from stdin and append it to NOTES_FILE */
}

void list_notes(void) {
    /* TODO: open NOTES_FILE for reading and print each line, numbered */
}

void delete_note(int number) {
    (void)number;
    /* TODO: rewrite NOTES_FILE without the given line number,
     *       using a temporary file and rename/remove */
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
            /* TODO: prompt for a note number and call delete_note */
        } else if (choice[0] == 'q') {
            break;
        } else {
            printf("unknown choice\n");
        }
    }

    return 0;
}
