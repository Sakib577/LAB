CHAPTER 3 - EASY CODE NOTES
===========================

These programs are simplified for learning and explaining to a teacher.
The main OS concepts and original program logic are preserved.

LINUX / UBUNTU / KALI
---------------------
Run a C program:
    gcc filename.c -o run
    ./run

Programs 01, 03-11 are Linux/Unix programs.
For shared memory (09 and 10), compile with -lrt if required:
    gcc 09_producer_shared_memory.c -o producer -lrt
    gcc 10_consumer_shared_memory.c -o consumer -lrt

WINDOWS ONLY
------------
02_windows_createprocess.c uses Windows API.
12_windows_pipe_parent.c and 13_windows_pipe_child.c use Windows API.
They need a Windows C compiler with Windows headers (such as MinGW).
They do not run in a normal Ubuntu terminal.

MACH
----
14_mach_message_passing_note.c is an explanation only. The source supplied
in the ZIP was incomplete: it assumes Mach ports already exist. It is not
a complete runnable program.

JAVA SOCKET
-----------
Open two terminals in the same folder:
    javac DateServer.java DateClient.java
Terminal 1:
    java DateServer
Terminal 2:
    java DateClient

IMPORTANT CONCEPTS TO EXPLAIN
-----------------------------
fork()  : creates a new child process.
exec()  : replaces the current process program with another program.
wait()  : makes the parent wait for a child process.
getpid(): returns the current process ID.
pipe()  : creates a communication channel between related processes.
Shared memory: two processes access the same memory area.
Socket  : allows programs to communicate through a network connection.
CreateProcess(): Windows function to create a process.
CreatePipe(): Windows function to create a pipe.
