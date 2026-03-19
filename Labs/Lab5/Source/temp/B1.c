/*######################################
# University of Information Technology #
# IT007 Operating System #
# Nguyen Hoang Phuc, 23521205 #
# File: Bai1.c #
######################################*/
#include <semaphore.h>
#include <pthread.h>
#include <stdio.h>
#include <stdbool.h>
#define MS 1205

// Số lượng hàng bán, hàng sản xuất
int sells = 0, products = 0;
// Semaphore kiểm soát bán hàng, sản xuất
sem_t sem_sell, sem_produce;

void *Sell()
{
    while (true){
        sem_wait(&sem_sell); // Chờ có hàng để bán
        sells++;             // Bán hàng
        printf("Process A: sells = %d, products = %d\n", sells, products);
        sem_post(&sem_produce); // Báo kho có chỗ trống
    }
}

void *Produce()
{
    while (true) {
        sem_wait(&sem_produce); // Chờ kho có chỗ trống
        products++;            // Sản xuất hàng
        printf("Process B: sells = %d, products = %d\n", sells, products);
        sem_post(&sem_sell);   // Báo có hàng để bán
    }
}

// gcc B1.c -o B1 -lpthread -lrt

int main() 
{
    // Khởi tạo semaphore
    sem_init (&sem_sell, 0, 0);
    sem_init (&sem_produce, 0, MS);

    // Tạo thread cho 2 tiến trình bán và mua
    pthread_t thdSell, thdProduce;
    pthread_create(&thdSell, NULL, &Sell, NULL);
    pthread_create(&thdProduce, NULL, &Produce, NULL);

    // Giải phóng semaphore
    sem_destroy(&sem_sell);
    sem_destroy(&sem_produce);

    return 0;
}