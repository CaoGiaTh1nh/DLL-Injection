#include <thread>
#include <iostream>
#include <windows.h>
#include <mutex>

using namespace std; 

int globalVar = 100;
mutex mtx;

void showInfo(){
    int localVar = 200;
    lock_guard<mutex> lock(mtx);
    printf("PID   : %lu\n", GetCurrentProcessId());
    printf("TID   : %lu\n", GetCurrentThreadId());
    printf("Global: %p\n",  (void*)&globalVar);
    printf("Local : %p\n",  (void*)&localVar);
    printf("-----------------------\n");
}

int main(){
    thread t1(showInfo);
    thread t2(showInfo);
    showInfo();

    t1.join();
    t2.join();

    getchar();
    return 0;
}
