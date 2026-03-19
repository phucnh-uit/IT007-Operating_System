/*######################################
# University of Information Technology #
# IT007 Operating System #
# Nguyen Hoang Phuc, 23521205 #
# File: B3.c #
######################################*/
#include <semaphore.h>
#include <pthread.h>
#include <stdio.h>

// gcc B3.c -o B3 -lpthread -lrt

int x = 0; 

void *processA()
{
    while(1){
        x = x + 1;
        if (x == 20) 
            x = 0;
        printf("Process A | x = %d\n", x);
    }
}

void *processB()
{
    while(1){
        x = x + 1;
        if (x == 20)
            x = 0;
        printf("Process B | x = %d\n", x);
    }
}

int main()
{
    // Tạo thread cho 2 tiến trình 
    pthread_t thdA, thdB;
    pthread_create(&thdA, NULL, &processA, NULL);
    pthread_create(&thdB, NULL, &processB, NULL);

    // Chờ các thread kết thúc
    pthread_join(thdA, NULL);
    pthread_join(thdB, NULL);

    return 0;
}
