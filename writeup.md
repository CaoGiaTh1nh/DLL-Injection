<h1 align="center">DLL Injection</h1>

> Dựa trên bài post : https://0x12darkdev.net/technique/?id=1

# 1) Tổng quan về DLL Injection
## 1.1 DLL
- **DLL ( Dynamic-Link Library )** là thư viện `liên kết động` chứa *mã thực thi*, dữ liệu và tài nguyên các chương trình có thể sử dụng

- Khi mã trong `DLL` được thực thi, nó sẽ sử dụng không gian địa chỉ của tiến trình gọi và stack của luồng thực thi.

Các DLL thông dụng như :

| DLL | Chức năng chính |
| :--- | :--- |
| kernel32.dll | Tiến trình, luồng, bộ nhớ, tệp |
| kernelbase.dll | Triển khai nhiều chức năng Win32 |
| ntdll.dll | Native API và các cơ chế cấp thấp |
| user32.dll | Giao diện, cửa sổ, thông điệp |
| gdi32.dll | Đồ họa |
| ws2_32.dll | Lập trình mạng |
| advapi32.dll | Bảo mật, registry và dịch vụ hệ thống |

## 1.2 DLL Injection
- DLL Injection là kỹ thuật khiến một DLL được đưa vào và có thể thực thi mã trong không gian địa chỉ của một tiến trình khác.

![alt text](assets/writeup/image.png)

- 3 thành phần chính của kĩ thuật là :  
    - Injector/ Source Process : Tiến trình thực hiện injection.
    - Target Process : Tiến trình tiếp nhận DLL.
    - Injected DLL : Thư viện được đưa vào tiến trình.
> DLL không cần phải thực thi trên một tiến trình mới. Mã của DLL có thể thực thi trên chính process tiếp nhận nó.

## 1.3 Quy trình tổng quan 
- `Get PID`  : Liệt kê các process để tìm PID target process
- `Open Process` : Truy cập vào target process bằng ***OpenProcess*** .
- `Allocate Memory` : Cấp phát bộ nhớ với ***VirtualAllocEx***
- `Write Path` : Đưa đường dẫn đến DLL bằng ***WriteProcessMemory***
- `Resolve LoadLibraryA` : Lấy địa chỉ của **LoadLibraryA** từ *kernel32.dll*
- `Create Thread` : Tạo tiến trình khác trên process hiện tại thông qua **CreateRemoteThread** với *LoadLibraryA*
- `Wait and Clean Up` : Đồng bộ quá trình thực thi rồi clean tài nguyên


----

# 2) Kiến thức nền tảng
## 2.1 Process và Thread

- `Process` tức là tiến trình, tạo ra để thực thi chương trình và quản lý tài nguyên phục vụ cho quá trình thực thi đó
- Một **Process** trong Windows sẽ bao gồm :
    + **Process ID ( PID)** : Số định danh tiến trình
    + **Virtual Address Space** : Không gian địa chỉ ảo
    + **Handle Table** : Bảng quản lý các Handle
    + **Access Token** : Chứa các thông tin về danh tính và quyền hạn
    + **Modules** : Các EXE và DLL được nạp vào thực thi
    + **Threads** : Các luồng thực thi

- `Thread` là luồng, nó là đơn vị nhỏ nhất trong process để thực thi một công việc cụ thể.

- Các **Thread** trên cùng một *Process* chia sẻ không gian địa chỉ và tài nguyên của *Process* đó, nhưng mỗi **Thread** có stack và thanh ghi trạng thái riêng
![alt text](assets/writeup/image-1.png)



`So sánh Process và Thread`

| Đặc điểm | Process | Thread |
| --- | --- | --- |
| Định danh | PID | TID |
| Vai trò | Quản lí tài nguyên | Thực thi mã lệnh |
| Address space | Riêng biệt | Chia sẻ trong process |
| Stack | Chứa các stack của Thread | Riêng biệt từng stack của mỗi Thread |
| Register | Không có | Có riêng trong trường Thread |

**&rarr;DLL chứa mã lệnh và dữ liệu, Process cung cấp môi trường thực thi, Thread là thành phần trực tiếp thực thi lệnh đó** 


- Window cung cấp 2 API để làm việc lấy PID và TID trong Process và Thread.
    + GetCurrentProcessId: Trả về PID của Process hiện tại.
    + GetCurrentThreadId: Trả về TID của Thread hiện tại

### Experiment
![alt text](assets/writeup/image-2.png)

![alt text](assets/writeup/image-3.png)
Mỗi lần chạy chương trình sẽ cho PID và TID khác nhau.

### Experiment 2 : Multiple Threads
- Các Thread trên cùng 1 Process chia sẻ không gian địa chỉ và tài nguyên của Process đó, nhưng mỗi Thread có thanh ghi trạng thái riêng

![alt text](assets/writeup/image-4.png)


## 2.2 Handle và Access Rights

**Handle** 
- `Handle` là một giá trị tham chiếu đến một *Object* do hệ điều hành quản lý.
- Thay vì cho phép chương trình tự do truy cập vào **Kernel Object**, Windows cung cấp *Handle* để chương trình tương tác với chúng thông qua Windows API ( [Các Object được  tham chiếu thông dụng như sau ](https://learn.microsoft.com/en-us/windows/win32/sysinfo/object-categories?source=recommendations) ) và quản lý các thông tin tham chiếu đó thông qua `Handle Table`
![alt text](assets/writeup/image-7.png)
![alt text](assets/writeup/image-6.png)
- Một Kernel Object có thể được tham chiếu bởi nhiều Handle
- Handle thông thường có ý nghĩa trong phạm vi Process đang có nó

![alt text](assets/writeup/image-5.png)
- 
**Access Rights**
- `Access Rights` là các quyền xác định những thao tác mà chương trình được phép thực hiện trên một Object thông qua  Handle
- Hai `Handle` cùng tham chiếu đến một Object nhưng vẫn có thể được cấp quyền truy cập khác nhau.

**Pseudo Handle**
- `Pseudo Handle` là giá trị đặc biệt được Windows hiểu là tham chiếu đến đối tượng hiện tại, VD như Process, Thread đang thực thi

|Đặc điểm |Handle|Pseudo Handle|
|---|---|---|
|Giá trị |Được hệ thống cấp|Giá trị đặc biệt|
|Handle Table|Có mục tương đương|Không cần mục tương đương|
