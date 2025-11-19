/* =====================================================
   SOLUTIONS - PROCESS PROGRAMMING EXERCISES
   Complete implementations for instructor reference
   ===================================================== */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <string.h>
#include <signal.h>
#include <sys/mman.h>
#include <fcntl.h>
#include <time.h>
#include <sys/times.h>

/* =====================================================
   SECTION 1 SOLUTIONS: Process Identification
   ===================================================== */

void solution_1_1() {
    printf("=== Exercise 1.1: Process Information ===\n");
    printf("Process ID: %d\n", getpid());
    printf("Parent Process ID: %d\n", getppid());
    printf("User ID: %d\n", getuid());
    printf("Group ID: %d\n", getgid());
    printf("\n");
}

void solution_1_2() {
    printf("=== Exercise 1.2: Sleep Demonstration ===\n");
    pid_t pid = getpid();
    printf("Process %d starting...\n", pid);
    printf("Going to sleep for 3 seconds...\n");
    sleep(3);
    printf("Process %d resumed after 3 seconds\n", pid);
    printf("\n");
}

/* =====================================================
   SECTION 2 SOLUTIONS: Process Creation
   ===================================================== */

void solution_2_1() {
    printf("=== Exercise 2.1: Basic Fork ===\n");
    pid_t pid = fork();
    
    if (pid < 0) {
        perror("Fork failed");
        exit(1);
    } else if (pid == 0) {
        // Child process
        printf("I am the child, PID: %d, Parent PID: %d\n", 
               getpid(), getppid());
        exit(0);
    } else {
        // Parent process
        printf("I am the parent, PID: %d, Child PID: %d\n", 
               getpid(), pid);
        wait(NULL);  // Wait for child to finish
        printf("Child process completed\n");
    }
    printf("\n");
}

void solution_2_2() {
    printf("=== Exercise 2.2: Multiple Children ===\n");
    int num_children = 3;
    pid_t pids[3];
    
    for (int i = 0; i < num_children; i++) {
        pids[i] = fork();
        
        if (pids[i] < 0) {
            perror("Fork failed");
            exit(1);
        } else if (pids[i] == 0) {
            // Child process
            printf("Child #%d with PID: %d\n", i + 1, getpid());
            sleep(1);  // Simulate some work
            exit(0);
        } else {
            // Parent process
            printf("Parent created child with PID: %d\n", pids[i]);
        }
    }
    
    // Parent waits for all children
    for (int i = 0; i < num_children; i++) {
        waitpid(pids[i], NULL, 0);
        printf("Child %d finished\n", pids[i]);
    }
    printf("\n");
}

void solution_2_3() {
    printf("=== Exercise 2.3: Process Tree ===\n");
    pid_t pid1, pid2;
    
    pid1 = fork();
    
    if (pid1 < 0) {
        perror("Fork failed");
        exit(1);
    } else if (pid1 == 0) {
        // First child (parent in the tree)
        printf("Parent process - PID: %d, PPID: %d\n", 
               getpid(), getppid());
        
        pid2 = fork();
        
        if (pid2 < 0) {
            perror("Fork failed");
            exit(1);
        } else if (pid2 == 0) {
            // Grandchild
            printf("Grandchild process - PID: %d, PPID: %d\n", 
                   getpid(), getppid());
            exit(0);
        } else {
            // First child waits for grandchild
            wait(NULL);
            exit(0);
        }
    } else {
        // Original parent (grandparent)
        printf("Grandparent process - PID: %d, PPID: %d\n", 
               getpid(), getppid());
        wait(NULL);
        printf("Process tree complete\n");
    }
    printf("\n");
}

/* =====================================================
   SECTION 3 SOLUTIONS: Process Replacement
   ===================================================== */

void solution_3_1() {
    printf("=== Exercise 3.1: Fork and Exec ===\n");
    pid_t pid = fork();
    
    if (pid < 0) {
        perror("Fork failed");
        exit(1);
    } else if (pid == 0) {
        // Child process - execute ls command
        printf("Child executing 'ls -l':\n");
        execl("/bin/ls", "ls", "-l", NULL);
        // If execl returns, it failed
        perror("execl failed");
        exit(1);
    } else {
        // Parent waits
        wait(NULL);
        printf("Child finished executing ls\n");
    }
    printf("\n");
}

void solution_3_2(int argc, char *argv[]) {
    printf("=== Exercise 3.2: Execute with Arguments ===\n");
    
    if (argc < 2) {
        printf("Usage: %s <command> [args...]\n", argv[0]);
        printf("Example: %s ls -la\n", argv[0]);
        return;
    }
    
    pid_t pid = fork();
    
    if (pid < 0) {
        perror("Fork failed");
        exit(1);
    } else if (pid == 0) {
        // Child executes the command
        execvp(argv[1], &argv[1]);
        // If we get here, exec failed
        perror("execvp failed");
        exit(1);
    } else {
        // Parent waits and checks exit status
        int status;
        wait(&status);
        
        if (WIFEXITED(status)) {
            printf("Child exited with status: %d\n", WEXITSTATUS(status));
        } else {
            printf("Child terminated abnormally\n");
        }
    }
    printf("\n");
}

/* =====================================================
   SECTION 4 SOLUTIONS: Inter-Process Communication
   ===================================================== */

void solution_4_1() {
    printf("=== Exercise 4.1: Basic Pipe ===\n");
    int pipefd[2];
    char buffer[256];
    
    if (pipe(pipefd) == -1) {
        perror("Pipe failed");
        exit(1);
    }
    
    pid_t pid = fork();
    
    if (pid < 0) {
        perror("Fork failed");
        exit(1);
    } else if (pid == 0) {
        // Child reads from pipe
        close(pipefd[1]);  // Close write end
        
        ssize_t bytes = read(pipefd[0], buffer, sizeof(buffer) - 1);
        if (bytes > 0) {
            buffer[bytes] = '\0';
            printf("Child received: %s\n", buffer);
        }
        
        close(pipefd[0]);
        exit(0);
    } else {
        // Parent writes to pipe
        close(pipefd[0]);  // Close read end
        
        const char *message = "Hello from parent!";
        write(pipefd[1], message, strlen(message));
        printf("Parent sent: %s\n", message);
        
        close(pipefd[1]);
        wait(NULL);
    }
    printf("\n");
}

void solution_4_2() {
    printf("=== Exercise 4.2: Two-Way Communication ===\n");
    int parent_to_child[2], child_to_parent[2];
    char buffer[256];
    
    if (pipe(parent_to_child) == -1 || pipe(child_to_parent) == -1) {
        perror("Pipe failed");
        exit(1);
    }
    
    pid_t pid = fork();
    
    if (pid < 0) {
        perror("Fork failed");
        exit(1);
    } else if (pid == 0) {
        // Child process
        close(parent_to_child[1]);  // Close write end of parent->child
        close(child_to_parent[0]);  // Close read end of child->parent
        
        // Read question from parent
        ssize_t bytes = read(parent_to_child[0], buffer, sizeof(buffer) - 1);
        if (bytes > 0) {
            buffer[bytes] = '\0';
            printf("Child received: %s\n", buffer);
        }
        
        // Send response
        char response[50];
        sprintf(response, "My PID is %d", getpid());
        write(child_to_parent[1], response, strlen(response));
        
        close(parent_to_child[0]);
        close(child_to_parent[1]);
        exit(0);
    } else {
        // Parent process
        close(parent_to_child[0]);  // Close read end of parent->child
        close(child_to_parent[1]);  // Close write end of child->parent
        
        // Send question
        const char *question = "What is your PID?";
        write(parent_to_child[1], question, strlen(question));
        printf("Parent sent: %s\n", question);
        
        // Read response
        ssize_t bytes = read(child_to_parent[0], buffer, sizeof(buffer) - 1);
        if (bytes > 0) {
            buffer[bytes] = '\0';
            printf("Parent received: %s\n", buffer);
        }
        
        close(parent_to_child[1]);
        close(child_to_parent[0]);
        wait(NULL);
    }
    printf("\n");
}

/* =====================================================
   SECTION 5 SOLUTIONS: Process States and Signals
   ===================================================== */

volatile sig_atomic_t keep_running = 1;

void signal_handler(int sig) {
    printf("\nReceived signal %d (SIGINT). Use 'kill -9 %d' to terminate.\n", 
           sig, getpid());
    keep_running = 0;
}

void solution_5_1() {
    printf("=== Exercise 5.1: Signal Handling ===\n");
    
    // Register signal handler
    signal(SIGINT, signal_handler);
    
    printf("Process %d running. Press Ctrl+C to test signal handling\n", 
           getpid());
    printf("Will run for 10 seconds max...\n");
    
    int count = 0;
    while (keep_running && count < 10) {
        sleep(1);
        count++;
        printf("Running... (%d seconds)\n", count);
    }
    
    printf("Exiting gracefully\n");
    printf("\n");
}

void solution_5_2() {
    printf("=== Exercise 5.2: Zombie Process Demo ===\n");
    
    pid_t pid = fork();
    
    if (pid < 0) {
        perror("Fork failed");
        exit(1);
    } else if (pid == 0) {
        // Child exits immediately
        printf("Child process %d exiting...\n", getpid());
        exit(0);
    } else {
        // Parent doesn't call wait() immediately
        printf("Parent process %d created child %d\n", getpid(), pid);
        printf("Child has exited but parent won't wait for 10 seconds.\n");
        printf("Check for zombie with: ps aux | grep %d\n", pid);
        printf("Look for 'Z' in the STAT column\n");
        
        sleep(10);
        
        // Now clean up the zombie
        wait(NULL);
        printf("Zombie cleaned up\n");
    }
    printf("\n");
}

/* =====================================================
   SECTION 6 SOLUTIONS: Shared Memory
   ===================================================== */

void solution_6_1() {
    printf("=== Exercise 6.1: Shared Memory ===\n");
    
    // Create shared memory
    char *shared = mmap(NULL, 4096, PROT_READ | PROT_WRITE,
                       MAP_SHARED, -1, 0);
    
    if (shared == MAP_FAILED) {
        perror("mmap failed");
        exit(1);
    }
    
    pid_t pid = fork();
    
    if (pid < 0) {
        perror("Fork failed");
        exit(1);
    } else if (pid == 0) {
        // Child writes to shared memory
        sprintf(shared, "Message from child (PID: %d)", getpid());
        printf("Child wrote message to shared memory\n");
        exit(0);
    } else {
        // Parent waits then reads
        wait(NULL);
        printf("Parent read from shared memory: %s\n", shared);
        
        // Clean up
        munmap(shared, 4096);
    }
    printf("\n");
}

/* =====================================================
   SECTION 7 SOLUTIONS: Mini Shell
   ===================================================== */

void solution_7_1() {
    printf("=== Exercise 7.1: Mini Shell ===\n");
    char command[256];
    char *args[64];
    
    while (1) {
        printf("myshell> ");
        fflush(stdout);
        
        if (fgets(command, sizeof(command), stdin) == NULL) {
            break;
        }
        
        // Remove newline
        command[strcspn(command, "\n")] = '\0';
        
        // Check for exit command
        if (strcmp(command, "exit") == 0) {
            printf("Exiting shell...\n");
            break;
        }
        
        // Parse command into arguments
        int i = 0;
        char *token = strtok(command, " ");
        while (token != NULL && i < 63) {
            args[i++] = token;
            token = strtok(NULL, " ");
        }
        args[i] = NULL;
        
        if (args[0] == NULL) {
            continue;  // Empty command
        }
        
        // Fork and execute
        pid_t pid = fork();
        
        if (pid < 0) {
            perror("Fork failed");
        } else if (pid == 0) {
            // Child executes command
            execvp(args[0], args);
            // If we get here, exec failed
            perror(args[0]);
            exit(1);
        } else {
            // Parent waits
            wait(NULL);
        }
    }
    printf("\n");
}

/* =====================================================
   SECTION 8 SOLUTIONS: Process Monitoring
   ===================================================== */

int is_prime(int n) {
    if (n <= 1) return 0;
    for (int i = 2; i * i <= n; i++) {
        if (n % i == 0) return 0;
    }
    return 1;
}

void solution_8_1() {
    printf("=== Exercise 8.1: CPU Time Measurement ===\n");
    
    clock_t start = clock();
    
    pid_t pid = fork();
    
    if (pid < 0) {
        perror("Fork failed");
        exit(1);
    } else if (pid == 0) {
        // Child does CPU-intensive work
        printf("Child calculating primes up to 50000...\n");
        int count = 0;
        for (int i = 2; i <= 50000; i++) {
            if (is_prime(i)) count++;
        }
        printf("Child found %d prime numbers\n", count);
        exit(0);
    } else {
        // Parent waits and measures time
        wait(NULL);
        
        clock_t end = clock();
        double cpu_time = ((double)(end - start)) / CLOCKS_PER_SEC;
        
        printf("Total CPU time: %.4f seconds\n", cpu_time);
    }
    printf("\n");
}

/* =====================================================
   MAIN FUNCTION
   ===================================================== */

int main(int argc, char *argv[]) {
    printf("====================================\n");
    printf("PROCESS PROGRAMMING EXERCISE SOLUTIONS\n");
    printf("====================================\n\n");
    
    // Run all solutions in sequence
    // Comment out any you don't want to run
    solution_1_1();  // Process identification
    solution_1_2();  // Sleep demonstration
    solution_2_1();  // Basic fork
    solution_2_2();  // Multiple children
    solution_2_3();  // Process tree
    solution_3_1();  // Fork and exec
    
    // solution_3_2(argc, argv);  // Exec with arguments (needs command line args)
    
    solution_4_1();  // Basic pipe
    solution_4_2();  // Two-way communication
    
    // solution_5_1();  // Signal handling (interactive - commented out)
    // solution_5_2();  // Zombie process (takes time - commented out)
    
    solution_6_1();  // Shared memory
    
    // solution_7_1();  // Mini shell (interactive - commented out)
    
    solution_8_1();  // CPU time measurement
    
    printf("====================================\n");
    printf("All exercises completed!\n");
    printf("====================================\n");
    
    return 0;
}