/*
 * Problema 1 - client
 * Clientul: afiseaza prompterul <nr_tot>:<nr_crt>: si trimite linii
 * serverului, pana la o linie vida.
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

    int nr_tot = 0;
    int nr_crt = 0;
    char linie[512];

    while (1)
    {
        printf("%d:%d:", nr_tot, nr_crt);
        fflush(stdout);

        if (!fgets(linie, sizeof(linie), stdin))
        {
            break;
        }

        linie[strcspn(linie, "\r\n")] = '\0';

        if (linie[0] == '\0')
        {
            struct msgbuf_item msg_stop;
            msg_stop.mtype = 1;
            msg_stop.text[0] = '\0';
            msgsnd(msgid, &msg_stop, 1, 0);
            break;
        }

        nr_tot++;
        nr_crt++;

        struct msgbuf_item msg;
        msg.mtype = 1;
        snprintf(msg.text, sizeof(msg.text), "%s", linie);

        if (msgsnd(msgid, &msg, strlen(msg.text) + 1, 0) == -1)
        {
            perror("Eroare la msgsnd");
            break;
        }
    }


    return 0;
}
