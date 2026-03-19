/*######################################
# University of Information Technology #
# IT007 Operating System #
# Nguyen Hoang Phuc, 23521205 #
# File: B2.c #
######################################*/
#include <stdlib.h>
#include <semaphore.h>
#include <pthread.h>
#include <stdio.h>
#include <math.h>
#include <stdbool.h>
#define N 30

int arr[N];
int len = 0;

void *Add()
{
    while(true) {
        if(len == N) break;

        int randnum = random() % (N + 1);
        arr[len] = randnum;
        ++len;
        printf("Add    | So phan tu cua a: %d\n", len);
    }
}

void *Remove()
{
    while (true) {
        if (len == 0) 
            printf("Remove | Nothing in array a\n");
        else {
            int removeIndex = random() % len;

            for(int i = removeIndex; i < len - 1; ++i) 
                arr[i] = arr[i + 1];

            --len;
            printf("Remove | So phan tu cua a: %d\n", len);
        }
    }
}

int main()
{
    // Tạo thread cho 2 tiến trình thêm và xóa
    pthread_t thdAdd, thdRemove;
    pthread_create(&thdAdd, NULL, &Add, NULL);
    pthread_create(&thdRemove, NULL, &Remove, NULL);

    // Chờ các thread kết thúc 
    pthread_join(thdAdd, NULL);
    pthread_join(thdRemove, NULL);

    return 0;
}

// gcc B2.c -o B2 -lpthread -lrt
