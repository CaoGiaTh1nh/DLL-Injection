#include <windows.h>
#include <stdio.h>
int main(int argc, char *argv[]){
    if(argc != 3){
        printf("Usage : PID <full_path_to_dll>\n");
        return 1;
    }

    DWORD pid =atoi (argv[1]);
    const char *dllPath = argv[2];


    //1 Mở tiến trình đích
    HANDLE hProcess = OpenProcess(
        PROCESS_ALL_ACCESS,
        FALSE,
        pid
    );

    if(hProcess == NULL){
        printf("OpenProcess failed  :%lu\n", GetLastError());
        return 1; 
    }

    //2 Cấp bộ nhớ trong tiến trình địch để chứa đường dẫn DLL
    SIZE_T dllPathSize = strlen(dllPath)+1;
    LPVOID remoteBuffer = VirtualAllocEx(
        hProcess,
        NULL,
        dllPathSize,
        MEM_RESERVE | MEM_COMMIT,
        PAGE_READWRITE
    );
    if(remoteBuffer == NULL){
        printf("VirtualAllocEx failed : %lu\n", GetLastError());
        CloseHandle(hProcess);
        return 1;
    }

    //3 Ghi đường dẫn DLL vào nơi vừa cấp phát 
    if(!WriteProcessMemory(
        hProcess, 
        remoteBuffer,
        dllPath, 
        dllPathSize,
        NULL
    )){
        printf("WriteProcessMemory failed : %lu\n",GetLastError());
        return 1;
    }

    //4 Lấy địa chỉ của LoadLibraryA với tham số là đường dẫn DLL
    FARPROC loadLibraryAddr = GetProcAddress(GetModuleHandleA("kernel32.dll"), "LoadLibraryA");
    if(loadLibraryAddr == NULL){
        printf("LoadLibraryA failed : %lu\n", GetLastError());
        VirtualFreeEx(hProcess, remoteBuffer, 0, MEM_RELEASE);
        CloseHandle(hProcess);
        return 1;
    }

    //5 Tạo luồng từ xa thực thi loadlibA với tham số đường dẫn DLL
    HANDLE hThread = CreateRemoteThread(hProcess,
        NULL,
        0,
        (LPTHREAD_START_ROUTINE) loadLibraryAddr,
        remoteBuffer, 
        0,
        NULL
    );
    if(hThread == NULL){
        printf("CreateRemoteThread failed : %lu\n", GetLastError);
        VirtualFreeEx(hProcess, remoteBuffer, 0, MEM_RELEASE);
        CloseHandle(hProcess);
        return 1;
    }
    printf("[ !!! ]DLL Injection successful\n");

    WaitForSingleObject(hThread, INFINITE);//chờ luồng thực thi xong
    VirtualFreeEx(hProcess, remoteBuffer, 0 , MEM_RELEASE);
    CloseHandle(hProcess);
    CloseHandle(hThread);

    return 0;

}