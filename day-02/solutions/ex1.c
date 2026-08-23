#include <stdio.h>
#include <stdbool.h>

int main(void)
{
    char initial = 'A';
    int age = 25;
    float height = 1.78f;
    bool is_student = true;

    printf("Initial: %c\n", initial);
    printf("Age: %d\n", age);
    printf("Height: %.2f m\n", height);
    printf("Is student: %d\n", is_student);

    return 0;
}
