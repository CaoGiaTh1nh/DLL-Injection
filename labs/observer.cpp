#include<Windows.h>
#include<stdio.h>
#include<stdlib.h>
#include<stdint.h>

int main(int argc, char *argv[]){
    if(argc != 3){
        printf("obeserver.exe pid address");
        return 1;
    }
    DWORD pid = (DWORD)strtoull(argv[1], NULL, 10);
    uintptr_t addr =(uintptr_t)strtoull(argv[2],NULL,16);
    
    HANDLE hProcess = OpenProcess(
        PROCESS_QUERY_INFORMATION,
        FALSE,
        pid
    );

    if(hProcess == NULL){
        printf("open failed : %lu", GetLastError());
        return 1;
    }

    MEMORY_BASIC_INFORMATION mbi = {0};
    SIZE_T result = VirtualQueryEx(
        hProcess,
        (LPCVOID)addr,
        &mbi,
        sizeof(mbi)
    );

    if(result == 0){
        printf("query failed : %lu\n", GetLastError());
        CloseHandle(hProcess);
        return 1;
    }

    printf("BaseAddress : %p\n", mbi.BaseAddress);
    printf("RegionSize : %zu\n", mbi.RegionSize);
    printf("State : 0x%lX\n", mbi.State);
    printf("Protect : 0x%lX\n", mbi.Protect);
    printf("Type : 0x%lX\n", mbi.Type);

    CloseHandle(hProcess);
    return 0;

}