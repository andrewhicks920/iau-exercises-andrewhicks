#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>

void tratar_testigo(int ent, int sal, char letter) {
    char token;
    /* read a single token */
    if (read(ent, &token, 1) != 1) {
        perror("Error reading token");
        _exit(1);
    }
    printf("%c, %d\n", letter, getpid());
    fflush(stdout);
    sleep(1);
    if (write(sal, &token, 1) != 1) {
        perror("Error passing token");
        _exit(1);
    }
    return;
}

void escribir_en_fichero(int fd) {
    char c;
    pid_t pid;
    read(0, &c, 1);
    write(fd, &c, 1);
    pid = getpid();
    printf("Process %d writes to file\n", pid);
    return;
}

int main(int argc, char *argv[]) {
    int fd[2];
    int ent;
    int sal;
    pid_t pid;
    int i;
    int N;
    char c = 'a';

    if (argc != 2) {
        printf("Usage: ring <N>\n");
        return 0;
    }
    N = atoi(argv[1]);
    if (N <= 0) {
        fprintf(stderr, "N must be > 0\n");
        return 1;
    }

    /* ========================================================================
     * INITIAL SETUP:
     * Create the first pipe (pipe0) that will feed the first child.
     * The parent writes the initial token to this pipe.
     * ======================================================================== */
    if (pipe(fd) < 0) {
        perror("Error creating pipe");
        return 1;
    }
    ent = fd[0];  /* read end of pipe0 */
    sal = fd[1];  /* write end of pipe0 */
    write(sal, &c, 1);  /* write initial token into pipe0 */

    /* ========================================================================
     * KEY CONCEPT: How pipe connections work across iterations
     * 
     * Each child does NOT read from the new pipe created before its fork.
     * It reads from the PREVIOUS pipe (inherited through 'ent').
     * 
     * Example with N=3:
     * 
     * ITERATION 0 (create child A):
     * ------------------------------
     * BEFORE fork:
     * - pipe0 exists: [r0, w0] ← token written here
     * - ent = r0, sal = w0
     * - Create pipe1: [r1, w1]
     * 
     * AFTER fork:
     * - CHILD A inherits: ent=r0, sal=w0
     *   - Reads from: r0 ✓ (initial token is here)
     *   - Modifies sal → w1 (closes w0, does sal=dup(w1))
     *   - Writes to: w1 (passes token to pipe1)
     * 
     * - PARENT updates:
     *   - Closes r0 and w1
     *   - ent = r1 (for next child)
     * 
     * ITERATION 1 (create child B):
     * ------------------------------
     * BEFORE fork:
     * - ent = r1, sal = w0 (sal didn't change in parent, but doesn't matter)
     * - Create pipe2: [r2, w2]
     * 
     * AFTER fork:
     * - CHILD B inherits: ent=r1, sal=w0
     *   - Reads from: r1 ✓ (child A wrote here)
     *   - Modifies sal → w2
     *   - Writes to: w2 (passes token to pipe2)
     * 
     * - PARENT updates:
     *   - Closes r1 and w2
     *   - ent = r2
     * 
     * ITERATION 2 (create child C, last):
     * ------------------------------------
     * BEFORE fork:
     * - ent = r2
     * - NO new pipe created (i == N-1)
     * 
     * AFTER fork:
     * - CHILD C inherits: ent=r2, sal=w0
     *   - Reads from: r2 ✓ (child B wrote here)
     *   - Does NOT modify sal (it's the last one)
     *   - Writes to: w0 (original pipe, but nobody reads from it)
     * 
     * SUMMARY:
     * --------
     * What each child does:
     * - Reads from: 'ent' (inherited from parent, points to previous pipe)
     * - Writes to: new 'sal' (changed to next pipe via dup)
     * 
     * The parent only:
     * - Updates 'ent' to point to the most recent pipe
     * - Does NOT update 'sal' (stays as w0), but doesn't matter because
     *   the parent never uses it again
     * 
     * The chain works because each child reads from the pipe that the 
     * previous child created for writing.
     * ======================================================================== */

    for (i = 0; i < N; i++) {
        /* if not the last child, create the next pipe */
        if (i != N - 1) {
            if (pipe(fd) < 0) {
                perror("Error creating pipe");
                return 1;
            }
        }

        pid = fork();
        if (pid < 0) {
            perror("Fork error");
            return 1;
        }

        if (pid == 0) {
            char received;
            char letter = 'A' + (i % 26);

            if (i != N - 1) {
                /* Close old write end and redirect to new pipe */
                close(sal);
                sal = dup(fd[1]);  /* duplicate new write end */
                close(fd[0]);
                close(fd[1]);
            }

            tratar_testigo(ent, sal, letter);

            close(ent);
            close(sal);
            _exit(0);
        } else {
            if (i == N - 1) {
                /* Last parent: close descriptors and wait for all children */
                close(sal);
                close(ent);
                while (wait(NULL) > 0);
                return 0;
            } else {
                /* Close previous read end and move 'ent' to new pipe */
                close(ent);
                close(fd[1]);
                ent = fd[0];  /* 'ent' now points to the read end of the new pipe */
            }
        }
    }
    return 0;
}