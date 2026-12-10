#include <windows.h>
#include <stdio.h>

int main(){
    DWORD pid = GetCurrentProcessId();
    DWORD tid = GetCurrentThreadId();

    printf("+    PID : %lu\n", pid);
    printf("+    TID : %lu\n", tid);
    getchar();
    return 0;
}