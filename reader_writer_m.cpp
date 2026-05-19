#include <iostream>
#include <thread>
#include <mutex>
#include <chrono>

using namespace std;

int readCount = 0;

mutex mtx;
mutex wrt;

void reader(int id)
{
    {
        unique_lock<mutex> lock(mtx);
        readCount++;

        if(readCount == 1)
            wrt.lock();
    }

    cout << "Reader " << id << " is reading" << endl;
    this_thread::sleep_for(chrono::milliseconds(200));

    {
        unique_lock<mutex> lock(mtx);
        readCount--;

        if(readCount == 0)
            wrt.unlock();
    }
}

void writer(int id)
{
    wrt.lock();

    cout << "Writer " << id << " is writing" << endl;
    this_thread::sleep_for(chrono::milliseconds(300));

    wrt.unlock();
}

int main()
{
    thread r1(reader,1);
    thread r2(reader,2);
    thread r3(reader,3);
    thread w1(writer,1);

    r1.join();
    r2.join();
    r3.join();
    w1.join();

    return 0;
}