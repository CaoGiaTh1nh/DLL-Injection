<h1 align="center">DLL Injection</h1>

> Dựa trên bài post : https://0x12darkdev.net/technique/?id=1

<details>
<summary><strong>Mục lục</strong></summary>

- **[1) Tổng quan về DLL Injection](#1-tổng-quan-về-dll-injection)**
  - [1.1 DLL](#11-dll)
  - [1.2 DLL Injection](#12-dll-injection)
  - [1.3 Quy trình tổng quan](#13-quy-trình-tổng-quan)
- **[2) Kiến thức nền tảng](#2-kiến-thức-nền-tảng)**
  - [2.1 Process và Thread](#21-process-và-thread)
  - [2.2 Handle và Access Rights](#22-handle-và-access-rights)
  - [2.3 Virtual Address Space](#23-virtual-address-space)
  - [2.4 Remote Memory Management](#24-remote-memory-management)
  - [2.5 DLL Loading](#25-dll-loading)
  - [2.6 Module Management](#26-module-management)
  - [2.7 DllMain](#27-dllmain)
- **[3) Inject](#3-inject)**

</details>

## 1) Tổng quan về DLL Injection

### 1.1 DLL

- **DLL ( Dynamic-Link Library )** là thư viện `liên kết động` chứa *mã thực thi*, dữ liệu và tài nguyên các chương trình có thể sử dụng

- Khi mã trong `DLL` được thực thi, nó sẽ sử dụng không gian địa chỉ của tiến trình gọi và stack của luồng thực thi.

Các DLL thông dụng như :

| DLL | Chức năng chính |
| --- | --- |
| `kernel32.dll` | Tiến trình, luồng, bộ nhớ, tệp |
| `kernelbase.dll` | Triển khai nhiều chức năng Win32 |
| `ntdll.dll` | Native API và các cơ chế cấp thấp |
| `user32.dll` | Giao diện, cửa sổ, thông điệp |
| `gdi32.dll` | Đồ họa |
| `ws2_32.dll` | Lập trình mạng |
| `advapi32.dll` | Bảo mật, registry và dịch vụ hệ thống |

### 1.2 DLL Injection

- DLL Injection là kỹ thuật khiến một DLL được đưa vào và có thể thực thi mã trong không gian địa chỉ của một tiến trình khác.

![alt text](assets/writeup/image.png)

- 3 thành phần chính của kỹ thuật là :
    - Injector/ Source Process : Tiến trình thực hiện injection.
    - Target Process : Tiến trình tiếp nhận DLL.
    - Injected DLL : Thư viện được đưa vào tiến trình.

> DLL không cần phải thực thi trên một tiến trình mới. Mã của DLL có thể thực thi trên chính process tiếp nhận nó.

### 1.3 Quy trình tổng quan

- `Get PID`  : Liệt kê các process để tìm PID target process
- `Open Process` : Truy cập vào target process bằng ***OpenProcess*** .
- `Allocate Memory` : Cấp phát bộ nhớ với ***VirtualAllocEx***
- `Write Path` : Đưa đường dẫn đến DLL bằng ***WriteProcessMemory***
- `Resolve LoadLibraryA` : Lấy địa chỉ của **LoadLibraryA** từ *kernel32.dll*
- `Create Thread` : Tạo tiến trình khác trên process hiện tại thông qua **CreateRemoteThread** với *LoadLibraryA*
- `Wait and Clean Up` : Đồng bộ quá trình thực thi rồi clean tài nguyên

---

## 2) Kiến thức nền tảng

### 2.1 Process và Thread

- `Process` tức là tiến trình, tạo ra để thực thi chương trình và quản lý tài nguyên phục vụ cho quá trình thực thi đó
- Một **Process** trong Windows sẽ bao gồm :
    - **Process ID ( PID)** : Số định danh tiến trình
    - **Virtual Address Space** : Không gian địa chỉ ảo
    - **Handle Table** : Bảng quản lý các Handle
    - **Access Token** : Chứa các thông tin về danh tính và quyền hạn
    - **Modules** : Các EXE và DLL được nạp vào thực thi
    - **Threads** : Các luồng thực thi

- `Thread` là luồng, nó là đơn vị nhỏ nhất trong process để thực thi một công việc cụ thể.

- Các **Thread** trên cùng một *Process* chia sẻ không gian địa chỉ và tài nguyên của *Process* đó, nhưng mỗi **Thread** có stack và thanh ghi trạng thái riêng

![alt text](assets/writeup/image-1.png)

**So sánh Process và Thread**

| Đặc điểm | Process | Thread |
| --- | --- | --- |
| Định danh | PID | TID |
| Vai trò | Quản lý tài nguyên | Thực thi mã lệnh |
| Address space | Riêng biệt | Chia sẻ trong process |
| Stack | Chứa các stack của Thread | Riêng biệt từng stack của mỗi Thread |
| Register | Không có | Có riêng trong trường Thread |

> **&rarr; DLL chứa mã lệnh và dữ liệu, Process cung cấp môi trường thực thi, Thread là thành phần trực tiếp thực thi lệnh đó**

- Windows cung cấp 2 API để làm việc lấy PID và TID trong Process và Thread.
    - GetCurrentProcessId: Trả về PID của Process hiện tại.
    - GetCurrentThreadId: Trả về TID của Thread hiện tại

#### Experiment 1

> **Code** · [`PID_TID.cpp`](https://github.com/CaoGiaTh1nh/DLL-Injection/blob/main/labs/PID_TID.cpp)

![alt text](assets/writeup/image-2.png)

![alt text](assets/writeup/image-3.png)

Mỗi lần chạy chương trình sẽ cho PID và TID khác nhau.

#### Experiment 2 — Multiple Threads

> **Code** · [`multi_threads.cpp`](https://github.com/CaoGiaTh1nh/DLL-Injection/blob/main/labs/multi_threads.cpp)

- Các Thread trên cùng 1 Process chia sẻ không gian địa chỉ và tài nguyên của Process đó, nhưng mỗi Thread có thanh ghi trạng thái riêng

![alt text](assets/writeup/image-4.png)

### 2.2 Handle và Access Rights

#### Sơ lược

**Handle**

- `Handle` là một giá trị tham chiếu đến một *Object* do hệ điều hành quản lý.
- Thay vì cho phép chương trình tự do truy cập vào **Kernel Object**, Windows cung cấp *Handle* để chương trình tương tác với chúng thông qua Windows API ( [Các Object được tham chiếu thông dụng như sau ](https://learn.microsoft.com/en-us/windows/win32/sysinfo/object-categories?source=recommendations) ) và quản lý các thông tin tham chiếu đó thông qua `Handle Table`

![alt text](assets/writeup/image-7.png)

![alt text](assets/writeup/image-6.png)

- Một Kernel Object có thể được tham chiếu bởi nhiều Handle
- Handle thông thường có ý nghĩa trong phạm vi Process đang có nó

![alt text](assets/writeup/image-5.png)

**Access Rights**

- `Access Rights` là các quyền xác định những thao tác mà chương trình được phép thực hiện trên một Object thông qua Handle
- Hai `Handle` cùng tham chiếu đến một Object nhưng vẫn có thể được cấp quyền truy cập khác nhau.

**Pseudo Handle**

- `Pseudo Handle` là giá trị đặc biệt được Windows hiểu là tham chiếu đến đối tượng hiện tại, VD như Process, Thread đang thực thi

| Đặc điểm | Handle | Pseudo Handle |
| --- | --- | --- |
| Giá trị | Được hệ thống cấp | Giá trị đặc biệt |
| Handle Table | Có mục tương đương | Không cần mục tương đương |
| Object | Đối tượng được tham chiếu cụ thể | Được xác định theo ngữ cảnh |
| Quyền truy cập | Theo quyền được truy cập | Theo ngữ nghĩa API |
| `CloseHandle()` | Cần gọi khi không còn sử dụng | Không cần |

#### OpenProcess(), CloseHandle()

- `OpenProcess()` dùng để mở một process đang tồn tại và lấy Handle tham chiếu đến Process Object tương ứng
- `OpenProcess()` không tạo process mới, nó tạo một handle tham chiếu đến process object đang tồn tại

```cpp
HANDLE OpenProcess(
    DWORD DwDesiredAccess,//Quyền truy cập được yêu cầu.
    BOOL InheritHandle    // Cho phép process con kế thừa handle hay không
    DWORD ProcessId       // PID của process cần mở
)
```

[Bảng giá trị quyền truy cập của DwDesiredAccess](https://learn.microsoft.com/en-us/windows/win32/procthread/process-security-and-access-rights)

- `CloseHandle()` để đóng Handle hợp lệ mà không cần xài nữa.

#### Experiment 1

> **Code** · [`handle_test.cpp`](https://github.com/CaoGiaTh1nh/DLL-Injection/blob/main/labs/handle_test.cpp)

- `GetCurrentProcess` và `GetCurrentThread` trả về **Pseudo Handle** , 2 giá trị đặc biệt và thường cố định là `-1` và `-2`

![alt text](assets/writeup/image-8.png)

- `CreateEventW` là 1 hàm dùng để tạo **Event Object** với chức năng **đồng bộ**
- Khi chạy `CreateEventW()`, **Windows** tạo hoặc mở Event Object nó sẽ thêm *entry* vào **Handle Table** của Process, sau đó sẽ trả về giá trị `HANDLE` để chương trình sử dụng

- Giá trị Handle phụ thuộc vào :
    - Trạng thái hiện tại của Handle Table
    - Các Handle đã được tạo trước đó
    - Handle đã bị đóng
    - Cách Windows cấp phát entry ở lần chạy đó

> &rarr; Nên không có gì đảm bảo lần nào cấp cũng ra 1 giá trị giống

![alt text](assets/writeup/image-10.png)

![alt text](assets/writeup/image-9.png)

#### Experiment 2 — Handle

> **Code** · [`process_handle.cpp`](https://github.com/CaoGiaTh1nh/DLL-Injection/blob/main/labs/process_handle.cpp)

![alt text](assets/writeup/image-22.png)

- Mỗi lần gọi `OpenProcess()` thành công, Windows tạo một Handle mới
- Hai Handle cùng tham chiếu đến một process với 2 quyền truy cập khác nhau

```cpp
PROCESS_QUERY_INFORMATION          // 0x0400
PROCESS_QUERY_LIMITED_INFORMATION  // 0x1000
```

![alt text](assets/writeup/image-23.png)

- Sau khi CloseHandle() thì cũng biến mất khỏi Handle Table

> &rarr; Handle không chỉ là một giá trị tham chiếu đến Kernel Object, mà mỗi Handle còn gắn với một Access Mask riêng tương ứng với quyền trên đối tượng đó.

### 2.3 Virtual Address Space

#### Khái niệm

- `Virtual Address Space` là tập hợp các địa chỉ bộ nhớ ảo mà một **Process** có thể sử dụng trong quá trình thực thi
- Khi một **Process** được tạo ra, *Windows* cấp cho process đó một không gian địa chỉ ảo riêng biệt. Nhờ đó process có thể hoạt động như sở hữu một địa chỉ riêng biệt, mặc dù vẫn dùng chung một bộ nhớ vật lý của máy
- `VAS` của một process bao gồm nhiều vùng nhớ khác nhau. Mỗi vùng sẽ có từng chức vụ riêng

| Memory Region | Chức vụ |
| --- | --- |
| Code Segment | Chứa các mã lệnh thực thi |
| Data Segment | Chứa các biến global, static |
| Heap | Chứa dữ liệu cấp phát động chưa thực thi |
| Stack | Lưu biến cục bộ và địa chỉ return |
| DLL Modules | Chứa các thư viện DLL được ánh xạ vào process |
| Mapped Memory | Chứa các vùng nhớ được ánh xạ |
| Free/Reserved | Các vùng địa chỉ còn trống hoặc dành trước |

- Mỗi Process đều có một địa chỉ ảo riêng, có thể process A và B đều bắt đầu với địa chỉ ảo là 0x1000. Nhưng thực tế CPU có cơ chế chuyển đổi VAS thành Physical Address khi truy cập bộ nhớ được ánh xạ.
- Các Process sẽ không va chạm bộ nhớ với nhau

#### Struct

- `VirtualAlloc` [nguồn](https://learn.microsoft.com/en-us/windows/win32/api/memoryapi/nf-memoryapi-virtualalloc)

```cpp
LPVOID VirtualAlloc(
    LPVOID lpAddress,         // Ở đâu
    SIZE_T dwSize,           // Bao nhiêu
    DWORD flAllocationType,  // Cấp phát kiểu gì
    DWORD flProtect          // Quyền truy cập là gì
)
```

- `lpAddress` :
    - Truyền `NULL` = Nhờ Windows tự chọn chỗ phù hợp
    - Truyền địa chỉ cụ thể = Tự quản lý hoặc kích hoạt vùng nhớ đã chuẩn bị từ trước

- `flAllocationType`:
    - `MEM_RESERVE` : Giữ chỗ trước một dải địa chỉ ảo để không bị chiếm, chưa tốn RAM, chưa thể ghi dữ liệu vào đây
    - `MEM_COMMIT` : Cấp phát thật, gắn bộ nhớ vật lý vào vùng đã chọn
    - `MEM_RESERVE | MEM_COMMIT` : vừa đặt chỗ, vừa cấp phát ngay

- `flProtect`:
    - `PAGE_READWRITE` : Cho phép đọc và ghi dữ liệu
    - `PAGE_READONLY` : Chỉ được đọc
    - `PAGE_EXECUTE_READWRITE` : Đọc ghi và thực thi
    - `PAGE_NOACCESS` : Cấm mọi thao tác

#### Experiment 1

> **VMMap** · `Notepad.exe` · `ntdll.dll`

- Khi mở rộng một dll, ở đây ví dụ là ntdll.dll trong executable image thấy : `.text .rdata .data .pdata .rsrc .reloc`. Mỗi section đảm nhiệm một chức năng riêng với **QUYỀN TƯƠNG ỨNG**

![alt text](assets/writeup/image-11.png)

#### Experiment 2 — Memory Allocation

> **Code** · [`memory_lab.cpp`](https://github.com/CaoGiaTh1nh/DLL-Injection/blob/main/labs/memory_lab.cpp)

- Khi một chương trình yêu cầu Windows cấp bộ nhớ, điều gì xảy ra bên trong VAS của process

![alt text](assets/writeup/image-12.png)

- Sau khi cấp phát, vì xin 5000 bytes, nên sang page 2, chương trình cấp cho 8KB
- Vùng nhớ mới được phân loại là Private Data
- Quyền được cấp tương ứng với Memory Protection

![alt text](assets/writeup/image-14.png)

![alt text](assets/writeup/image-13.png)

- Khi `VirtualFree()` với tham số RELEASE , private data đó sẽ biến mất

#### Experiment 3 — Virtual Protect

> **Code** · [`protect_lab.cpp`](https://github.com/CaoGiaTh1nh/DLL-Injection/blob/main/labs/protect_lab.cpp)

```cpp
BOOL VirtualProtect(
    LPVOID lpAddress,           / Địa chỉ cần thay đổi quyền
    SIZE_T dwSize,              / Kích thước vùng
    DWORD  flNewProtect,        / Quyền mới
    PDWORD lpflOldProtect       / Con trỏ nhận giá trị quyền truy cập cũ
);
```

trả về 0 nếu thất bại, !=0 nếu thành công

[danh sách quyền truy cập](https://learn.microsoft.com/en-us/windows/win32/Memory/memory-protection-constants)

- Thực hành với script ở `protect_lab.cpp`

![alt text](assets/writeup/image-15.png)

![alt text](assets/writeup/image-17.png)

> &rarr; Vùng nhớ vừa cấp, có chức năng R-W

![alt text](assets/writeup/image-16.png)

> &rarr; Ghi vào vùng nhớ `0x41` sau đó chuyển quyền về **PAGE_READONLY**, cả IDA và VMMap đều bắt được, đồng thời thì đẩy giá trị `oldProtect` thành [0x4 PAGE_READWRITE](https://learn.microsoft.com/en-us/windows/win32/Memory/memory-protection-constants#:~:text=an%20access%20violation.-,PAGE_READWRITE,0x04,-Enables%20read%2Donly)

![alt text](assets/writeup/image-18.png)

![alt text](assets/writeup/image-19.png)

> &rarr; Giá trị temp được lưu lại sang địa chỉ khác là 0x2 tương ứng với PAGE_READONLY, đồng thời restore lại quyền

![alt text](assets/writeup/image-20.png)

> &rarr; Free xong thì vùng alloc đó bị xóa, cũng không truy cập vào lại v3 trên IDA được

![alt text](assets/writeup/image-21.png)

### 2.4 Remote Memory Management

> Nếu mỗi Process có Virtual Address Space riêng, thì làm sao Process A có thể truy vấn và thay đổi bộ nhớ thuộc Process B

- **Remote Memory Management** giúp Process A sử dụng một *process handle* hợp lệ để yêu cầu Windows thao tác tới Virtual Address Space B
    - Cấp phát và giải phóng bộ nhớ
    - Truy vấn trạng thái, thuộc tính của vùng nhớ
    - Thay đổi quyền bảo vệ
    - Đọc và ghi dữ liệu

| Local API | Remote API | Mục đích |
| --- | --- | --- |
| `VirtualAlloc()` | `VirtualAllocEx()` | Cấp phát bộ nhớ |
| `VirtualFree()` | `VirtualFreeEx()` | Giải phóng bộ nhớ |
| `VirtualProtect()` | `VirtualProtectEx()` | Thay đổi mem protect |
| `VirtualQuery()` | `VirtualQueryEx()` | Truy vấn thông tin vùng nhớ |
| — | `ReadProcessMemory()` | Đọc dữ liệu Process khác |
| — | `WriteProcessMemory()` | Ghi dữ liệu vào Process khác |

- Điểm khác biệt của các hàm API `Ex` là sẽ có thêm `[in]  HANDLE  hProcess` để chỉ định HANDLE tiến trình đích

```cpp
LPVOID VirtualAlloc(
    NULL,
    4096,
    MEM_COMMIT | MEM_RESERVE,
    PAGE_READWRITE
)

====/====
LPVOID VirtualAllocEx(
    hProcess,       // Handle đại diện cho process được thao tác
    NULL,           // Windows tự chọn địa chỉ phù hợp
    4096,           // size
    MEM_COMMIT | MEM_RESERVE,   
    PAGE_READWRITE      // protect
)
```

#### Experiment

> **Code** · [`target.cpp`](https://github.com/CaoGiaTh1nh/DLL-Injection/blob/main/labs/target.cpp) · [`observer.cpp`](https://github.com/CaoGiaTh1nh/DLL-Injection/blob/main/labs/observer.cpp)

![alt text](assets/writeup/image-24.png)

- `observer.exe` sử dụng **VirtualQueryEx()** để truy vấn thông tin vùng nhớ thuộc `target.exe`

```cpp
target.exe :

    LPVOID addr = VirtualAlloc(
        NULL,   
        size,   // 4096
        MEM_RESERVE | MEM_COMMIT, // 0x1000
        PAGE_READWRITE //0x4
    );
```

```text
Truy vấn được :

BaseAddress : 000001b9ae5e0000
RegionSize : 4096
State : 0x1000
Protect : 0x4
Type : 0x20000
```

### 2.5 DLL Loading

| API | Chức năng |
| --- | --- |
| `LoadLibraryW()` | Nạp DLL vào process hiện tại |
| `LoadLibraryExW()` | Như trên nhưng có thêm tùy chọn |
| `GetModuleHandleW()` | Lấy handle của module được nạp |
| `GetProcAddress()` | Lấy địa chỉ module được nạp |
| `GetModuleFileNameW()` | Lấy đường dẫn của module |
| `FreeLibrary` | Giải phóng |

#### Experiment

> **Code** · [`loading.cpp`](https://github.com/CaoGiaTh1nh/DLL-Injection/blob/main/labs/loading.cpp)

- Chỉ đơn giản là Load thư viện DLL vào thôi, nhưng resolve, nạp chay tí cho đỡ đáng nghi

```cpp
#include <stdio.h>
#include <windows.h>

int main(){
    HMODULE hModule = LoadLibraryExA(
        "user32.dll",
        nullptr,
        LOAD_LIBRARY_SEARCH_SYSTEM32
    );

    if(hModule == nullptr){
        printf("load fail\n");
        return 1;
    }
    
    printf("dll load at : %p\n",hModule);

    FARPROC func = GetProcAddress(
        hModule,
        "MessageBoxA"
    );

    printf("MessageBoxA at : %p\n", func);
    getchar();
    
    if(func== nullptr){
        FreeLibrary(hModule);
        return 1;
    }

    using MessageBoxCustom = int(WINAPI*)(
        HWND, LPCSTR  ,LPCSTR  ,UINT   
    );

    auto custom = (MessageBoxCustom)(func);

    custom(
        NULL,
        "Hello",
        "BimBimBamBam",
        MB_OK
    );
    FreeLibrary(hModule);
    return 0;
}
```

![alt text](assets/writeup/image-25.png)

- Duyệt tìm `user32.dll` trong *SYSTEM32* và nạp

![alt text](assets/writeup/image-26.png)

- Nạp lệnh API

![alt text](assets/writeup/image-27.png)

![alt text](assets/writeup/image-28.png)

![alt text](assets/writeup/image-29.png)

### 2.6 Module Management

#### GetModuleHandle

> **Code** · [`module_handle.cpp`](https://github.com/CaoGiaTh1nh/DLL-Injection/blob/main/labs/module_handle.cpp)

- `GetModuleHandle` là Windows API dùng để lấy handle của một module(.exe, .dll) đã load vào không gian địa chỉ của process

```cpp
HMODULE GetModuleHandleA(
    LPSTR lpModuleName // tên module cần tìm, NULL = process hiện tại
)
```

![alt text](assets/writeup/image-30.png)

### 2.7 DllMain

```cpp
BOOL WINAPI DllMain(
    HINSTANCE hintstDLL, // Base address của DLL
    DWORD fwReason,     // Lý do Windows gọi DllMain
    LPVOID lpvReserved // Thông tin bổ sung
)
{
    // xử lý dựa trên lý do DllMain được gọi
    switch(fdwReason){
        case DLL_PROCESS_ATTACH:
            // load DLL vào process
            // khởi tạo tài nguyên chung của DLL
            // return FALSE nếu khởi tạo thất bại

            break;
        

        case DLL_THREAD_ATTACH:
            // Một thread mới được tạo
            // Khởi tạo tài nguyên riêng cho thread

            break;

        case DLL_THREAD_DETACH:
            // Một thread kết thúc bình thường
            // Giải phóng tài nguyên riêng của thread

        case DLL_PROCESS_DETACH:
            // DLL bị unload khỏi process
            if(lpvReserved != nullptr){
                // process đang kết thúc
                // Bỏ qua cleanup bộ nhớ

                break;
            }
            // DLL bị giải phóng hoặc load thất bại
            // Giải phóng tài nguyên đã khởi tạo

            break;
    }
    // Báo khởi tạo thành công khi PROCESS_ATTACH
    return TRUE;
}
```

<https://learn.microsoft.com/en-us/windows/win32/dlls/dllmain>

#### Experiment

> **Code** · [`main.cpp`](https://github.com/CaoGiaTh1nh/DLL-Injection/blob/main/labs/main.cpp) · [`mylib.cpp`](https://github.com/CaoGiaTh1nh/DLL-Injection/blob/main/labs/mylib.cpp)

Giả sử mình nạp `mylib.dll` và gọi `GetNumber()` thành công thì kết quả mong đợi là `Number :100`. Nhưng nhìn vào `mylib.cpp` thì thấy `number` ban đầu bằng `0`, còn `GetNumber()` chỉ có mỗi dòng `return number;`. Vậy số `100` ở đâu ra?

Quay lại `DllMain` một tí. Ở `DLL_PROCESS_ATTACH` có dòng `number = 100;`. Tới lúc `main.cpp` gọi `GetNumber()` thì giá trị của `number` đã thay đổi rồi.

---

## 3) Inject

Ở lab trước, chương trình mình viết trong `main.cpp` tự nạp `mylib.dll`. Giờ quay lại 3 thành phần ở mục 1.2, mình có 2 file trong thư mục `labs/`.

| Thành phần | File | Vai trò |
| --- | --- | --- |
| Injector | `injector.cpp` | Mã nguồn của chương trình thực hiện demo |
| Injected DLL | `payload.cpp` | Mã nguồn của thư viện `payload.dll` |

Vậy còn **Target Process**? Đây cũng là câu hỏi mình muốn trả lời qua demo này. **Process nào đã nạp `payload.dll`?**

### Quan sát trước và sau demo

Mình đối chiếu tên process, PID và danh sách module ở hai thời điểm. Lấy ví dụ ở mục 2.3, VMMap hiển thị cả tên `Notepad.exe` và PID `32004`. Nếu có hai process cùng tên thì nhìn thêm PID là biết mình đang xem process nào.

<!-- Chèn hai ảnh của cùng một process và ghi nhận xét theo kết quả thực tế.
![Danh sách module trước demo](assets/writeup/before.png)

![Danh sách module sau demo](assets/writeup/after.png)
-->
