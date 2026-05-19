#include <iostream>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

using namespace std;

int readCount = 0;
bool running = true;

sem_t sem_lock;
sem_t wrt;

void* reader(void* arg)
{
    int id = *(int*)arg;

    while(running)
    {
        sem_wait(&sem_lock);
        readCount++;

        if(readCount == 1)
            sem_wait(&wrt);

        sem_post(&sem_lock);

        cout << "Reader " << id << " is reading" << endl;
        sleep(1);

        sem_wait(&sem_lock);
        readCount--;

        if(readCount == 0)
            sem_post(&wrt);

        sem_post(&sem_lock);

        sleep(1);
    }

    return NULL;
}

void* writer(void* arg)
{
    int id = *(int*)arg;

    while(running)
    {
        sem_wait(&wrt);

        cout << "Writer " << id << " is writing" << endl;
        sleep(1);

        sem_post(&wrt);

        sleep(1);
    }

    return NULL;
}

int main()
{
    pthread_t r1, r2, w1;

    sem_init(&sem_lock, 0, 1);
    sem_init(&wrt, 0, 1);

    int id1 = 1, id2 = 2, id3 = 1;

    pthread_create(&r1, NULL, reader, &id1);
    pthread_create(&r2, NULL, reader, &id2);
    pthread_create(&w1, NULL, writer, &id3);

    sleep(5); // run for 5 seconds

    running = false;

    pthread_join(r1, NULL);
    pthread_join(r2, NULL);
    pthread_join(w1, NULL);

    sem_destroy(&sem_lock);
    sem_destroy(&wrt);

    return 0;
}