#include "SyncAlgorithm.h"

int main()
{
    // Nhap so tien trinh
    int iNumberOfProcess;
    printf("Input number of Process: ");
    scanf("%d", &iNumberOfProcess);
    
    // 
    PCB Input[iNumberOfProcess];            
    PCB ReadyQueue[iNumberOfProcess];       
    PCB TerminatedArray[iNumberOfProcess];  

    int iRemain = iNumberOfProcess, iReady = 0, iTerminated = 0;

    // Nhap PCB cua cac tien trinh va sap xep cac tien trinh theo Arrival time
    inputProcess(iNumberOfProcess, Input);
    quickSort(Input, 0, iNumberOfProcess - 1, SORT_BY_ARRIVAL);
    
    // Them process dau mang Input vao hang doi Ready va xoa khoi Input
    pushProcess(&iReady, ReadyQueue, Input[0]);
    removeProcess(&iRemain, 0, Input);

    ReadyQueue[0].iStart = ReadyQueue[0].iArrival;
    ReadyQueue[0].iFinish = ReadyQueue[0].iStart + ReadyQueue[0].iBurst;
    ReadyQueue[0].iResponse = ReadyQueue[0].iStart - ReadyQueue[0].iArrival;
    ReadyQueue[0].iWaiting = ReadyQueue[0].iResponse;
    ReadyQueue[0].iTaT = ReadyQueue[0].iFinish - ReadyQueue[0].iArrival;

    while (iTerminated < iNumberOfProcess)
    {
        // Ton tai process trong mang Input
        while (iRemain > 0)
        {
            // Trong khi process dau trong hang doi Ready dang thuc thi,
            // Them cac process cua mang Input den, vao hang doi Ready va xoa khoi mang Input 
            if (Input[0].iArrival <= ReadyQueue[0].iFinish)
            {
                pushProcess(&iReady, ReadyQueue, Input[0]);
                removeProcess(&iRemain, 0, Input);
            }
            else break;
        }

        // Ton tai process trong hang doi Ready
        if (iReady > 0)
        {
            printf("\nReady Queue (t = %d): ", ReadyQueue[0].iFinish);
            printProcess(iReady, ReadyQueue);
            
            // Them process dau hang doi Ready vao hang doi Terminated va xoa khoi hang doi Ready
            pushProcess(&iTerminated, TerminatedArray, ReadyQueue[0]);
            removeProcess(&iReady, 0, ReadyQueue);

            // Sap xep cac tien trinh trong hang doi Ready theo Burst Time
            quickSort(ReadyQueue, 0, iReady - 1, SORT_BY_BURST);
            
            // Thiet lap thong so cua process dau hang doi Ready (sau khi sap xep)
            ReadyQueue[0].iStart = TerminatedArray[iTerminated - 1].iFinish;
            ReadyQueue[0].iFinish = ReadyQueue[0].iStart + ReadyQueue[0].iBurst;
            ReadyQueue[0].iResponse = ReadyQueue[0].iStart - ReadyQueue[0].iArrival;
            ReadyQueue[0].iWaiting = ReadyQueue[0].iResponse;
            ReadyQueue[0].iTaT = ReadyQueue[0].iFinish - ReadyQueue[0].iArrival;
        }
    }

    printf("\n===== SJF Scheduling =====\n");    
    // quickSort(TerminatedArray, 0, iTerminated - 1, SORT_BY_PID); 
    // exportGanttChart(iTerminated, TerminatedArray);
    calculateAWT(iTerminated, TerminatedArray);
    calculateATaT(iTerminated, TerminatedArray);

    return 0;
}


