#include "SyncAlgorithm.h"

int main()
{
    // Nhap so tien trinh
    int iNumberOfProcess, quantum;
    printf("Input number of Process: ");
    scanf("%d", &iNumberOfProcess);
    printf("Input quantum time: ");
    scanf("%d", &quantum);
    
    PCB Input[iNumberOfProcess];
    PCB ReadyQueue[iNumberOfProcess * 2];
    PCB TerminatedArray[iNumberOfProcess];
    int currentTime = 0;
    int iRemain = iNumberOfProcess, iReady = 0, iTerminated = 0;

    // Nhap PCB cua cac tien trinh va sap xep cac tien trinh theo Arrival time
    inputProcess(iNumberOfProcess, Input);
    quickSort(Input, 0, iNumberOfProcess - 1, SORT_BY_ARRIVAL);

    // 1 0 12 2 2 7 3 5 8 4 9 3 5 12 6

    // Them process dau tien Input[0] vao ReadyQueue
    pushProcess(&iReady, ReadyQueue, Input[0]);
    removeProcess(&iRemain, 0, Input);

    ReadyQueue[0].iStart = ReadyQueue[0].iArrival;
    ReadyQueue[0].iResponse = ReadyQueue[0].iStart - ReadyQueue[0].iArrival;

    while (iTerminated < iNumberOfProcess)
    {
        int delta;
        PCB temp;

        // Kiem tra mang Input
        while (iRemain > 0 || temp.iRemain > 0 || ReadyQueue[0].iRemain > 0)
        {
            delta = (ReadyQueue[0].iRemain > quantum) ? quantum : ReadyQueue[0].iRemain;
            temp = ReadyQueue[0];

            // Cap nhat thoi gian hien tai
            currentTime += delta;
            temp.iRemain -= delta;
            if(temp.iRemain > 0) {
                printf("\nXoa process0 (t = %d): %d\n", currentTime, ReadyQueue[0].iPID);
                removeProcess(&iReady, 0, ReadyQueue);
            }
            else ReadyQueue[0].iRemain = 0;

            // Kiem tra process dau mang Input

            if (Input[0].iArrival <= currentTime || temp.iRemain > 0)
            {
                while (iRemain > 0 && Input[0].iArrival <= currentTime)
                {
                    // Trong khi process ReadyQueue[0] trong hang doi Ready dang thuc thi,
                    // Them cac process cua mang Input den, vao hang doi Ready va xoa khoi mang Input 
                    printf("\nThem process0: (t = %d): %d\n", currentTime, Input[0].iPID);
                    pushProcess(&iReady, ReadyQueue, Input[0]);
                    removeProcess(&iRemain, 0, Input);
                }

                if(temp.iRemain > 0) {
                    printf("\nThem process0: (t = %d): %d\n", currentTime, temp.iPID);
                    pushProcess(&iReady, ReadyQueue, temp);
                }
                
                printf("\nReady Queue0 (t = %d): ", currentTime);
                printProcess(iReady, ReadyQueue);
            }
            else break;
        }
        // Kiem tra hang doi Ready
        if (iReady)
        {
            ReadyQueue[0].iFinish = currentTime;
            ReadyQueue[0].iTaT = ReadyQueue[0].iFinish - ReadyQueue[0].iArrival;
            ReadyQueue[0].iWaiting = ReadyQueue[0].iTaT - ReadyQueue[0].iBurst;

            // Them process dau hang doi Ready vao hang doi Terminate va xoa khoi hang doi Ready
            pushProcess(&iTerminated, TerminatedArray, ReadyQueue[0]);
            printf("\nKiem tra truoc khi xoa: (t = %d): %d", currentTime, ReadyQueue[0].iPID);
            printProcess(1, ReadyQueue);
            printf("\nXoa process1: (t = %d): %d\n", currentTime, ReadyQueue[0].iPID);
            removeProcess(&iReady, 0, ReadyQueue);
            
            // Thiet lap thong so cua process dau hang doi Ready
            ReadyQueue[0].iStart = TerminatedArray[iTerminated - 1].iFinish;
            ReadyQueue[0].iResponse = ReadyQueue[0].iStart - ReadyQueue[0].iArrival;

            printf("\nReady Queue1 (t = %d): ", currentTime);
            printProcess(iReady, ReadyQueue);
        }
    }

    printf("\n===== SRJF Scheduling =====\n");
    calculateAWT(iTerminated, TerminatedArray);
    calculateATaT(iTerminated, TerminatedArray);

    return 0;
}

