#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#define MAX_UPDATES 2000000

struct shared_data {
    int value;
};
 
struct shared_data counter;
pthread_mutex_t mutex;

// Thread1
void *thread1(void *arg) {
    int i;
    int bonus_count = 0;
    for (i = 0; i < MAX_UPDATES; i++) {
        pthread_mutex_lock(&mutex);
        counter.value++;
        if (counter.value % 100 == 0) {
            counter.value += 100; 
            bonus_count++;
        }
        pthread_mutex_unlock(&mutex);
    }
    
    printf("I'm thread1, I did %d updates and I got the bonus for %d times, counter = %d\n",
           MAX_UPDATES, bonus_count, counter.value);
    return NULL;
}
// Thread2
void *thread2(void *arg) {
    int i;
    for (i = 0; i < MAX_UPDATES; i++) {
        pthread_mutex_lock(&mutex);
        counter.value++;
        pthread_mutex_unlock(&mutex);
    }
    
    printf("I'm thread2, I did %d updates, counter = %d\n",
           MAX_UPDATES, counter.value);
    return NULL;
}

int main() {
    pthread_t tid[2];
    int rc;

    // Mutex lock
    if ((pthread_mutex_init(&mutex, NULL))) {
        printf("Error occurred when initializing mutex lock.");
        exit(0);
    }

    // Create thread1
    if ((rc = pthread_create(&tid[0], NULL, thread1, NULL))) {
        fprintf(stderr, "ERROR: pthread_create for thread1, rc: %d\n", rc);
        exit(0);
    }

    // Create thread2
    if ((rc = pthread_create(&tid[1], NULL, thread2, NULL))) {
        fprintf(stderr, "ERROR: pthread_create for thread2, rc: %d\n", rc);
        exit(0);
    }

    // Wait for threads to finish and clean
    pthread_join(tid[0], NULL);
    pthread_join(tid[1], NULL);

    printf("from parent counter = %d\n", counter.value);
    pthread_mutex_destroy(&mutex);

    return 0;
}
