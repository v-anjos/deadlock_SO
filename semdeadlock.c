#include <pthread.h>
#include <stdio.h>
#include <unistd.h>

pthread_mutex_t recurso1 = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t recurso2 = PTHREAD_MUTEX_INITIALIZER;

void *processo(void *arg) {
    int id = *(int *)arg;

    printf("Processo %d: tentando adquirir R1...\n", id);
    pthread_mutex_lock(&recurso1);

    printf("Processo %d: adquiriu R1.\n", id);

    sleep(1);

    printf("Processo %d: tentando adquirir R2...\n", id);
    pthread_mutex_lock(&recurso2);

    printf("Processo %d: adquiriu R2.\n", id);

    printf("Processo %d: utilizando os recursos...\n", id);
    sleep(1);

    pthread_mutex_unlock(&recurso2);
    pthread_mutex_unlock(&recurso1);

    printf("Processo %d: liberou os recursos.\n", id);

    return NULL;
}

int main() {
    pthread_t A, B;

    int idA = 1;
    int idB = 2;

    pthread_create(&A, NULL, processo, &idA);
    pthread_create(&B, NULL, processo, &idB);

    pthread_join(A, NULL);
    pthread_join(B, NULL);

    printf("\nPrograma finalizado sem deadlock.\n");

    return 0;
}
