#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define SORT_BY_ARRIVAL 0
#define SORT_BY_PID 1
#define SORT_BY_BURST 2
#define SORT_BY_START 3
#define SORT_BY_REMAIN 4

// 1 0 12 2 2 7 3 5 8 4 9 3 5 12 6
// 1 0 4 2 2 5 3 4 7 4 5 6 5 10 10
// 1 0 5 2 4 6 3 7 10 4 8 10 5 10 4

// 1 0 10 2 2 29 3 4 3 4 5 7 5 7 12
// 1 0 10 2 1 3 3 2 2 4 3 1 5 4 5


typedef struct{
    int iPID;
    int iArrival, iBurst;
    int iStart, iFinish, iWaiting, iResponse, iTaT, iRemain;
} PCB;

void inputProcess(int n, PCB P[]);
void printProcess(int n, PCB P[]);
void pushProcess(int *n, PCB P[], PCB Q);
void removeProcess(int *n, int index, PCB P[]);
void quickSort(PCB P[], int l, int r, int iCriteria);
void calculateAWT(int n, PCB P[]);
void calculateATaT(int n, PCB P[]);
void swapProcess(PCB *P, PCB *Q);

void inputProcess(int n, PCB P[]) {
    printf("Input PID, Arrival Time and Burst Time for processes\n");
    for (int i = 0; i < n; ++i) {
        printf("Process %d: ", i + 1);
        scanf("%d %d %d", &P[i].iPID, &P[i].iArrival, &P[i].iBurst);
        P[i].iRemain = P[i].iBurst;
        P[i].iStart = P[i].iFinish = P[i].iWaiting = P[i].iResponse = P[i].iTaT = 0;
    }
}

void printProcess(int n, PCB P[]) {
    printf("\nPID\tArrival\tBurst\tStart\tFinish\tWaiting\tResponse\tTaT\tRemain\n");
    for (int i = 0; i < n; ++i) {
        printf("%d\t%d\t%d\t%d\t%d\t%d\t%d\t\t%d\t%d\n",
            P[i].iPID, P[i].iArrival, P[i].iBurst, P[i].iStart,
            P[i].iFinish, P[i].iWaiting, P[i].iResponse, P[i].iTaT, P[i].iRemain);
    }
}

// void printProcess(int n, PCB P[]) {
//     printf("\nPID\tArrival\tBurst\tStart\tFinish\tWaiting\tResponse\tTaT\n");
//     for (int i = 0; i < n; ++i) {
//         printf("%d\t%d\t%d\t%d\t%d\t%d\t%d\t\t%d\n",
//             P[i].iPID, P[i].iArrival, P[i].iBurst, P[i].iStart,
//             P[i].iFinish, P[i].iWaiting, P[i].iResponse, P[i].iTaT);
//     }
// }

void swapProcess(PCB *P, PCB *Q) {
    PCB temp = *P;
    *P = *Q;
    *Q = temp;
}

void quickSort(PCB P[], int l, int r, int iCriteria)
{
    if (l >= r) return;
    int i = l, j = r, m = (l + r) / 2;
    int pivot, left, right;
    switch(iCriteria) 
    {
        case SORT_BY_ARRIVAL: 
            pivot = P[m].iArrival; left = P[i].iArrival; right = P[j].iArrival; break;
        case SORT_BY_BURST: 
            pivot = P[m].iBurst; left = P[i].iBurst; right = P[j].iBurst; break;
        case SORT_BY_REMAIN: 
            pivot = P[m].iRemain; left = P[i].iRemain; right = P[j].iRemain; break;
        case SORT_BY_START: 
            pivot = P[m].iStart; left = P[i].iStart; right = P[j].iStart; break;
        default: // PID
            pivot = P[m].iPID; left = P[i].iPID; right = P[j].iPID; 
    }
    
    while(i < j) 
    {
        while (left < pivot) {
            i++;
            switch(iCriteria) {
                case SORT_BY_ARRIVAL: 
                    left = P[i].iArrival; break;
                case SORT_BY_BURST: 
                    left = P[i].iBurst; break;
                case SORT_BY_REMAIN: 
                    left = P[i].iRemain; break;
                case SORT_BY_START: 
                    left = P[i].iStart; break;
                default: // PID
                    left = P[i].iPID; 
            }   
        }
        while (right > pivot) {
            j--;
            switch(iCriteria) {
                case SORT_BY_ARRIVAL: 
                    right = P[j].iArrival; break;
                case SORT_BY_BURST: 
                    right = P[j].iBurst; break;
                case SORT_BY_REMAIN: 
                    right = P[j].iRemain; break;
                case SORT_BY_START: 
                    right = P[j].iStart; break;
                default: // PID
                    right = P[j].iPID; 
            }   
        }

        if (i <= j) {
            swapProcess(&P[i], &P[j]);
            i++; j--;
        }
    }

    if (l < j) quickSort(P, l, j, iCriteria);
    if (i < r) quickSort(P, i, r, iCriteria);
}

void pushProcess(int *n, PCB P[], PCB Q) {
    P[*n] = Q;
    (*n)++;
}

void removeProcess(int *n, int index, PCB P[]) {
    for (int i = index; i < (*n) - 1; ++i)
        P[i] = P[i + 1];
    (*n)--;
}

// Thoi gian cho trung binh
void calculateAWT(int n, PCB P[]) {
    float total = 0;
    for (int i = 0; i < n; ++i)
        total += P[i].iWaiting;
    printf("Average Waiting Time: %.2f\n", total / n);
}

// Thoi gian hoan thanh trung binh
void calculateATaT(int n, PCB P[]) {
    float total = 0;
    for (int i = 0; i < n; ++i)
        total += P[i].iTaT;
    printf("Average Turnaround Time: %.2f\n", total / n);
}




// void exportGanttChart(int n, PCB P[]) {
//     printf("Gantt Chart:\n|");
//     for (int i = 0; i < n; ++i)
//         printf(" P%d |", P[i].iPID);
//     printf("\n0");
//     for (int i = 0; i < n; ++i)
//         printf("   %d", P[i].iFinish);
//     printf("\n");
// }


    // PCB(int iPID, int iArrival, iBurst, int iStart, int iFinish, int iWaiting, int iResponse, int iTaT) {
    //     this.iPID = iPID, this.iBurst = iBurst, this.iStart = iStart, this.iFinish = iFinish, this.iWaiting = iWaiting, 
    //     this.iPID = iPID, this.iPID = iPID, this.iPID = iPID, 
    // }
