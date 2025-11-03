#include "pomiar_czasu.h"

#include <stdio.h>

int main() {
    int x=0;
    inicjuj_czas();
    for (int i=0; i<1000; i++) {
        x += i * (i + 1) * (i + 1) * (i + 2) / 4;
    }
    drukuj_czas();
    inicjuj_czas();
    for (int i=0; i<1000; i++) {
        printf("i: %d | ", i);
    }
    printf("\n");
    drukuj_czas();
    return 0;
}