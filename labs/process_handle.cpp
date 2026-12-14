#include <Windows.h>
#include <stdio.h>


int main(){
    DWORD pid = GetCurrentProcessId();
    printf("PID : %lu\n", pid);

    //pseudo handle
    HANDLE hPseudo = GetCurrentProcess();
    printf("\n Pseudo Handle : %p\n", hPseudo);

    getchar();

    //handle 1

    HANDLE hProcess1 = OpenProcess(
        PROCESS_QUERY_INFORMATION,
        FALSE,
        pid
    );

    if(hProcess1 == NULL){
        printf("errror 1 : %lu\n",GetLastError() );
        return 1;
    }

    printf("hProcess1 = %p", hProcess1);

    getchar();
    //handle 2

    HANDLE hProcess2 = OpenProcess(
        PROCESS_QUERY_LIMITED_INFORMATION,
        FALSE,
        pid
    );

    if(hProcess2 == NULL){
        printf("errror 2 = %lu\n", GetLastError());
        return 1;
    }

    printf("hProcess2 = %p\n", hProcess2);
    getchar();

    CloseHandle(hProcess1);
    printf("close handle 1");
    getchar();

    CloseHandle(hProcess2);
    printf("close handle 2 ");

    getchar();
    printf("runnnnnnnnnnnn");
    return 0;    



}
