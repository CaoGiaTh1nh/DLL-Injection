#include <windows.h>
#include <stdio.h>

int main(){
    SIZE_T size = 4096;
    LPVOID addr = VirtualAlloc(
        NULL,
        size,
        MEM_RESERVE | MEM_COMMIT,
        PAGE_READWRITE
    );

    if(addr == NULL){
        printf("failed : %lu\n", GetLastError());
        return 1 ;
    }

    printf("PID : %lu\n", GetCurrentProcessId());
    printf("Address : %p\n", addr);
    
    getchar();

    VirtualFree(
        addr,
        0,
        MEM_RELEASE
    );
    return 0;
}