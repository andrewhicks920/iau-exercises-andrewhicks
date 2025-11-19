#include <sys/types.h>
#include <sys/wait.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
void tratar_testigo(int in, int out, char letter)
{
    char token;

    /* leer un único testigo */
    if (read(in, &token, 1) != 1)
    {
        perror("Error al leer el testigo");
        _exit(1);
    }

    /* imprimir la letra asignada al proceso (no el contenido del token) */
    printf("%c, %d\n", letter, getpid());
    fflush(stdout);

    /* breve espera opcional para visualización */
    sleep(1);

    /* reenviar el mismo testigo al siguiente */
    if (write(sal, &token, 1) != 1)
    {
        perror("Error al pasar el testigo");
        _exit(1);
    }

    return;
}
int main(int argc, char *argv[]){
    int fd[2];
    int in;
    int out;
    pid_t pid;
    char c = 'a';
    if(argc != 2){
        printf("Usage: ring <N>\n");
        return 0;
    }
    int N = atoi(argv[1]);
    if(N <= 0){
        fprintf(stderr, "N must be > 0\n");
        return 1;
    }
    if(pipe(fd) < 0){
        perror("Error creating pipe");
        return 1;
    }
    in = fd[0];
    out = fd[1];
    write(out, &c, 1); /* write the token to the first pipe */
    
    for (int i = 0; i < N; i++){
        if (i != N-1){
            if (pipe(fd) < 0){
                perror("Error creating pipe");
                return 1;
            }
        }
        pid = fork();
        if (pid < 0){
            perror("Error in fork");
            return 1;
        }
        if (pid == 0){
            /* child process */
            char received;
            char letter = 'A' + (i % 26);

        /* close old write end and dup new one */
        if (i != N-1){
            close(out);
            out = fd[1];
            close(fd[0]);
            close(fd[1]);
        }
        tratar_testigo(in, out, letter);
        close(in);
        close(out);
        return 0;
    }
    else{
        if (i == N - 1){
            close(out);
            close(in);
            while(wait(NULL) > 0);
            return 0;
        }
        else{
            close(in);
            close(fd[1]);
            in = fd[0];
        }
    }
}
return 0;