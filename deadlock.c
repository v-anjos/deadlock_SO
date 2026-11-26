#include <pthread.h>
#include <stdio.h>
#include <unistd.h>

pthread_mutex_t recurso1 = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t recurso2 = PTHREAD_MUTEX_INITIALIZER;

void *processoA(void *arg) {
    printf("A: tentando adquirir R1...\n");
    pthread_mutex_lock(&recurso1);
    printf("A: adquiriu R1.\n");

    sleep(1);

    printf("A: tentando adquirir R2...\n");
    pthread_mutex_lock(&recurso2);

    printf("A: adquiriu R2.\n");

    pthread_mutex_unlock(&recurso2);
    pthread_mutex_unlock(&recurso1);

    return NULL;
}

void *processoB(void *arg) {
    printf("B: tentando adquirir R2...\n");
    pthread_mutex_lock(&recurso2);
    printf("B: adquiriu R2.\n");

    sleep(1);

    printf("B: tentando adquirir R1...\n");
    pthread_mutex_lock(&recurso1);

    printf("B: adquiriu R1.\n");

    pthread_mutex_unlock(&recurso1);
    pthread_mutex_unlock(&recurso2);

    return NULL;
}

int main() {
    pthread_t A, B;

    pthread_create(&A, NULL, processoA, NULL);
    pthread_create(&B, NULL, processoB, NULL);

    pthread_join(A, NULL);
    pthread_join(B, NULL);

    printf("Programa finalizado.\n");

    return 0;
}
