#include <iostream>
#include <thread>
#include <mutex>

using namespace std;

int main(void) {
  int counter = 0;
  const int N = 1000000;
  mutex mu;
  auto increment = [&](){
    for (int i = 0; i < N; i++){
      lock_guard<mutex> lock(mu);
      counter++;
    }
  };

  thread t1(increment);
  thread t2(increment);

  t1.join();
  t2.join();


  cout << "Final counter : " << counter << endl << "(expected " << 2 * N << ")\n";
  return 0;
}
