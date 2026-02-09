#include <condition_variable>
#include <mutex>
#include <thread>
#include <vector>
#include <iostream>

std::mutex m;
std::condition_variable cv;
bool go = false;

void worker(int id) {
    std::unique_lock<std::mutex> lock(m);
    cv.wait(lock, [] { return go; }); // Ждём, пока go станет true
    // Все дошедшие сюда увидят go == true (после захвата мьютекса)
    std::cout << "Worker " << id << " proceeds\n";
}

int main() {
    std::vector<std::thread> pool;
    for (int i = 0; i < 3; ++i)
        pool.emplace_back(worker, i);

    {
        std::lock_guard<std::mutex> lock(m);
        go = true; // Разрешаем всем продолжить
    }

    // Если используем notify_one(), проснётся только один поток,
    // остальные продолжат спать, пока снова не получится notify_*.
    // cv.notify_one();

    // Если используем notify_all(), проснутся все ожидающие потоки.
    cv.notify_all();

    for (auto& t : pool) t.join();
}