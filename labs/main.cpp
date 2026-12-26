#include <windows.h>
#include <stdio.h>

int main(){
    printf("PID : %lu\n", GetCurrentProcessId());
    getchar();
    HMODULE hModule = LoadLibraryA(".\\mylib.dll");

    if(hModule == nullptr){
        printf("load failed : %lu\n", GetLastError());
        return 1;
    }
    printf("DLL Base Address : %p\n", (void*)hModule);
    FARPROC func =  GetProcAddress(
        hModule,
        "GetNumber"
    );

    using GetNumberFunc =  int(*)();
    auto GetNumber = (GetNumberFunc)func;
 
    printf("Number :%d\n", GetNumber());
    getchar();

    FreeLibrary(hModule);
    printf("ok\n");
    getchar();

    return 0;
}