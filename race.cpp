#include <iostream>
#include <thread>
using namespace std;

int main(void){
  int counter = 0;
  const int N = 1000000;
  auto increment = [&]() {
    for(int i = 0; i < N; i++) {
      counter++;
    }
  };

  thread t1(increment);
  thread t2(increment);

  t1.join();
  t2.join();

  cout << "final counter : " << counter << endl << " (expected " << 2 * N << ")\n";
  return 0;
}
