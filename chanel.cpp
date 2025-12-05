#include <iostream>
#include <thread>
#include <queue>
#include <mutex>
#include <condition_variable>

using namespace std;

int main(void){
  const int N = 1000000;

    queue<int> q;
  mutex mu;
  condition_variable cv;
  bool finished = false;

  int counter = 0;

  thread consumer([&](){
      while(true){
        unique_lock<mutex> lock(mu);
        cv.wait(lock, [&](){ return !q.empty() || finished;});

        while(!q.empty()) {
        q.pop();
        counter++;
        }
        if (finished && q.empty())
          break;
      }
      cout << "Finished counter (owner) = " << counter << endl << "(expected : " << 2 * N << ")\n";
      });

    auto worker = [&]() {
      for(int i = 0; i < N; i++) {
        lock_guard<mutex> lock(mu);
        q.push(1);
      }
      cv.notify_one();
    };

    thread t1(worker);
    thread t2(worker);

    t1.join();
    t2.join();
    {
      lock_guard<mutex> lock(mu);
      finished = true;
    }

  cv.notify_one();

  consumer.join();
  return 0;
}