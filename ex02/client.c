/*
 * Problema 2 - client
 * Clientul de la Problema 1, rescris cu canale (pipes) sau fisiere.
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

    int fd_write = open(fifo_c2s, O_WRONLY);
    int fd_read = open(fifo_s2c, O_RDONLY);
    if (fd_write == -1 || fd_read == -1)
    {
        perror("Eroare la deschiderea FIFO-urilor");
        return 1;
    }

    int nr_tot = 0;
    int nr_crt = 0;
    pid_t pid = getpid();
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
            char stop_buf[540];
            snprintf(stop_buf, sizeof(stop_buf), "%d|\n", (int)pid);
            write(fd_write, stop_buf, strlen(stop_buf));
            break;
        }

        char req_buf[540];
        snprintf(req_buf, sizeof(req_buf), "%d|%s\n", (int)pid, linie);
        if (write(fd_write, req_buf, strlen(req_buf)) <= 0)
        {
            perror("Eroare la scrierea catre server");
            break;
        }

        char resp_buf[128];
        ssize_t n = read(fd_read, resp_buf, sizeof(resp_buf) - 1);
        if (n <= 0)
        {
            break;
        }
        resp_buf[n] = '\0';

        int r_tot = 0, r_crt = 0;
        if (sscanf(resp_buf, "%d:%d", &r_tot, &r_crt) == 2)
        {
            nr_tot = r_tot;
            nr_crt = r_crt;
        }
    }

    close(fd_write);
    close(fd_read);


    return 0;
}
