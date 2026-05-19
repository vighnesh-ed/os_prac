#include <iostream>
#include <thread>
#include <mutex>

using namespace std;

mutex chopstick[5];

void philosopher(int id)
{
    if (id == 4) 
    {
        chopstick[(id + 1) % 5].lock();
        chopstick[id].lock();
    }
    else
    {
        chopstick[id].lock();
        chopstick[(id + 1) % 5].lock();
    }

    cout << "Philosopher " << id << " is eating" << endl;

    chopstick[id].unlock();
    chopstick[(id + 1) % 5].unlock();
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