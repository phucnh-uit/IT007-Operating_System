/*######################################
# University of Information Technology #
# IT007 Operating System #
# Nguyen Hoang Phuc, 23521205 #
# File: Bai2b.c #
######################################*/

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>
#include <semaphore.h>

int *a;
int n, iNum = 0;
sem_t sem1, sem2, busy;

void Arrange(int *a, int x) {
    if(x == iNum) {
        iNum--;
    }
    else {
        for(int i = x; i < iNum-1; i++) {
            a[i] = a[i+1];
        }
        iNum--;
    }
}

void *ProcessA(void *mess) {
    while(1) {
        sem_wait(&semG);
        sem_wait(&busy);
        w = x1+x2;
        v = x3+x4;
        printf("w = x1+x2 = %d\n", w);
        printf("v = x3+x4 = %d\n", v);
        sem_post(&semCD_extra);
        sem_post(&semAB);
        sem_post(&busy);
    }
}

void *ProcessC(void *mess) {
    while(1) {
        sem_wait(&semCD_extra);
        sem_wait(&semAB);
        y = v*x5;
        z = w*y;
        printf("y = v*x5 = %d\n", y);
        printf("z = w*y = %d\n", z);
        sem_post(&semEF_extra);
        sem_post(&semCD);
        sem_post(&busy);
    }
}

void *ProcessE(void *mess) {
    while(1) {
        sem_wait(&semEF_extra);
        sem_wait(&semCD);
        sem_wait(&busy);
        ans = y+z;
        printf("ans = y+z = %d\n", ans);
        sem_post(&semG);
        sem_post(&busy);
    }
}

int main() {
    printf("Nhap so phan tu: \n");
    scanf("%d", &n);
    a = (int*)malloc(n*sizeof(int));
    sem_init(&semAB, 0, 0);
    sem_init(&semCD, 0, 0);
    sem_init(&semEF_extra, 0, 0);
    sem_init(&semG, 0, 1);
    pthread_t pAB, pCD, pEF, pG;
    pthread_create(&pAB, NULL, &ProcessAB, NULL);
    pthread_create(&pCD, NULL, &ProcessCD, NULL);
    pthread_create(&pEF, NULL, &ProcessEF, NULL);
    pthread_create(&pG, NULL, &ProcessG, NULL);
    while(1) {}
    return 0;
}