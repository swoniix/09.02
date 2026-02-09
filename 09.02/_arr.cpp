#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <fstream>

using namespace std;

mutex mtx;
condition_variable cv;
bool ready = false; // сигнальная переменная
int arr[10];

// Поток, который ждёт сигнала
void waitingThread() {
    unique_lock<mutex> lock(mtx);

    cout << "Ожидающий поток: жду сигнал..." << endl;

    // Классический цикл ожидания
    while (!ready) {
        cv.wait(lock);
    }

    cout << "Ожидающий поток: сигнал получен!" << endl;

    ofstream file("File.txt");
    for (int i = 0; i < 10; i++) {
        file << arr[i]+1<< '\t';
    }
    cout << endl;
    file.close();
}

// Поток, который подаёт сигнал
void signalingThread() {
    this_thread::sleep_for(chrono::seconds(1));
    {
        lock_guard<mutex> lk(mtx);
        ifstream file("File.txt");
        cout << "Reading.."<<endl;
        for (int i = 0; i < 10; i++) {
            file >> arr[i];
        }
        ready = true;
        cout << "Сигналящий поток: ready = true!" << endl;
    }
    cv.notify_one();
}
//
int main() {
    setlocale(0, "ru");
    thread t1(waitingThread);
    thread t2(signalingThread);

    t1.join();
    t2.join();

    cout << "Готово." << endl;
    return 0;
}