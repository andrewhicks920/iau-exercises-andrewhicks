#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <signal.h>
#include <time.h>

int beep() {
    return 0;
}

void alarmFunction() {
    beep();
}

int main() {
    int pipefd[2];
    pid_t producer_pid, consumer_pid;

    if (pipe(pipefd) == -1) {
        perror("pipe");
        exit(1);
    }

    producer_pid = fork();
    alarm(60);
    if (producer_pid == -1) {
        perror("fork prod");
        exit(1);
    }

    if (producer_pid == 0) {
        close(pipefd[0]); // Close read end

        int file = open("/tmp/datos.txt", O_RDONLY);
        if (file < 0) {
            perror("file");
            exit(1);
        }

        char buffer[100];
        ssize_t n;
        while ((n = read(file, buffer, sizeof(buffer))) > 0)
            write(pipefd[1], buffer, n);

        close(file);
        close(pipefd[1]);
        exit(0);
    }

    consumer_pid = fork();
    alarm(60);
    if (consumer_pid == -1) {
        perror("fork con");
        exit(1);
    }

    if (consumer_pid == 0) {
        close(pipefd[1]); // Close write end

        char buffer[100];
        ssize_t n;
        int count = 0;

        while ((n = read(pipefd[0], buffer, sizeof(buffer))) > 0)
            count += n;

        printf("# of chars: %d\n", count);

        close(pipefd[0]);
        exit(0);
    }

    // Parent
    close(pipefd[0]);
    close(pipefd[1]);

    


    return 0;
}