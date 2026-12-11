#include <windows.h>
#include <stdio.h> 

int main(){
    HANDLE hProcess = GetCurrentProcess();
    HANDLE hThread = GetCurrentThread();

    HANDLE hEvent = CreateEventW(NULL, TRUE, FALSE, L"HandleTableLab");
    if ( hEvent == NULL){
        printf("Error %lu\n", GetLastError());
        return 1;
    }



    printf("PID : %lu\n", GetCurrentProcessId());
    printf("TID : %lu\n", GetCurrentThreadId());

    printf("Process Handle  %p\n",hProcess);
    printf("Thread Handle  %p\n",hThread);

    printf("Event Handle  %p\n", hEvent);

    getchar();

    CloseHandle(hEvent);
    printf("Close handle");
    getchar();
    return 0;

}