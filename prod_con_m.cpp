#include <iostream>
#include <thread>
#include <mutex>
#include <queue>
#include <chrono>

using namespace std;

queue<int> buffer;
mutex mtx;
const int MAX = 5;

void producer()
{
    for(int i = 1; i <= 10; i++)
    {
        while(true)
        {
            unique_lock<mutex> lock(mtx);

            if(buffer.size() < MAX)
            {
                buffer.push(i);
                cout << "Produced: " << i << endl;
                break;
            }

            lock.unlock();
            this_thread::sleep_for(chrono::milliseconds(100));
        }

        this_thread::sleep_for(chrono::milliseconds(200));
    }
}

void consumer()
{
    for(int i = 1; i <= 10; i++)
    {
        while(true)
        {
            unique_lock<mutex> lock(mtx);

            if(!buffer.empty())
            {
                int item = buffer.front();
                buffer.pop();
                cout << "Consumed: " << item << endl;
                break;
            }

            lock.unlock();
            this_thread::sleep_for(chrono::milliseconds(100));
        }

        this_thread::sleep_for(chrono::milliseconds(300));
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