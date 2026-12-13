#include <Windows.h>
#include <stdio.h>
#include <stdlib.h>


int main(){
    printf("PID: %lu\n", GetCurrentProcessId());
    printf("1. Before allocation\n");
    system("pause");
    
    LPVOID address = VirtualAlloc(
        NULL,
        5000,
        MEM_RESERVE | MEM_COMMIT,
        PAGE_READWRITE
    );

    if ( address == NULL ){
        printf("Failed  : %lu\n", GetLastError());
        return 1;
    }

    printf("2. Allocation Address : %p\n", address);
    system("pause");

    VirtualFree(address, 0, MEM_RELEASE);
    printf("3. Memory release \n");
    system("pause");
    return 0;
}