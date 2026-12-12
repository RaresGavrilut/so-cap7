/*
 * Problema 3 - server
 * Serverul de fisiere: OPEN, CLOSE, WRITE, READ, SEEK, TELL.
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

    FILE *fp = NULL;
    char current_file[256] = "";

    while (1)
    {
        struct msg_item req;
        memset(&req, 0, sizeof(req));

        ssize_t r = msgrcv(msgid, &req, sizeof(req) - sizeof(long), 1, 0);
        if (r == -1)
        {
            perror("Eroare la msgrcv");
            break;
        }

        struct msg_item reply;
        memset(&reply, 0, sizeof(reply));
        reply.mtype = (long)req.pid;
        reply.pid = req.pid;

        if (strcmp(req.cmd, "exit") == 0)
        {
            break;
        }
        else if (strncmp(req.cmd, "OPEN ", 5) == 0)
        {
            char fname[256] = {0};
            char mode[16] = "r+";
            int parsed = sscanf(req.cmd + 5, "%255s %15s", fname, mode);

            if (parsed < 1)
            {
                snprintf(reply.resp, sizeof(reply.resp), "ERR: sintaxa OPEN <fisier> [mod]");
            }
            else
            {
                if (fp != NULL)
                {
                    fclose(fp);
                    fp = NULL;
                }

                fp = fopen(fname, mode);
                if (fp == NULL && parsed == 1)
                {
                    fp = fopen(fname, "w+");
                }

                if (fp == NULL)
                {
                    snprintf(reply.resp, sizeof(reply.resp), "ERR: nu pot deschide '%s'", fname);
                }
                else
                {
                    snprintf(current_file, sizeof(current_file), "%s", fname);
                    snprintf(reply.resp, sizeof(reply.resp), "OK: fisierul '%s' este deschis", current_file);
                }
            }
        }
        else if (strcmp(req.cmd, "CLOSE") == 0)
        {
            if (fp == NULL)
            {
                snprintf(reply.resp, sizeof(reply.resp), "ERR: niciun fisier deschis");
            }
            else
            {
                fclose(fp);
                fp = NULL;
                snprintf(reply.resp, sizeof(reply.resp), "OK: fisierul '%s' a fost inchis", current_file);
                current_file[0] = '\0';
            }
        }
        else if (strncmp(req.cmd, "WRITE ", 6) == 0)
        {
            if (fp == NULL)
            {
                snprintf(reply.resp, sizeof(reply.resp), "ERR: niciun fisier deschis");
            }
            else
            {
                const char *data = req.cmd + 6;
                size_t len = strlen(data);
                size_t written = fwrite(data, 1, len, fp);
                fflush(fp);
                snprintf(reply.resp, sizeof(reply.resp), "OK: scrise %zu octeti", written);
            }
        }
        else if (strncmp(req.cmd, "READ ", 5) == 0)
        {
            if (fp == NULL)
            {
                snprintf(reply.resp, sizeof(reply.resp), "ERR: niciun fisier deschis");
            }
            else
            {
                int nbytes = atoi(req.cmd + 5);
                if (nbytes <= 0)
                {
                    snprintf(reply.resp, sizeof(reply.resp), "ERR: numar invalid de octeti");
                }
                else
                {
                    if ((size_t)nbytes >= sizeof(reply.resp) - 16)
                    {
                        nbytes = (int)(sizeof(reply.resp) - 17);
                    }
                    char buf[960];
                    size_t read_n = fread(buf, 1, (size_t)nbytes, fp);
                    buf[read_n] = '\0';
                    snprintf(reply.resp, sizeof(reply.resp), "OK (%zu octeti): %s", read_n, buf);
                }
            }
        }
        else if (strncmp(req.cmd, "SEEK ", 5) == 0)
        {
            if (fp == NULL)
            {
                snprintf(reply.resp, sizeof(reply.resp), "ERR: niciun fisier deschis");
            }
            else
            {
                long offset = 0;
                char whence_str[16] = "SET";
                if (sscanf(req.cmd + 5, "%ld %15s", &offset, whence_str) < 1)
                {
                    snprintf(reply.resp, sizeof(reply.resp), "ERR: sintaxa SEEK <offset> [SET|CUR|END]");
                }
                else
                {
                    int whence = SEEK_SET;
                    if (strcmp(whence_str, "CUR") == 0) whence = SEEK_CUR;
                    else if (strcmp(whence_str, "END") == 0) whence = SEEK_END;

                    if (fseek(fp, offset, whence) != 0)
                    {
                        snprintf(reply.resp, sizeof(reply.resp), "ERR: pozitionare esuata");
                    }
                    else
                    {
                        snprintf(reply.resp, sizeof(reply.resp), "OK: pozitie curenta %ld", ftell(fp));
                    }
                }
            }
        }
        else if (strcmp(req.cmd, "TELL") == 0)
        {
            if (fp == NULL)
            {
                snprintf(reply.resp, sizeof(reply.resp), "ERR: niciun fisier deschis");
            }
            else
            {
                snprintf(reply.resp, sizeof(reply.resp), "OK: pozitia este %ld", ftell(fp));
            }
        }
        else
        {
            snprintf(reply.resp, sizeof(reply.resp),
                     "ERR: comanda necunoscuta. Foloseste OPEN, CLOSE, WRITE, READ, SEEK, TELL sau exit");
        }

        if (msgsnd(msgid, &reply, sizeof(reply) - sizeof(long), 0) == -1)
        {
            perror("Eroare la msgsnd raspuns");
            break;
        }
    }

    if (fp != NULL)
    {
        fclose(fp);
    }
    msgctl(msgid, IPC_RMID, NULL);


    return 0;
}
