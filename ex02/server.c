/*
 * Problema 2 - server
 * Serverul de la Problema 1, rescris cu canale (pipes) sau fisiere.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/msg.h>

int main(void)
{
        const char *fifo_c2s = "/tmp/fifo_c2s";
    const char *fifo_s2c = "/tmp/fifo_s2c";

    mkfifo(fifo_c2s, 0666);
    mkfifo(fifo_s2c, 0666);

    int fd_read = open(fifo_c2s, O_RDONLY);
    int fd_write = open(fifo_s2c, O_WRONLY);
    if (fd_read == -1 || fd_write == -1)
    {
        perror("Eroare la deschiderea FIFO-urilor");
        return 1;
    }

    FILE *out = fopen("mesaje.txt", "a");
    if (!out)
    {
        perror("Eroare la deschiderea fisierului");
        close(fd_read);
        close(fd_write);
        return 1;
    }

    int nr_tot = 0;
    int nr_crt = 0;
    char buf[1024];
    size_t used = 0;

    while (1)
    {
        ssize_t n = read(fd_read, buf + used, sizeof(buf) - 1 - used);
        if (n <= 0)
        {
            break;
        }
        used += (size_t)n;
        buf[used] = '\0';

        char *nl;
        int stop = 0;
        while ((nl = strchr(buf, '\n')) != NULL)
        {
            *nl = '\0';

            char *sep = strchr(buf, '|');
            if (sep != NULL)
            {
                *sep = '\0';
                int client_pid = atoi(buf);
                const char *mesaj = sep + 1;

                if (mesaj[0] == '\0')
                {
                    stop = 1;
                    break;
                }

                nr_tot++;
                nr_crt++;

                fprintf(out, "%d:%s\n", client_pid, mesaj);
                fflush(out);

                char resp[64];
                snprintf(resp, sizeof(resp), "%d:%d\n", nr_tot, nr_crt);
                write(fd_write, resp, strlen(resp));
            }

            size_t rest = used - (size_t)((nl + 1) - buf);
            memmove(buf, nl + 1, rest + 1);
            used = rest;
        }

        if (stop)
        {
            break;
        }
    }

    fclose(out);
    close(fd_read);
    close(fd_write);
    unlink(fifo_c2s);
    unlink(fifo_s2c);

    return 0;
}
