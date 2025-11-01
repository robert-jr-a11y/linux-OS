// dining_philosophers.c
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define NUM_PHILOSOPHERS 5

sem_t chopstick[NUM_PHILOSOPHERS];

void *philosopher(void *num) {
    int id = *(int *)num;
    printf("Philosopher %d is thinking...\n", id);
    sleep(1);

    // pick up left chopstick
    sem_wait(&chopstick[id]);
    // pick up right chopstick (id+1)%5
    sem_wait(&chopstick[(id + 1) % NUM_PHILOSOPHERS]);

    printf("Philosopher %d is eating...\n", id);
    sleep(2);

    // put down chopsticks
    sem_post(&chopstick[id]);
    sem_post(&chopstick[(id + 1) % NUM_PHILOSOPHERS]);

    printf("Philosopher %d finished eating and left chopsticks.\n", id);
    return NULL;
}

int main() {
    pthread_t tid[NUM_PHILOSOPHERS];
    int phil[NUM_PHILOSOPHERS];

    for (int i = 0; i < NUM_PHILOSOPHERS; i++) {
        sem_init(&chopstick[i], 0, 1);  // initialize each chopstick
    }

    for (int i = 0; i < NUM_PHILOSOPHERS; i++) {
        phil[i] = i;
        pthread_create(&tid[i], NULL, philosopher, &phil[i]);
        sleep(1); // small delay to reduce contention
    }

    for (int i = 0; i < NUM_PHILOSOPHERS; i++) {
        pthread_join(tid[i], NULL);
    }

    for (int i = 0; i < NUM_PHILOSOPHERS; i++) {
        sem_destroy(&chopstick[i]);
    }

    printf("Dining Philosophers simulation complete.\n");
    return 0;
}
