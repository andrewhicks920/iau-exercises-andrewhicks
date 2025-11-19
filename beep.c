#include <sys/types.h>
#include <sys/wait.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
int beep(void);
void tratar_alarma()
{
    beep();
}
int main(int argc, char **argv)
{
    int status;
    int tiempo;
    int i;
    sigset_t mascara;
    struct sigaction act;
    char car;
    char ultimoDigitoPid;
    pid_t pid;
    int resul;
    sigemptyset(&mascara);
    sigaddset(&mascara, SIGINT);
    sigaddset(&mascara, SIGQUIT);
    sigaddset(&mascara, SIGALRM);
    sigprocmask(SIG_SETMASK, &mascara, NULL);
    tiempo = atoi(argv[1]) * 60;
    while (1)
    {
        sleep(tiempo);
        pid = fork();
        switch (pid)
        {
        case -1: /* error del fork() */
            perror("fork");
            exit(1);
        case 0: /* proceso hijo */
            /* La máscara de señales se mantiene, no hay que cambiarla */
            /* Establecer el manejador */
            act.sa_handler = tratar_alarma; /* función a ejecutar */
            act.sa_flags = 0;               /* ninguna acción específica */
            sigaction(SIGALRM, &act, NULL);
            ultimoDigitoPid = '0' + getpid() % 10;
            printf("\nIntroduce %c:", ultimoDigitoPid);
            for (i = 0; i < 15; i++)
            {
                alarm(2);
                do
                {
                    /* Si vence la alarma en resul obtenemos un -1 */
                    resul = read(0, &car, 1);
                    35
                } while (resul >= 0 && car != ultimoDigitoPid);
                if (car == ultimoDigitoPid)
                {
                    return 0;
                }
            }
            exit(1); /* Salimos dando error */
        default:     /* padre */
            wait(&status);
            if (status != 0)
            {
                execvp(argv[2], &argv[2]);
                perror("exec");
                exit(1);
            }
        }
    }
    return 0;