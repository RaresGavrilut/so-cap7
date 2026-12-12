/*
 * Problema 1 - server
 * Serverul: scrie mesajele in fisier ca <pid_client>:<mesaj_client>
 * si trimite clientului nr_crt si nr_tot.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/msg.h>

int main(void)
{
        struct msgbuf_item {
        long mtype;
        pid_t pid;
        int nr_tot;
        int nr_crt;
        char text[512];
    };

    key_t key = ftok(".", 'M');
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

    FILE *out = fopen("mesaje.txt", "a");
    if (!out)
    {
        perror("Eroare la deschiderea fisierului");
        return 1;
    }

    int nr_tot = 0;
    int nr_crt = 0;

    while (1)
    {
        struct msgbuf_item msg;
        ssize_t r = msgrcv(msgid, &msg, sizeof(msg) - sizeof(long), 1, 0);
        if (r == -1)
        {
            perror("Eroare la msgrcv");
            break;
        }

        if (msg.text[0] == '\0')
        {
            break;
        }

        nr_tot++;
        nr_crt++;

        fprintf(out, "%d:%s\n", (int)msg.pid, msg.text);
        fflush(out);

        struct msgbuf_item reply = msg;
        reply.mtype = (long)msg.pid;
        reply.nr_tot = nr_tot;
        reply.nr_crt = nr_crt;

        if (msgsnd(msgid, &reply, sizeof(reply) - sizeof(long), 0) == -1)
        {
            perror("Eroare la msgsnd raspuns");
            break;
        }
    }

    fclose(out);
    msgctl(msgid, IPC_RMID, NULL);


    return 0;
}
