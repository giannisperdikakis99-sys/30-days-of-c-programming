#include <stdio.h>
#include <string.h>

int main(void) {
    char line[256];

    printf("Enter a line to log: ");
    if (fgets(line, sizeof(line), stdin) == NULL) {
        return 1;
    }
    line[strcspn(line, "\n")] = '\0';

    FILE *fp = fopen("log.txt", "a");
    if (fp == NULL) {
        perror("fopen");
        return 1;
    }

    fprintf(fp, "%s\n", line);
    fclose(fp);

    printf("logged.\n");
    return 0;
}
