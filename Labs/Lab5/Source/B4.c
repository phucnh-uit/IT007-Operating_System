/*######################################
# University of Information Technology #
# IT007 Operating System #
# Nguyen Hoang Phuc, 23521205 #
# File: Bai4.c #
######################################*/
#include <semaphore.h>
#include <pthread.h>
#include <stdio.h>

// gcc B4.c -o B4 -lpthread -lrt

int x = 0; 

pthread_mutex_t mutex;

void *processA()
{
    while(1){
        pthread_mutex_lock(&mutex);     // Khóa mutex
        
        x = x + 1;
        if (x == 20) 
            x = 0;
        printf("Process A | x = %d\n", x);

        pthread_mutex_unlock(&mutex);   // Mở khóa mutex
    }
}

void *processB()
{
    while(1){
        pthread_mutex_lock(&mutex);     // Khóa mutex

        x = x + 1;
        if (x == 20)
            x = 0;
        printf("Process B | x = %d\n", x);

        pthread_mutex_unlock(&mutex);   // Mở khóa mutex

    }
}

int main()
{
    pthread_mutex_init(&mutex, NULL);

    // Tạo thread cho 2 tiến trình 
    pthread_t thdA, thdB;
    pthread_create(&thdA, NULL, &processA, NULL);
    pthread_create(&thdB, NULL, &processB, NULL);

    // Chờ các thread kết thúc
    pthread_join(thdA, NULL);
    pthread_join(thdB, NULL);

    pthread_mutex_destroy(&mutex);

    return 0;
}