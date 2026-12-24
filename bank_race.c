#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

#define ITERATIONS 100000

volatile int bank_balance = 1000;

void *depositor(void *arg)
{
    (void)arg;
    for (int i = 0; i < ITERATIONS; i++)
        bank_balance = bank_balance + 10;
    return NULL;
}

void *withdrawer(void *arg)
{
    (void)arg;
    for (int i = 0; i < ITERATIONS; i++)
        bank_balance = bank_balance - 10;
    return NULL;
}

int main(void)
{
    pthread_t a, b;

    if (pthread_create(&a, NULL, depositor, NULL) != 0 ||
        pthread_create(&b, NULL, withdrawer, NULL) != 0) {
        fprintf(stderr, "pthread_create failed\n");
        return EXIT_FAILURE;
    }

    pthread_join(a, NULL);
    pthread_join(b, NULL);

    printf("Expected balance: 1000\n");
    printf("Final balance:    %d\n", bank_balance);
    return 0;
}


