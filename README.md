# Sisteme de Operare – Capitolul 7: Comunicarea interproces prin mesaje

**1.** Realizați două programe, unul server și celălalt client. Programul server va scrie într-un fișier, pe linii separate, toate mesajele primite de la un anumit client sub forma: `<pid_client>:<mesaj_client>`, comunicând în același timp programului client numărul de mesaje recepționate de la el, precum și numărul total de mesaje recepționate de la toți clienții. Programul client va afișa un prompter la ieșirea standard, sub forma: `<nr_tot>:<nr_crt>:` și va citi linii de la intrarea standard, linii pe care le va transmite procesului server. Programul client se va termina în momentul introducerii unei linii vide. Programul server va aștepta apariția a cel puțin un client, după care va procesa mesajele primite, până când nu mai există niciun client activ.

**2.** Realizați o comparație între comunicarea folosind fișiere normale, canale (pipes) și comunicarea prin mesaje. În acest scop, rescrieți programele de mai sus pentru a folosi tipurile de comunicare amintite.

**3.** Realizați un mic server de fișiere, precum și clientul corespunzător. Serverul va accepta următoarele comenzi de la clienți:

| Comandă | Răspuns |
| --- | --- |
| `OPEN <FileName>` | `OK <FileID>` / `ERR <ErrID>` |
| `CLOSE <FileID>` | `OK` / `ERR <ErrID>` |
| `WRITE <FileID>;<Count>;<Data>` | `OK` / `ERR <ErrID>` |
| `READ <FileID>;<MaxCount>` | `OK <Count>;<Data>` / `ERR <ErrID>` |
| `SEEK <FileID>;<Position>` | `OK` / `ERR <ErrID>` |
| `TELL <FileID>` | `OK <Position>` / `ERR <ErrID>` |

Pentru testare, clienții vor afișa un meniu cu comenzile existente și vor executa aceste comenzi (adică le vor transmite serverului spre execuție) după preluarea parametrilor necesari, afișând rezultatele acesteia.

## Compilare și rulare

Fiecare problemă are un server și un client. Pornește serverul într-un terminal și clientul (sau mai mulți) în alte terminale:

```bash
cd ex01
gcc -Wall server.c -o server
gcc -Wall client.c -o client
./server          # terminalul 1
./client          # terminalul 2 (si 3, 4 ...)
```

Dacă o coadă rămâne în sistem după un program oprit forțat: `ipcs -q` o arată, `ipcrm -q <msqid>` o șterge.
