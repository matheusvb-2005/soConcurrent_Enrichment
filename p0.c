#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    pid_t pid;
    int status;

    pid = fork();

    if (pid < 0) {
        perror("Erro ao criar processo P1");
        exit(1);
    }

    if (pid == 0) {
        execl("./p1", "p1", NULL);
        perror("Erro ao executar P1");
        exit(1);
    }

    waitpid(pid, &status, 0);

    if (WIFEXITED(status)) {
        int exit_status = WEXITSTATUS(status);
        if (exit_status == 0) {
            printf("Enriquecimento executado com sucesso!\n");
        } else {
            printf("Erro na execução (código: %d)\n", exit_status);
            return 1;
        }
    } else {
        printf("Processo terminou de forma anormal\n");
        return 1;
    }

    return 0;
}
