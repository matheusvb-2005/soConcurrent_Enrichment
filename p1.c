#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define NUM_THREADS 5
#define MAX_IDS 1000000

typedef struct {
    int id;
    char status[10];
    double valor;
} APIResponse;

typedef struct {
    int thread_id;
    int *ids;
    int total_ids;
    int *current_index;
    sem_t *semaphore;
    FILE *log_file;
    sem_t *log_semaphore;
} ThreadData;

APIResponse mock_api_call(int id) {
    APIResponse response;
    response.id = id;
    strcpy(response.status, "ok");
    response.valor = (double)(rand() % 100000) / 100.0;
    usleep(100);
    return response;
}

void write_log(FILE *log_file, int thread_id, int id, APIResponse response) {
    time_t now;
    struct tm *timeinfo;
    char timestamp[20];

    time(&now);
    timeinfo = localtime(&now);
    strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", timeinfo);

    fprintf(log_file, "Thread %d, ID %d, Resposta {\"id\":%d,\"status\":\"%s\",\"valor\":%.2f}, Data %s\n",
            thread_id, id, response.id, response.status, response.valor, timestamp);
    fflush(log_file);
}

void* process_ids(void* arg) {
    ThreadData *data = (ThreadData*)arg;
    int local_id;

    while (1) {
        sem_wait(data->semaphore);

        if (*data->current_index >= data->total_ids) {
            sem_post(data->semaphore);
            break;
        }

        local_id = data->ids[*data->current_index];
        (*data->current_index)++;

        sem_post(data->semaphore);

        APIResponse response = mock_api_call(local_id);

        sem_wait(data->log_semaphore);
        write_log(data->log_file, data->thread_id, local_id, response);
        sem_post(data->log_semaphore);
    }

    pthread_exit(NULL);
}

int main() {
    pthread_t threads[NUM_THREADS];
    ThreadData thread_data[NUM_THREADS];
    sem_t semaphore, log_semaphore;
    int *ids;
    int current_index = 0;
    int total_ids = 0;
    FILE *input_file, *log_file;

    srand(time(NULL));

    input_file = fopen("lista_ids.txt", "r");
    if (!input_file) {
        perror("Erro ao abrir lista_ids.txt");
        return 1;
    }

    ids = (int*)malloc(MAX_IDS * sizeof(int));
    if (!ids) {
        perror("Erro ao alocar memória");
        fclose(input_file);
        return 1;
    }

    while (fscanf(input_file, "%d", &ids[total_ids]) == 1) {
        total_ids++;
        if (total_ids >= MAX_IDS) break;
    }
    fclose(input_file);

    log_file = fopen("logs", "w");
    if (!log_file) {
        perror("Erro ao criar arquivo de logs");
        free(ids);
        return 1;
    }

    sem_init(&semaphore, 0, 1);
    sem_init(&log_semaphore, 0, 1);

    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].thread_id = i + 1;
        thread_data[i].ids = ids;
        thread_data[i].total_ids = total_ids;
        thread_data[i].current_index = &current_index;
        thread_data[i].semaphore = &semaphore;
        thread_data[i].log_file = log_file;
        thread_data[i].log_semaphore = &log_semaphore;

        if (pthread_create(&threads[i], NULL, process_ids, &thread_data[i]) != 0) {
            perror("Erro ao criar thread");
            free(ids);
            fclose(log_file);
            sem_destroy(&semaphore);
            sem_destroy(&log_semaphore);
            return 1;
        }
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    sem_destroy(&semaphore);
    sem_destroy(&log_semaphore);
    fclose(log_file);
    free(ids);

    return 0;
}
