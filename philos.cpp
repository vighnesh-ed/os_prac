#include <iostream>
#include <thread>
#include <semaphore>
#include <mutex>

using namespace std;

mutex chopstick[5];

counting_semaphore<5> room(4);

void philosopher(int id)
{
    room.acquire(); 

    chopstick[id].lock();
    chopstick[(id + 1) % 5].lock();

    cout << "Philosopher " << id << " is eating" << endl;

    chopstick[id].unlock();
    chopstick[(id + 1) % 5].unlock();

    room.release(); 
}

int main()
{
    thread p[5];

    for(int i = 0; i < 5; i++)
        p[i] = thread(philosopher, i);

    for(int i = 0; i < 5; i++)
        p[i].join();

    return 0;
}