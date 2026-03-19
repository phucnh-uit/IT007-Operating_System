#include "SyncAlgorithm.h"

int main()
{
    // Nhap so tien trinh
    int iNumberOfProcess;
    printf("Input number of Process: ");
    scanf("%d", &iNumberOfProcess);
    
    PCB Input[iNumberOfProcess];
    PCB ReadyQueue[iNumberOfProcess];
    PCB TerminatedArray[iNumberOfProcess];
    int currentTime = 0;
    int iRemain = iNumberOfProcess, iReady = 0, iTerminated = 0;

    // Nhap PCB cua cac tien trinh va sap xep cac tien trinh theo Arrival time
    inputProcess(iNumberOfProcess, Input);
    quickSort(Input, 0, iNumberOfProcess - 1, SORT_BY_ARRIVAL);

    // Them process dau tien Input[0] vao hang doi Ready va xoa khoi Input
    pushProcess(&iReady, ReadyQueue, Input[0]);
    removeProcess(&iRemain, 0, Input);

    ReadyQueue[0].iStart = ReadyQueue[0].iArrival;
    ReadyQueue[0].iResponse = ReadyQueue[0].iStart - ReadyQueue[0].iArrival;

    while (iTerminated < iNumberOfProcess)
    {
        // Kiem tra mang Input
        while (iRemain > 0)
        {
            // Kiem tra process dau mang Input
            if (Input[0].iArrival <= currentTime + ReadyQueue[0].iRemain)
            {
                // Trong khi process ReadyQueue[0] trong hang doi Ready dang thuc thi,
                // Them cac process cua mang Input den, vao hang doi Ready va xoa khoi mang Input 
                pushProcess(&iReady, ReadyQueue, Input[0]);
                removeProcess(&iRemain, 0, Input);

                int diffArrival = ReadyQueue[iReady - 1].iArrival - currentTime;
                // Thoi gian yeu cau (Burst Time) con lai cua process ReadyQueue[0]
                ReadyQueue[0].iRemain -= diffArrival;
                currentTime += diffArrival;
                
                // Neu thoi gian yeu cau (Burst Time) cua process moi nho hon thoi gian yeu cau con lai cua process ReadyQueue[0]
                if(ReadyQueue[iReady - 1].iBurst < ReadyQueue[0].iRemain){
                    ReadyQueue[iReady - 1].iStart = ReadyQueue[iReady - 1].iArrival;
                    ReadyQueue[iReady - 1].iResponse = ReadyQueue[iReady - 1].iStart - ReadyQueue[iReady - 1].iArrival;
                }

                // Sap xep theo Burst Time
                quickSort(ReadyQueue, 0, iReady - 1, SORT_BY_REMAIN);
            }
            else break;
        }
        
        if(ReadyQueue[0].iRemain > 0) {
            currentTime += ReadyQueue[0].iRemain;
            ReadyQueue[0].iRemain = 0;
        }

        // Kiem tra hang doi Ready
        if (iReady > 0)
        {
            ReadyQueue[0].iFinish = currentTime;
            ReadyQueue[0].iTaT = ReadyQueue[0].iFinish - ReadyQueue[0].iArrival;
            ReadyQueue[0].iWaiting = ReadyQueue[0].iTaT - ReadyQueue[0].iBurst;

            printf("\nReady Queue (t = %d): ", currentTime);
            printProcess(iReady, ReadyQueue);

            // Them process dau hang doi Ready vao hang doi Terminate va xoa khoi hang doi Ready
            pushProcess(&iTerminated, TerminatedArray, ReadyQueue[0]);
            removeProcess(&iReady, 0, ReadyQueue);
            
            if(iReady > 0 && ReadyQueue[0].iRemain == ReadyQueue[0].iBurst) {
                // Thiet lap thong so cua process dau hang doi Ready
                ReadyQueue[0].iStart = TerminatedArray[iTerminated - 1].iFinish;
                ReadyQueue[0].iResponse = ReadyQueue[0].iStart - ReadyQueue[0].iArrival;
            }
        }
    }

    printf("\n===== SRJF Scheduling =====\n");
    quickSort(Input, 0, iNumberOfProcess - 1, SORT_BY_ARRIVAL);
    printProcess(iNumberOfProcess, TerminatedArray);
    calculateAWT(iTerminated, TerminatedArray);
    calculateATaT(iTerminated, TerminatedArray);

    return 0;
}

