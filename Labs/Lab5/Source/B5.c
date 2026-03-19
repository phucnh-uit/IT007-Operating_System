/*######################################
# University of Information Technology #
# IT007 Operating System #
# Nguyen Hoang Phuc, 23521205 #
# File: Bai5.c #
######################################*/

#include <stdio.h>
#include <stdlib.h>
#include <semaphore.h>
#include <pthread.h>

int x1 = 6, x2 = 5, x3 = 4, x4 = 3, x5 = 2, x6 = 1;
int w = 0, v = 0, y = 0, z = 0, ans = 0;
sem_t sem_ab, sem_cd, sem_ef, sem_g;

void *Calculate_ab() {
    sem_wait(&sem_ab);

    w = x1 * x2;
    v = x3 * x4;
    printf("-----------------------\n");
    printf("(a) w = x1 * x2 = %d\n", w);
    printf("(b) v = x3 * x4 = %d\n", v);

    sem_post(&sem_cd);
}

void *Calculate_cd() {
    sem_wait(&sem_cd);

    y = v * x5;
    z = v * x6;
    printf("(c) y = v * x5 = %d\n", y);
    printf("(d) z = v * x6 = %d\n", z);

    sem_post(&sem_ef);
}

void *Calculate_ef() {
    sem_wait(&sem_ef);

    y = w * y;
    z = w * z;
    printf("(e) y = w * y = %d\n", y);
    printf("(f) z = w * z = %d\n", z);

    sem_post(&sem_g);
}

void *Calculate_g() {
    sem_wait(&sem_g);   

    ans = y + z;
    printf("(g) ans = y + z = %d\n", ans);

    sem_post(&sem_ab);
}

// gcc B5.c -o B5 -lpthread -lrt

int main() {
    // Khởi tạo semaphore
    sem_init(&sem_ab, 0, 1);
    sem_init(&sem_cd, 0, 0);
    sem_init(&sem_ef, 0, 0);
    sem_init(&sem_g, 0, 0);
    
    // Tạo thread 
    pthread_t thd_ab, thd_cd, thd_ef, thd_g;
    pthread_create(&thd_g, NULL, &Calculate_g, NULL);
    pthread_create(&thd_ef, NULL, &Calculate_ef, NULL);
    pthread_create(&thd_cd, NULL, &Calculate_cd, NULL);

    pthread_create(&thd_ab, NULL, &Calculate_ab, NULL);

    // Chờ thread 
    pthread_join(thd_ab, NULL);
    pthread_join(thd_cd, NULL);
    pthread_join(thd_ef, NULL);
    pthread_join(thd_g, NULL);

    // Giải phóng semaphore
    sem_destroy(&sem_ab);
    sem_destroy(&sem_cd);
    sem_destroy(&sem_ef);
    sem_destroy(&sem_g);

    return 0;
}