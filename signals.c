#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <errno.h>
void beep(){printf("beep\n");}

// Function to handle the alarm signal
void handle_alarm(int sig) {
    sleep(1);
    beep();
}

int main(int argc, char **argv) {
    int status;
    int wait_minutes;
    int i;
    sigset_t mask;
    struct sigaction act;
    char input_char;
    char last_digit_pid;
    pid_t pid;
    int result;

    // Check arguments
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <minutes> <command> [args...]\n", argv[0]);
        exit(1);
    }

    // Mask SIGINT and SIGQUIT for the parent (and inherited by child)
    sigemptyset(&mask);
    sigaddset(&mask, SIGINT);
    sigaddset(&mask, SIGQUIT);
    // SIG_SETMASK can be also SIG_BLOCK or SIG_UNBLOCK
    sigprocmask(SIG_SETMASK, &mask, NULL);

    // wait_minutes = atoi(argv[1]) * 60;
    wait_minutes = atoi(argv[1]) ;

    while(1) {
        // Phase 1: Waiting
        sleep(wait_minutes);

        // Phase 2: Verification (Child Process)
        pid = fork();

        switch(pid) {
            case -1: /* Fork error */
                perror("fork");
                exit(1);

            case 0: /* Child Process */
                
                /* Setup Signal Handler for SIGALRM */
                act.sa_handler = handle_alarm;
                act.sa_flags = 0; 
                sigemptyset(&act.sa_mask); // Ensure clean mask inside handler
                sigaction(SIGALRM, &act, NULL);

                // Calculate target digit
                last_digit_pid = '0' + (getpid() % 10);

                printf("\nEnter %c: ", last_digit_pid);
                fflush(stdout); // Ensure message appears immediately
                                //
                // Loop 15 times * 2 seconds = 30 seconds total
                for (i = 0; i < 15; i++) {
                    alarm(2); // Schedule beep in 2 seconds
                    
                    // Attempt to read 1 byte from Standard Input
                    result = read(STDIN_FILENO, &input_char, 1);

                    if (result > 0) {
                        // Character read successfully
                        if (input_char == last_digit_pid) {
                            exit(0); // Success
                        }
                        // If wrong char (or newline), loop continues (consuming time)
                    } else if (result == -1 && errno == EINTR) {
                        // Read was interrupted by SIGALRM (beep happened)
                        // This is expected; continue the loop to wait again
                        continue;
                    }
                }

                // If loop finishes, 30 seconds passed without success
                exit(1); 

            default: /* Parent Process */
                wait(&status); // Wait for verification child

                // Check if child failed (non-zero exit)
                // WEXITSTATUS extracts the exact exit code, checks if exited normally
                if (!WIFEXITED(status) || WEXITSTATUS(status) != 0) {
                    // Execute the backup command
                    // argv[2] is the command, &argv[2] is the array of arguments starting from command
                    execvp(argv[2], &argv[2]);
                    perror("execvp"); // Only reached if execvp fails
                    exit(1);
                }
                // If status is 0, loop continues (back to sleep)
                break;
        }
    }
    return 0;
}