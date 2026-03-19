/*######################################
# University of Information Technology #
# IT007 Operating System #
# Nguyen Hoang Phuc, 23521205 #
# File: B2sync.c #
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

// Semaphore kiểm soát quá trình thêm, xóa phần tử 
sem_t sem_full, sem_empty, sem_mutex;

void *Add()
{
    while(true) {
        sem_wait(&sem_empty);   // Chờ mảng còn chỗ trống để thêm phần tử 
        sem_wait(&sem_mutex);   // Khóa mảng

        int randnum = random() % (N + 1);
        arr[len] = randnum;
        ++len;
        printf("Add    | So phan tu cua a: %d\n", len);

        sem_post(&sem_mutex);   // Mở khóa mảng
        sem_post(&sem_full);    // Thêm phần tử vào mảng để có thể xóa
    }
}

void *Remove()
{
    while (true) {
        sem_wait(&sem_full);    // Chờ mảng có phần tử để xóa 
        sem_wait(&sem_mutex);   // Khóa mảng

        if (len == 0)
            printf("Remove | Nothing in array a\n");
        else {
            int removeIndex = random() % len;

            for(int i = removeIndex; i < len - 1; ++i) 
                arr[i] = arr[i + 1];

            --len;
            printf("Remove | So phan tu cua a: %d\n", len);
        }

        sem_post(&sem_mutex);   // Mở khóa mảng
        sem_post(&sem_empty);   // Thêm 1 chỗ trống để có thể thêm 
    }
}

int main()
{
    // Khởi tạo semaphore
    sem_init (&sem_full, 0, 0);
    sem_init (&sem_empty, 0, N);
    sem_init (&sem_mutex, 0, 1);

    // Tạo thread cho 2 tiến trình thêm và xóa
    pthread_t thdAdd, thdRemove;
    pthread_create(&thdAdd, NULL, &Add, NULL);
    pthread_create(&thdRemove, NULL, &Remove, NULL);

    // Chờ các thread kết thúc
    pthread_join(thdAdd, NULL);
    pthread_join(thdRemove, NULL);

    // Giải phóng semaphore
    sem_destroy(&sem_full);
    sem_destroy(&sem_empty);
    sem_destroy(&sem_mutex);

    return 0;
}


// #define X 50
// int count = 0;
// ++count < X
// gcc B2sync.c -o B2sync -lpthread -lrt