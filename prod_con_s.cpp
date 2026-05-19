#include <iostream>
#include <thread>
#include <semaphore>
#include <queue>

using namespace std;

queue<int> buffer;

std::binary_semaphore sem_mutex(1);
std::counting_semaphore<5> sem_empty(5);
std::counting_semaphore<5> sem_full(0);

void producer()
{
    for(int i = 1; i <= 10; i++)
    {
        sem_empty.acquire();
        sem_mutex.acquire();

        buffer.push(i);
        cout << "Produced: " << i << endl;

        sem_mutex.release();
        sem_full.release();
    }
}

void consumer()
{
    for(int i = 1; i <= 10; i++)
    {
        sem_full.acquire();
        sem_mutex.acquire();

        int item = buffer.front();
        buffer.pop();

        cout << "Consumed: " << item << endl;

        sem_mutex.release();
        sem_empty.release();
    }
}

int main()
{
    thread p(producer);
    thread c(consumer);

    p.join();
    c.join();

    return 0;
}