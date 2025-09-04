# 🖥️ Pintos Operating System Project  

An educational operating system project based on **Pintos**, developed as part of the **Operating Systems course**.  
This project provided hands-on experience with **kernel-level programming**, focusing on extending and debugging OS functionality.  

---

## 📚 Course Context  

- **Course:** Operating Systems (Computer Engineering, Linköping University)  
- **Platform:** Pintos (a teaching operating system for x86)  
- **Environment:** Linux (Ubuntu), QEMU, GDB, Valgrind  
- **Language:** C, x86 Assembly (for bootstrapping)  

---

## 🚀 Implementations  

During the course, I worked on the following subsystems:  

### 🔹 System Calls  
- Implemented system call handlers (e.g., `halt`, `exit`, `write`, `read`).  
- Added validation and error handling for user-space pointers.  
- Extended syscall interface to support file I/O.  

### 🔹 Process & Thread Management  
- Implemented **thread synchronization** using:  
  - **Semaphores** for controlling access.  
  - **Locks & condition variables** for inter-thread communication.  
- Extended **scheduler logic** to manage multiple threads efficiently.  

### 🔹 Memory Management  
- Implemented **stack growth on demand**.  
- Page table handling and memory allocation tracking.  
- Improved performance with frame allocation strategies.  

### 🔹 File System Integration  
- Implemented `open`, `close`, `read`, `write` system calls.  
- Added file descriptor table per process.  
- Enabled concurrent access with proper synchronization.  

### 🔹 Debugging & Testing  
- Used **QEMU** to emulate the OS.  
- Stepped through kernel execution with **GDB**.  
- Memory error detection with **Valgrind**.  
- Verified correctness with Pintos test suite.  

---

## 🛠️ Tech Stack  

- **Language:** C, x86 Assembly  
- **Tools:**  
  - QEMU (emulator)  
  - GDB (debugger)  
  - Valgrind (memory checker)  
- **Build System:** Make 


