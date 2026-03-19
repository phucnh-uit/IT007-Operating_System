/*######################################
# University of Information Technology #
# IT007 Operating System #
# Nguyen Hoang Phuc, 23521205 #
# File: example_thread_selfexit.c #
######################################*/
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#define NUM_THREADS 2

// gcc selfexit.c -o selfexit -pthread

// Các tiểu trình được tạo mới kết thúc trước khi tiểu trình main kết thúc

void *thread_print(void *threadid)
{
    long tid = *((long *)threadid); // Ép kiểu con trỏ void* sang con trỏ long* và Lấy giá trị từ con trỏ

    printf("Hello IT007! I'm Thread #%ld ^_^!!!\n", tid);

    // Hàm pthread_exit được thread gọi ngoài hàm main() thì nó sẽ dừng thread đang gọi pthread_exit
    pthread_exit(NULL);
}

int main()
{
    pthread_t threads[NUM_THREADS];
    int check;
    long tID;
    long thread_ids[NUM_THREADS]; // Mảng để lưu các ID của thread

    for(tID = 0; tID < NUM_THREADS; tID++){
        thread_ids[tID] = tID; // Lưu ID của thread vào mảng
        printf("I'm Main Thread: create Thread: #%ld\n", tID);
        check = pthread_create(&threads[tID], NULL, thread_print, &thread_ids[tID]); // Truyền địa chỉ của thread_ids[tID]
        if (check != 0){
            printf("ERROR!!! I'm Main Thread, can't create Thread #%ld ", tID);
            exit(-1);
        }
    }

    sleep(3);
    /* Last thing that main() should do */
    // Hàm pthread_exit được gọi trong main() thì nó sẽ đợi các thread trong main (mảng threads) dừng rồi nó mới dừng
    pthread_exit(NULL);
}
