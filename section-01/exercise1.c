#include <stdio.h>
#include <stdlib.h>

static void print_hello(void)
{
    puts("Hello, World!");
}

static void swap_ints(int *left, int *right)
{
    int previous_left = *left;
    *left = *right;
    *right = previous_left;
}

void FizzBuzz(int n)
{
    if (n % 15 == 0) {
        puts("FizzBuzz");
    } else if (n % 3 == 0) {
        puts("Fizz");
    } else if (n % 5 == 0) {
        puts("Buzz");
    }
}

static int compare_ints_descending(const void *left, const void *right)
{
    int a = *(const int *)left;
    int b = *(const int *)right;

    /* Compare directly to avoid overflow for INT_MIN and INT_MAX. */
    return (a < b) - (a > b);
}

int main(void)
{
    enum { ARRAY_LENGTH = 20 };
    int left = 7;
    int right = 42;

    print_hello();
    printf("Before pointer swap: %d %d\n", left, right);
    swap_ints(&left, &right);
    printf("After pointer swap:  %d %d\n", left, right);

    int *numbers = malloc(ARRAY_LENGTH * sizeof *numbers);
    if (numbers == NULL) {
        fputs("Could not allocate the FizzBuzz array.\n", stderr);
        return EXIT_FAILURE;
    }

    for (int i = 0; i < ARRAY_LENGTH; ++i) {
        *(numbers + i) = i + 1;
    }

    puts("\nFizzBuzz for the array (1 to 20):");
    for (int i = 0; i < ARRAY_LENGTH; ++i) {
        FizzBuzz(*(numbers + i));
    }

    puts("\nFizzBuzz for the loop (1 to 30):");
    for (int n = 1; n <= 30; ++n) {
        FizzBuzz(n);
    }

    qsort(numbers, ARRAY_LENGTH, sizeof *numbers, compare_ints_descending);
    puts("\nArray sorted in descending order:");
    for (int i = 0; i < ARRAY_LENGTH; ++i) {
        printf("%d%c", numbers[i], i == ARRAY_LENGTH - 1 ? '\n' : ' ');
    }

    free(numbers);
    return EXIT_SUCCESS;
}
