#include <stdio.h>
#include <string.h>

int save_names(const char *filename, char names[][50], int count) {
    FILE *fp = fopen(filename, "w");
    if (fp == NULL) {
        return 0;
    }
    for (int i = 0; i < count; i++) {
        fprintf(fp, "%s\n", names[i]);
    }
    fclose(fp);
    return 1;
}

int load_names(const char *filename, char names[][50], int max) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        return 0; // missing file is not fatal -- just nothing to load
    }

    int count = 0;
    char line[50];
    while (count < max && fgets(line, sizeof(line), fp) != NULL) {
        size_t len = strlen(line);
        if (len > 0 && line[len - 1] == '\n') {
            line[len - 1] = '\0';
        }
        strcpy(names[count], line);
        count++;
    }

    fclose(fp);
    return count;
}

int main(void) {
    char to_save[3][50] = {"Ada Lovelace", "Grace Hopper", "Alan Turing"};
    save_names("names.txt", to_save, 3);

    char loaded[10][50];
    int loaded_count = load_names("names.txt", loaded, 10);

    printf("Loaded %d name(s):\n", loaded_count);
    for (int i = 0; i < loaded_count; i++) {
        printf("  %s\n", loaded[i]);
    }

    return 0;
}
