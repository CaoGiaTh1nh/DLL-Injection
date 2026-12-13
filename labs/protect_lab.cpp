#include <Windows.h>
#include <stdio.h>
#include <stdlib.h>

int main(){
    DWORD oldProtect;
    DWORD tempProtect;

    volatile char* address = ( volatile char*)VirtualAlloc(
        NULL,
        4096, 
        MEM_RESERVE | MEM_COMMIT,
        PAGE_READWRITE
    );

    if( address == NULL){
        printf("Error : %lu\n", GetLastError());
        return 1;
    }

    printf("PID : %lu\n", GetCurrentProcessId());
    printf("Address : %p\n", (void*)address);
    printf("Page READWRITE"); 
    system("pause");


    address[0] = 'A';
    printf("data %c\n", address[0]);
    system("pause");

    //change virtual protect
    if(!VirtualProtect(
        (LPVOID)address,
        4096,
        PAGE_READONLY,
        &oldProtect
    )){
        printf("Virtual Protect failed :  %lu\n", GetLastError());
        VirtualFree((LPVOID)address, 0, MEM_RELEASE);
        return 1;
    }
    printf("3. page readonly\n");
    printf("old protection : 0x%lX\n", oldProtect);
    printf("Read data : %c\n", address[0]);
    system("pause");

    //restore
    if(!VirtualProtect(
        (LPVOID)address,
        4096, 
        oldProtect,
        &tempProtect
    )){
        printf("restore failed : %lu\n", GetLastError());
        VirtualFree((LPVOID)address, 0, MEM_RELEASE);
        return 1; 
    }

address[0] = 'B';
   printf("protection restore \n");
   printf("data : %c\n", address[0]);
   system("pause");


   if(!VirtualFree((LPVOID)address, 0 , MEM_RELEASE)){
    printf("Free failed : %lu\n", GetLastError());
    return 1;
   }
   printf("mem release");
   system("pause");

   return 0;

}