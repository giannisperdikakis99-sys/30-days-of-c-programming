#include <stdio.h>

int main(void) {
    FILE *out = fopen("output.txt", "w");
    if (out == NULL) {
        perror("fopen (write)");
        return 1;
    }

    fprintf(out, "First line\n");
    fprintf(out, "Second line\n");
    fprintf(out, "Third line\n");
    fclose(out);

    FILE *in = fopen("output.txt", "r");
    if (in == NULL) {
        perror("fopen (read)");
        return 1;
    }

    char line[256];
    while (fgets(line, sizeof(line), in) != NULL) {
        printf("%s", line);
    }
    fclose(in);

    return 0;
}
