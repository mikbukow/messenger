// C++ program to demonstrate a multiprocessing environment
#include <iostream>
#include <unistd.h>
#include <cstring>
#include <sys/wait.h>
using namespace std;

int main()
{
    int pipefd[2]; // pipefd[0] is read end, pipefd[1] is write end
    if (pipe(pipefd) == -1)
    {
        perror("pipe");
        return 1;
    }

    pid_t pid = fork();

    if (pid < 0)
    {
        perror("fork");
        return 1;
    }

    if (pid == 0)
    {
        // child process: Receiver
        close(pipefd[1]); // close unused write end
        char buffer[128];
        ssize_t count = read(pipefd[0], buffer, sizeof(buffer) - 1);
        if (count >= 0)
        {
            buffer[count] = '\0';
            cout << "Child received: " << buffer << endl;
        }
        else
        {
            perror("read");
        }
        close(pipefd[0]);
    }
    else
    {
        // parent processs: Sender
        close(pipefd[0]);
        const char *msg = "hello from parent";
        write(pipefd[1], msg, strlen(msg));
        close(pipefd[1]);

        wait(NULL);
    }
    return 0;
}
