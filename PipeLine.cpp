#include <iostream>
#include <unistd.h>
#include <sys/wait.h>
#include <signal.h>
#include <cstring>
#include <cerrno>

using namespace std;

[[noreturn]] void fail(const string msg) {
    cerr << msg << ": " << strerror(errno) << endl;
    _exit(1);
}

void runChild(int readFd) {
    close(STDIN_FILENO);
    dup2(readFd, STDIN_FILENO);
    close(readFd);
    
    string line;
    if(getline(cin, line))
      cout << "child received : " << line << endl;
    else 
      cout << "child: no input, exiting...\n";

    for (int i = 0; i < 10; i++){
      cout << "child Working..." << i << endl;
      sleep(1);
    }

    cout << "child finished normally.\n";
    _exit(0);
}


int main(void){
  int pipeFd[2];
  if (pipe(pipeFd) == -1)

    fail("pipe() faild");

  pid_t pid = fork();

  if (pid == -1)

    fail("fork() failed");

  if(pid == 0){
    close(pipeFd[1]);
    runChild(pipeFd[0]);
  }

  close(pipeFd[0]);

  const char* msg = "Hello child\n";
  write(pipeFd[1], msg, strlen(msg));
  close(pipeFd[1]);

  cout << "parent: child lifespan = 3 secends\n";
  sleep(3);

  if (kill(pid, 0) == 0) { 

    std::cout << "Parent: child is still alive → killing...\n";
    kill(pid, SIGKILL);

  } else {

    std::cout << "Parent: child already exited normally.\n";

  }

  int status;
  waitpid(pid, &status, 0);

  cout << "Parent: all done.\n";

}