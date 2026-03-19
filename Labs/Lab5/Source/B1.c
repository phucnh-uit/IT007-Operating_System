/*######################################
# University of Information Technology #
# IT007 Operating System #
# Nguyen Hoang Phuc, 23521205 #
# File: B1.c #
######################################*/
#include <semaphore.h>
#include <pthread.h>
#include <stdio.h>
#include <stdbool.h>

// Số lượng hàng được bán, sản xuất
int sells = 0, products = 0;
// Semaphore kiểm soát bán, sản xuất hàng
sem_t sem_full, sem_empty;

void *Sell()
{
    while (true){
        sem_wait(&sem_full); // Chờ kho có hàng để bán 
        sells++;             // Bán hàng
        printf("Sell   | sells    = %d\n", sells);
        sem_post(&sem_empty); // Thêm 1 chỗ trống để sản xuất hàng
    }
}

void *Produce()
{
    while (true) {
        sem_wait(&sem_empty); // Chờ kho có chỗ trống để sản xuất hàng
        products++;            // Sản xuất hàng
        printf("Produce | products = %d\n", products);
        sem_post(&sem_full);   // Thêm 1 sản phẩm vào trong kho để bán hàng
    }
}

int main() 
{
    // Khởi tạo semaphore
    sem_init (&sem_full, 0, 0);
    sem_init (&sem_empty, 0, 1205);

    // Tạo thread cho 2 tiến trình bán và mua
    pthread_t thdSell, thdProduce;
    pthread_create(&thdSell, NULL, &Sell, NULL);
    pthread_create(&thdProduce, NULL, &Produce, NULL);

    // Chờ các thread kết thúc
    pthread_join(thdSell, NULL);
    pthread_join(thdSell, NULL);

    // Giải phóng semaphore
    sem_destroy(&sem_full);
    sem_destroy(&sem_empty);

    return 0;
}

// gcc B1.c -o B1 -lpthread -lrt
// gcc temp/Bai1.c -o temp/Bai1 -lpthread -lrt