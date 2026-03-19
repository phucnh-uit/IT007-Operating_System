#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define SORT_BY_ARRIVAL 0
#define SORT_BY_PID 1
#define SORT_BY_BURST 2
#define SORT_BY_START 3

typedef struct{
    int iPID;
    int iArrival, iBurst;
    // Thoi diem bat dau, thoi diem hoan thanh
    int iStart, iFinish, iWaiting, iResponse, iTaT;
} PCB;

void inputProcess(int n, PCB P[]);
void printProcess(int n, PCB P[]);
void exportGanttChart (int n, PCB P[]);
void pushProcess(int *n, PCB P[], PCB Q);
void removeProcess(int *n, int index, PCB P[]);
int swapProcess(PCB *P, PCB *Q);
// int partition (PCB P[], int low, int high, int iCriteria);
// void quickSort(PCB P[], int low, int high, int iCriteria);
void QuickSort(PCB P[], int l, int r, int iCriteria);
void calculateAWT(int n, PCB P[]);
void calculateATaT(int n, PCB P[]);

int main()
{
    PCB Input[5];
    PCB ReadyQueue[5];
    PCB TerminatedArray[5];
    int iNumberOfProcess;
    printf("Please input number of Process: ");
    scanf("%d", &iNumberOfProcess);

    int iRemain = iNumberOfProcess, iReady = 0, iTerminated = 0;
    inputProcess(iNumberOfProcess, Input);
    QuickSort(Input, 0, iNumberOfProcess - 1, SORT_BY_ARRIVAL); // SORT_BY_BURST SORT_BY_ARRIVAL

    // Them process dau tien Input[0] vao hang doi Ready va xoa khoi Input
    pushProcess(&iReady, ReadyQueue, Input[0]);
    removeProcess(&iRemain, 0, Input);

    ReadyQueue[0].iStart = ReadyQueue[0].iArrival;
    ReadyQueue[0].iFinish = ReadyQueue[0].iStart + ReadyQueue[0].iBurst;
    ReadyQueue[0].iResponse = ReadyQueue[0].iStart - ReadyQueue[0].iArrival;
    ReadyQueue[0].iWaiting = ReadyQueue[0].iResponse;
    ReadyQueue[0].iTaT = ReadyQueue[0].iFinish - ReadyQueue[0].iArrival;
    printf("\nReady Queue: ");
    printProcess(1, ReadyQueue);
    
    while (iTerminated < iNumberOfProcess)
    {
        // Kiem tra mang Input
        while (iRemain > 0)
        {
            // Kiem tra process dau mang Input
            if (Input[0].iArrival <= ReadyQueue[0].iFinish)
            {
                QuickSort(Input, 0, iNumberOfProcess - 1, SORT_BY_BURST);

                // Trong khi process ReadyQueue[0] trong hang doi Ready dang thuc thi,
                // Them cac process cua mang Input den, vao hang doi Ready va xoa khoi mang Input 
                pushProcess(&iReady, ReadyQueue, Input[0]);
                removeProcess(&iRemain, 0, Input);
                continue;
            }
            else break;
        }

        // Kiem tra hang doi Ready
        if (iReady > 0)
        {
            // Them process dau hang doi Ready vao hang doi Terminate va xoa khoi hang doi Ready
            pushProcess(&iTerminated, TerminatedArray, ReadyQueue[0]);
            removeProcess(&iReady, 0, ReadyQueue);
            
            // Thiet lap thong so cua process dau hang doi Ready
            ReadyQueue[0].iStart = TerminatedArray[iTerminated - 1].iFinish;
            ReadyQueue[0].iFinish = ReadyQueue[0].iStart + ReadyQueue[0].iBurst;
            ReadyQueue[0].iResponse = ReadyQueue[0].iStart - ReadyQueue[0].iArrival;
            ReadyQueue[0].iWaiting = ReadyQueue[0].iResponse;
            ReadyQueue[0].iTaT = ReadyQueue[0].iFinish - ReadyQueue[0].iArrival;

            printf("\nReady Queue: ");
            printProcess(iReady, ReadyQueue);
        }
    }

    printf("\n===== FCFS Scheduling =====\n");
    exportGanttChart(iTerminated, TerminatedArray);
    QuickSort(TerminatedArray, 0, iTerminated - 1, SORT_BY_PID); 
    calculateAWT(iTerminated, TerminatedArray);
    calculateATaT(iTerminated, TerminatedArray);

    return 0;
}


void inputProcess(int n, PCB P[]) {
    printf("Enter PID, Arrival Time and Burst Time for processes\n");
    for (int i = 0; i < n; ++i) {
        printf("Process %d: ", i + 1);
        scanf("%d %d %d", &P[i].iPID, &P[i].iArrival, &P[i].iBurst);
        P[i].iStart = P[i].iFinish = P[i].iWaiting = P[i].iResponse = P[i].iTaT = 0;
    }
}

void QuickSort(PCB P[], int l, int r, int iCriteria)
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

    if (l < j) QuickSort(P, l, j, iCriteria);
    if (i < r) QuickSort(P, i, r, iCriteria);
}

    // printf("[%d:%d]\t", l, r);
    // for(int i = l; i < r + 1; ++i) {
    //     int a;
    //     switch(iCriteria) {
    //         case SORT_BY_ARRIVAL: 
    //             a = P[i].iArrival; break;
    //         case SORT_BY_BURST: 
    //             a = P[i].iBurst; break;
    //         default: // PID
    //             a = P[i].iPID; 
    //     }   
    //     printf("%d ", a);
    // }

    // printf("\n");

void printProcess(int n, PCB P[]) {
    printf("\nPID\tArrival\tBurst\tStart\tFinish\tWaiting\tResponse\tTaT\n");
    for (int i = 0; i < n; ++i) {
        printf("%d\t%d\t%d\t%d\t%d\t%d\t%d\t\t%d\n",
            P[i].iPID, P[i].iArrival, P[i].iBurst, P[i].iStart,
            P[i].iFinish, P[i].iWaiting, P[i].iResponse, P[i].iTaT);
    }
}

void exportGanttChart(int n, PCB P[]) {
    printf("Gantt Chart:\n|");
    for (int i = 0; i < n; ++i)
        printf(" P%d |", P[i].iPID);
    printf("\n0");
    for (int i = 0; i < n; ++i)
        printf("   %d", P[i].iFinish);
    printf("\n");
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

int swapProcess(PCB *P, PCB *Q) {
    PCB temp = *P;
    *P = *Q;
    *Q = temp;
    return 1;
}

int partition(PCB P[], int low, int high, int iCriteria) {
    int pivot;
    switch(iCriteria) {
        case SORT_BY_PID: pivot = P[high].iPID; break;
        case SORT_BY_ARRIVAL: pivot = P[high].iArrival; break;
        case SORT_BY_BURST: pivot = P[high].iBurst; break;
        case SORT_BY_START: pivot = P[high].iStart; break;
        default: pivot = P[high].iArrival;
    }

    int i = low - 1;
    for (int j = low; j < high; ++j) {
        int val;
        switch(iCriteria) {
            case SORT_BY_PID: val = P[j].iPID; break;
            case SORT_BY_ARRIVAL: val = P[j].iArrival; break;
            case SORT_BY_BURST: val = P[j].iBurst; break;
            case SORT_BY_START: val = P[j].iStart; break;
            default: val = P[j].iArrival;
        }

        if (val < pivot) {
            i++;
            swapProcess(&P[i], &P[j]);
        }
    }
    swapProcess(&P[i + 1], &P[high]);
    return i + 1;
}

void quickSort(PCB P[], int low, int high, int iCriteria) {
    if (low < high) {
        int pi = partition(P, low, high, iCriteria);
        quickSort(P, low, pi - 1, iCriteria);
        quickSort(P, pi + 1, high, iCriteria);
    }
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