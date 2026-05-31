#include <pthread.h>
#include "thread_chain.h"

void *my_thread(void *data) {
    thread_hello();
    
    int remaining = *((int *)data);

    if (remaining > 0) {
        int next = remaining - 1;
        pthread_t thread_handle;
        pthread_create(&thread_handle, NULL, my_thread, &next);
        pthread_join(thread_handle, NULL);
    }

    return NULL;
}

void my_main(void) {
    int remaining = 49;  // my_main creates thread 1, so 49 more needed
    pthread_t thread_handle;
    pthread_create(&thread_handle, NULL, my_thread, &remaining);

    pthread_join(thread_handle, NULL);
}
