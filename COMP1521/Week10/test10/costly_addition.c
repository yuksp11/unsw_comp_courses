#include <stdlib.h>
#include <pthread.h>

void *increment_and_sleep(void *arg);

void costly_addition(int num)
{
    pthread_t threads[num];

    // create all threads at once so sleeps run concurrently
    for (int i = 0; i < num; i++) {
        pthread_create(&threads[i], NULL, increment_and_sleep, NULL);
    }
    
    // wait for all threads to finish before returning
    for (int i = 0; i < num; i++) {
        pthread_join(threads[i], NULL);
    }
}
