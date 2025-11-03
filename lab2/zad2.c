#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

// Zmienne globalne dla parametrów symulacji
int liczba_klientow;
int liczba_kufli;
int maksymalny_czas_picia;

// Tablice dla wątków i mutexów
pthread_t *watki_klientow;
pthread_mutex_t *mutexy_kufli;

void *symulacja_klienta(void *argument)
{
   int id_klienta = *(int *)argument;
   int wypite_litry = 0;

   printf("Klient nr %d wchodzi do pubu.\n", id_klienta);

   // Każdy klient musi wypić 2 litry (2 kufle po 1L każdy)
   while (wypite_litry < 2)
   {
      int znaleziony_kufel = -1;

      // Szukamy dostępnego kufla
      for (int i = 0; i < liczba_kufli; i++)
      {
         if (pthread_mutex_trylock(&mutexy_kufli[i]) == 0)
         {
            znaleziony_kufel = i;
            break;
         }
      }

      // Jeśli znaleźliśmy kufel
      if (znaleziony_kufel != -1)
      {
         printf("Klient nr %d zamawia piwo w kuflu nr %d\n", id_klienta, znaleziony_kufel);

         // Symulujemy picie przez losowy czas
         int czas_oprozniania = rand() % maksymalny_czas_picia + 1;
         sleep(czas_oprozniania);

         printf("Klient nr %d oddaje kufel nr %d po czasie %d\n",
                id_klienta, znaleziony_kufel, czas_oprozniania);

         wypite_litry++;
         pthread_mutex_unlock(&mutexy_kufli[znaleziony_kufel]);
      }
      else
      {
         // Jeśli nie ma dostępnych kufli, czekamy chwilę
         usleep(100000); // 0.1 sekundy
      }
   }

   printf("Klient nr %d opuszcza pub.\n", id_klienta);
   return NULL;
}

int main(int argc, char **argv)
{
   // Inicjalizacja generatora liczb losowych
   srand(time(NULL));

   // Sprawdzenie poprawności argumentów
   if (argc != 4)
   {
      printf("Błędna liczba argumentów!\n");
      printf("Użycie: %s liczba_klientow liczba_kufli maksymalny_czas_picia\n", argv[0]);
      printf("Przykład: %s 8 3 10\n", argv[0]);
      return 1;
   }

   // Parsowanie argumentów
   liczba_klientow = atoi(argv[1]);
   liczba_kufli = atoi(argv[2]);
   maksymalny_czas_picia = atoi(argv[3]);

   // Walidacja parametrów
   if (liczba_klientow <= 0 || liczba_kufli <= 0 || maksymalny_czas_picia <= 0)
   {
      printf("Wszystkie parametry muszą być liczbami dodatnimi!\n");
      return 1;
   }

   if (liczba_kufli >= liczba_klientow)
   {
      printf("Uwaga: Liczba kufli powinna być mniejsza od liczby klientów!\n");
   }

   printf("=== SYMULACJA PUBU ===\n");
   printf("Klienci: %d, Kufle: %d, Maks. czas picia: %d\n\n",
          liczba_klientow, liczba_kufli, maksymalny_czas_picia);

   // Alokacja pamięci dla mutexów kufli
   mutexy_kufli = malloc(liczba_kufli * sizeof(pthread_mutex_t));
   if (mutexy_kufli == NULL)
   {
      printf("Błąd alokacji pamięci dla kufli!\n");
      return 1;
   }

   // Inicjalizacja mutexów dla kufli
   for (int i = 0; i < liczba_kufli; i++)
   {
      if (pthread_mutex_init(&mutexy_kufli[i], NULL) != 0)
      {
         printf("Błąd inicjalizacji mutex dla kufla %d!\n", i);
         return 1;
      }
   }

   // Alokacja pamięci dla wątków klientów
   watki_klientow = malloc(liczba_klientow * sizeof(pthread_t));
   if (watki_klientow == NULL)
   {
      printf("Błąd alokacji pamięci dla wątków!\n");
      return 1;
   }

   // Alokacja i inicjalizacja ID klientów
   int *identyfikatory_klientow = malloc(liczba_klientow * sizeof(int));
   if (identyfikatory_klientow == NULL)
   {
      printf("Błąd alokacji pamięci dla ID klientów!\n");
      return 1;
   }

   // Tworzenie wątków dla klientów
   for (int i = 0; i < liczba_klientow; i++)
   {
      identyfikatory_klientow[i] = i + 1; // ID od 1, nie od 0
      int result = pthread_create(&watki_klientow[i], NULL,
                                  symulacja_klienta, &identyfikatory_klientow[i]);
      if (result != 0)
      {
         printf("Błąd tworzenia wątku dla klienta %d!\n", i + 1);
         return 1;
      }
   }

   // Oczekiwanie na zakończenie wszystkich klientów
   for (int i = 0; i < liczba_klientow; i++)
   {
      pthread_join(watki_klientow[i], NULL);
   }

   printf("\n=== PUB ZAMKNIĘTY - WSZYSCY KLIENCI WYSZLI ===\n");

   // Sprzątanie - niszczenie mutexów
   for (int i = 0; i < liczba_kufli; i++)
   {
      pthread_mutex_destroy(&mutexy_kufli[i]);
   }

   // Zwalnianie pamięci
   free(watki_klientow);
   free(mutexy_kufli);
   free(identyfikatory_klientow);

   return 0;
}