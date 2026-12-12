/*
 * Problema 3 - client
 * Clientul: meniu cu comenzile, trimite comanda serverului si afiseaza raspunsul.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/msg.h>

int main(void)
{
        struct msg_item {
        long mtype;
        pid_t pid;
        char cmd[512];
        char resp[1024];
    };

    key_t key = ftok(".", 'C');
    if (key == -1)
    {
        perror("Eroare la ftok");
        return 1;
    }

    int msgid = msgget(key, IPC_CREAT | 0666);
    if (msgid == -1)
    {
        perror("Eroare la msgget");
        return 1;
    }

    pid_t pid = getpid();
    char linie[512];

    while (1)
    {
        printf("\n=== MENIU COMENZI ===\n");
        printf("1. data   - data si ora curenta\n");
        printf("2. uptime - timpul de functionare al sistemului\n");
        printf("3. user   - utilizatorul curent\n");
        printf("0. iesire - inchide clientul\n");
        printf("Alege comanda sau optiunea: ");
        fflush(stdout);

        if (!fgets(linie, sizeof(linie), stdin))
        {
            break;
        }

        linie[strcspn(linie, "\r\n")] = '\0';
        if (linie[0] == '\0')
        {
            continue;
        }

        struct msg_item req;
        memset(&req, 0, sizeof(req));
        req.mtype = 1;
        req.pid = pid;

        if (strcmp(linie, "1") == 0 || strcmp(linie, "data") == 0)
        {
            snprintf(req.cmd, sizeof(req.cmd), "data");
        }
        else if (strcmp(linie, "2") == 0 || strcmp(linie, "uptime") == 0)
        {
            snprintf(req.cmd, sizeof(req.cmd), "uptime");
        }
        else if (strcmp(linie, "3") == 0 || strcmp(linie, "user") == 0)
        {
            snprintf(req.cmd, sizeof(req.cmd), "user");
        }
        else if (strcmp(linie, "0") == 0 || strcmp(linie, "iesire") == 0 || strcmp(linie, "exit") == 0)
        {
            snprintf(req.cmd, sizeof(req.cmd), "exit");
            msgsnd(msgid, &req, sizeof(req) - sizeof(long), 0);
            break;
        }
        else
        {
            snprintf(req.cmd, sizeof(req.cmd), "%s", linie);
        }

        if (msgsnd(msgid, &req, sizeof(req) - sizeof(long), 0) == -1)
        {
            perror("Eroare la msgsnd");
            break;
        }

        struct msg_item reply;
        ssize_t r = msgrcv(msgid, &reply, sizeof(reply) - sizeof(long), (long)pid, 0);
        if (r == -1)
        {
            perror("Eroare la msgrcv");
            break;
        }

        printf("\n--- Raspuns server ---\n%s\n", reply.resp);
    }


    return 0;
}
