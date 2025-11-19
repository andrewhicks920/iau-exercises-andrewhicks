/* =====================================================
   C PROGRAMMING EXERCISES - PROCESSES AND OS CONCEPTS
   Based on the lecture topics
   ===================================================== */

/* =====================================================
   SECTION 1: BASIC PROCESS IDENTIFICATION
   Concepts: PID, PPID, UID, Process Identity
   ===================================================== */

/* Exercise 1.1: Display Process Information
   Write a program that displays its own PID, PPID, and UID */
#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>

void exercise_1_1() {
    // TODO: Use getpid(), getppid(), and getuid() to display:
    // - Current process ID
    // - Parent process ID  
    // - User ID
    // Expected output format:
    // Process ID: XXXX
    // Parent Process ID: XXXX
    // User ID: XXXX
}

/* Exercise 1.2: Sleep and Time
   Create a program that demonstrates the sleep() function
   Print messages before and after sleeping */
void exercise_1_2() {
    // TODO: 
    // 1. Print "Process [PID] starting..."
    // 2. Sleep for 3 seconds
    // 3. Print "Process [PID] resumed after 3 seconds"
    // Hint: Use sleep(3) and getpid()
}

/* =====================================================
   SECTION 2: PROCESS CREATION (fork)
   Concepts: Parent/Child processes, Process hierarchy
   ===================================================== */

/* Exercise 2.1: Basic Fork
   Create a parent and child process using fork() */
#include <sys/wait.h>

void exercise_2_1() {
    // TODO:
    // 1. Call fork() and store the return value
    // 2. In the parent: print "I am the parent, PID: [pid], Child PID: [child_pid]"
    // 3. In the child: print "I am the child, PID: [pid], Parent PID: [ppid]"
    // 4. Parent should wait for child to finish using wait(NULL)
}

/* Exercise 2.2: Fork with Multiple Children
   Create a parent process that creates 3 child processes */
void exercise_2_2() {
    // TODO:
    // 1. Create 3 child processes using a loop
    // 2. Each child should print "Child #[n] with PID: [pid]"
    // 3. Parent should print "Parent created child with PID: [child_pid]" for each
    // 4. Parent must wait for all children to finish
    // Hint: Be careful with fork() in loops!
}

/* Exercise 2.3: Process Tree
   Create a three-generation process tree: grandparent -> parent -> child */
void exercise_2_3() {
    // TODO:
    // 1. Main process (grandparent) creates one child
    // 2. That child (parent) creates another child (grandchild)
    // 3. Each process prints its generation and PID
    // Output should show the family tree structure
}

/* =====================================================
   SECTION 3: PROCESS REPLACEMENT (exec family)
   Concepts: Program loading, exec system calls
   ===================================================== */

/* Exercise 3.1: Fork and Exec
   Fork a child process that executes a different program */
void exercise_3_1() {
    // TODO:
    // 1. Fork a child process
    // 2. In the child, use execl() to run "ls -l"
    // 3. Parent waits and prints "Child finished executing ls"
    // Example: execl("/bin/ls", "ls", "-l", NULL);
}

/* Exercise 3.2: Execute with Arguments
   Create a program that forks and executes a command with user-provided arguments */
void exercise_3_2(int argc, char *argv[]) {
    // TODO:
    // 1. Check if user provided a command (argc > 1)
    // 2. Fork a child
    // 3. Child executes the command using execvp(argv[1], &argv[1])
    // 4. Parent waits and reports exit status
    // Usage: ./program ls -la
}

/* =====================================================
   SECTION 4: INTER-PROCESS COMMUNICATION (Pipes)
   Concepts: IPC, Message passing
   ===================================================== */

/* Exercise 4.1: Basic Pipe Communication
   Create a pipe for parent-child communication */
#include <string.h>

void exercise_4_1() {
    int pipefd[2];  // pipefd[0] for reading, pipefd[1] for writing
    
    // TODO:
    // 1. Create a pipe using pipe(pipefd)
    // 2. Fork a child
    // 3. Parent writes "Hello from parent!" to pipe
    // 4. Child reads from pipe and prints the message
    // Remember to close unused pipe ends!
}

/* Exercise 4.2: Two-Way Communication
   Implement bidirectional communication using two pipes */
void exercise_4_2() {
    // TODO:
    // 1. Create two pipes (parent_to_child and child_to_parent)
    // 2. Fork a child
    // 3. Parent sends "What is your PID?"
    // 4. Child responds with its PID
    // 5. Parent reads and prints child's response
}

/* =====================================================
   SECTION 5: PROCESS STATES AND SIGNALS
   Concepts: Process states, Signal handling
   ===================================================== */

/* Exercise 5.1: Signal Handling
   Create a program that handles SIGINT (Ctrl+C) */
#include <signal.h>

void signal_handler(int sig) {
    // Signal handler function
    printf("\nReceived signal %d. Use 'kill -9' to terminate.\n", sig);
}

void exercise_5_1() {
    // TODO:
    // 1. Register signal_handler for SIGINT using signal()
    // 2. Print "Process running. Press Ctrl+C to test signal handling"
    // 3. Enter infinite loop with sleep(1)
    // 4. The handler should prevent normal termination
}

/* Exercise 5.2: Zombie Process Demo
   Create a zombie process and observe it */
void exercise_5_2() {
    // TODO:
    // 1. Fork a child
    // 2. Child exits immediately with exit(0)
    // 3. Parent sleeps for 30 seconds WITHOUT calling wait()
    // 4. During sleep, child becomes zombie
    // 5. Print instructions to check zombie with "ps aux | grep Z"
}

/* =====================================================
   SECTION 6: SHARED MEMORY
   Concepts: Shared memory IPC
   ===================================================== */

/* Exercise 6.1: Basic Shared Memory
   Create shared memory between parent and child */
#include <sys/mman.h>
#include <fcntl.h>

void exercise_6_1() {
    // TODO:
    // 1. Create shared memory using mmap with MAP_SHARED | MAP_ANONYMOUS
    // 2. Fork a child
    // 3. Child writes "Message from child" to shared memory
    // 4. Parent waits, then reads and prints the message
    
    // Example mmap call:
    // char *shared = mmap(NULL, 4096, PROT_READ|PROT_WRITE, 
    //                     MAP_SHARED|MAP_ANONYMOUS, -1, 0);
}

/* =====================================================
   SECTION 7: ADVANCED - MINI SHELL
   Concepts: Combining fork, exec, wait
   ===================================================== */

/* Exercise 7.1: Simple Shell
   Implement a minimal shell that can execute commands */
void exercise_7_1() {
    char command[256];
    
    // TODO:
    // 1. Create a loop that:
    //    a. Prints "myshell> " prompt
    //    b. Reads a command using fgets()
    //    c. Forks a child to execute the command
    //    d. Uses execvp() to run the command
    //    e. Parent waits for child
    // 2. Exit when user types "exit"
    // 3. Handle basic error cases
}

/* =====================================================
   SECTION 8: PROCESS MONITORING
   Concepts: Process accounting, resource usage
   ===================================================== */

/* Exercise 8.1: CPU Time Measurement
   Measure CPU time consumed by a child process */
#include <time.h>
#include <sys/times.h>

void exercise_8_1() {
    // TODO:
    // 1. Record start time using clock()
    // 2. Fork a child that performs CPU-intensive work
    //    (e.g., loop calculating prime numbers)
    // 3. Parent waits for child
    // 4. Calculate and print elapsed CPU time
}

/* =====================================================
   MAIN FUNCTION - Test Framework
   ===================================================== */

int main(int argc, char *argv[]) {
    printf("=== Process Programming Exercises ===\n");
    printf("Uncomment the exercise you want to run:\n\n");
    
    // Uncomment one exercise at a time to test:
    
    // exercise_1_1();  // Process identification
    // exercise_1_2();  // Sleep demonstration
    // exercise_2_1();  // Basic fork
    // exercise_2_2();  // Multiple children
    // exercise_2_3();  // Process tree
    // exercise_3_1();  // Fork and exec
    // exercise_3_2(argc, argv);  // Exec with arguments
    // exercise_4_1();  // Basic pipe
    // exercise_4_2();  // Two-way communication
    // exercise_5_1();  // Signal handling
    // exercise_5_2();  // Zombie process
    // exercise_6_1();  // Shared memory
    // exercise_7_1();  // Mini shell
    // exercise_8_1();  // CPU time measurement
    
    return 0;
}

/* =====================================================
   COMPILATION INSTRUCTIONS:
   
   Basic compilation:
   gcc -o process_exercises process_exercises.c
   
   With debugging symbols:
   gcc -g -o process_exercises process_exercises.c
   
   With warnings:
   gcc -Wall -o process_exercises process_exercises.c
   
   Run:
   ./process_exercises
   
   For Exercise 3.2, run with arguments:
   ./process_exercises ls -la
   ===================================================== */

/* =====================================================
   EXPECTED LEARNING OUTCOMES:
   
   After completing these exercises, students should:
   1. Understand process identification and hierarchy
   2. Master fork() for process creation
   3. Use exec family for program loading
   4. Implement IPC using pipes and shared memory
   5. Handle signals and understand process states
   6. Build practical tools like a mini shell
   7. Measure and understand process resource usage
   ===================================================== */