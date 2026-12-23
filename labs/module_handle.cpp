#include <Windows.h>
#include <stdio.h>

int main(){
    HMODULE hExe = GetModuleHandleA(NULL);
    HMODULE hKernel = GetModuleHandleA("kernel32.dll");
    HMODULE hNtdll = GetModuleHandleA("ntdll.dll");
    HMODULE hUser = GetModuleHandleA("user32.dll");

    printf("PID     :%lu\n",GetCurrentProcessId());
    printf("EXE     :%p\n",hExe);
    printf("KERNEL  :%p\n",hKernel);
    printf("NTDLL   :%p\n",hNtdll);
    printf("USER    :%p\n",hUser);
    getchar();
    return 0;
}