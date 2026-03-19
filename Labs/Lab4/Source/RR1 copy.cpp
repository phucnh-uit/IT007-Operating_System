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
        if (iReady > 0)
        {
            // delta: thoi gian troi qua cho den khi tien trinh hien tai ket thuc luot
            int delta = (ReadyQueue[0].iRemain > quantum) ? quantum : ReadyQueue[0].iRemain;
            currentTime += delta;
            ReadyQueue[0].iRemain -= delta;

            // Them cac tien trinh moi tu Input
            while (iRemain > 0 && Input[0].iArrival <= currentTime)
            {
                printf("\nAdd Process P%d (t = %d)\n", Input[0].iPID, currentTime);
                pushProcess(&iReady, ReadyQueue, Input[0]);
                removeProcess(&iRemain, 0, Input);
            }

            // Xu ly khi tien trinh da hoan thanh 
            if (ReadyQueue[0].iRemain == 0)
            {
                // Cap nhat tbong tin truoc khi ket thuc
                ReadyQueue[0].iFinish = currentTime;
                ReadyQueue[0].iTaT = ReadyQueue[0].iFinish - ReadyQueue[0].iArrival;
                ReadyQueue[0].iWaiting = ReadyQueue[0].iTaT - ReadyQueue[0].iBurst;

                printf("\nReady Queue (t = %d): ", currentTime);
                printProcess(iReady, ReadyQueue);

                pushProcess(&iTerminated, TerminatedArray, ReadyQueue[0]);
                printf("\nTerminate Process P%d (t = %d)\n", ReadyQueue[0].iPID, currentTime);
                removeProcess(&iReady, 0, ReadyQueue);
            }
            else // Tien trinh con remain time: dua lai vao ReadyQueue
            {
                PCB temp = ReadyQueue[0];
                removeProcess(&iReady, 0, ReadyQueue);
                pushProcess(&iReady, ReadyQueue, temp); 
                printf("\nMove Process P%d to end (t = %d)\n", temp.iPID, currentTime);

                printf("\nReady Queue (t = %d): ", currentTime);
                printProcess(iReady, ReadyQueue);
            }

            // Cap nhat iStart và iResponse cho tien trinh tiep theo
            if (iReady > 0 && ReadyQueue[0].iRemain == ReadyQueue[0].iBurst)
            {
                ReadyQueue[0].iStart = currentTime;
                ReadyQueue[0].iResponse = ReadyQueue[0].iStart - ReadyQueue[0].iArrival;
            }
        }
    }

    printf("\n===== SRJF Scheduling =====\n");
    calculateAWT(iTerminated, TerminatedArray);
    calculateATaT(iTerminated, TerminatedArray);

    return 0;
}

