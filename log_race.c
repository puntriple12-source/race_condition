#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define THREADS 3
#define WRITES  5

char log_buffer[50];
volatile int log_index = 0;

void *logger(void *arg)
{
    char id = *(char *)arg;

    for (int i = 0; i < WRITES; i++) {
        int idx = log_index;    
        usleep(100);            
        log_buffer[idx] = id;   
        log_index = idx + 1;    
    }
    return NULL;
}

int main(void)
{
    pthread_t t[THREADS];
    char ids[THREADS] = {'1', '2', '3'};

    for (int i = 0; i < THREADS; i++) {
        if (pthread_create(&t[i], NULL, logger, &ids[i]) != 0) {
            fprintf(stderr, "pthread_create failed\n");
            return EXIT_FAILURE;
        }
    }
    for (int i = 0; i < THREADS; i++)
        pthread_join(t[i], NULL);

    printf("Log buffer:      %s\n", log_buffer);
    printf("Final log_index: %d (expected %d)\n", log_index, THREADS * WRITES);
    return 0;
}

