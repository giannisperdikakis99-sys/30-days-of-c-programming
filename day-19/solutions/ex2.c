#include <stdio.h>

enum Season { SPRING, SUMMER, FALL, WINTER };

const char *describe_season(enum Season s) {
    switch (s) {
        case SPRING: return "warm and blooming";
        case SUMMER: return "hot and sunny";
        case FALL:   return "cool and windy";
        case WINTER: return "cold and snowy";
        default:     return "unknown season";
    }
}

int main(void) {
    for (enum Season s = SPRING; s <= WINTER; s++) {
        printf("Season %d: %s\n", s, describe_season(s));
    }
    return 0;
}
