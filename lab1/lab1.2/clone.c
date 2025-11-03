#define _GNU_SOURCE
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <signal.h>

#include <sys/types.h>
#include <sys/wait.h>
#include <sched.h>
#include "pomiar_czasu.h"

int zmienna_globalna = 0;

#define ROZMIAR_STOSU 1024 * 64

int funkcja_watku(void *argument)
{

  zmienna_globalna++;
  int wynik;
  char *const argv[] = {"./moj_program", NULL};
  wynik = execv("./moj_program", argv);
  if (wynik == -1)
    perror("Proces potomny nie wykonal programu");

  return 0;
}

#include <sched.h>
int main(void)
{

  void *stos;
  pid_t pid;
  int i;

  stos = malloc(ROZMIAR_STOSU);
  if (stos == 0)
  {
    printf("Proces nadrzędny - blad alokacji stosu\n");
    exit(1);
  }
  inicjuj_czas();
  for (i = 0; i < 3000; i++)
    {
      zmienna_globalna++;
      printf("\tglobal:%d\n", zmienna_globalna);
      // flaga SIGSCHLD wysyła sygnał do rodzica po zakończeniu dziecka, 
      // dzięki czemu clone działa jak fork
      pid = clone(&funkcja_watku, (void *)stos + ROZMIAR_STOSU, SIGCHLD, 0);

      waitpid(pid, NULL, 0);
    }
  drukuj_czas();
  free(stos);
}
