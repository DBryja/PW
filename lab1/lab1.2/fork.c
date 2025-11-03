#include<stdlib.h>
#include<stdio.h>
#include<unistd.h>
#include"pomiar_czasu.h"

int zmienna_globalna = 0;

int main(void)
{
  int pid, wynik, i;
  inicjuj_czas();
  
  for (i = 0; i < 3000; i++) {
    zmienna_globalna++;
    printf("\tglobal:%d\n", zmienna_globalna);
    pid = fork();

    if (pid == 0) {
      char *const argv[] = {"./moj_program", NULL};
      wynik = execv("./moj_program", argv);
      if (wynik == -1)
        perror("Proces potomny nie wykonal programu");

      exit(0);
      
    } else {					
      wait(NULL);
    }
  }

  drukuj_czas();
}
