#include <stdlib.h>
#include <errno.h>
#include <sys/wait.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <string.h>
#include <stdio.h>

#define PORT "3490" // port to receive connections

#define BACKLOG 10 // how many connections are allowed on queue

void sigchld_handler(int s)
{
    (void)s; // just to silence the 'unused parameter' warning.

    /*
        Because waitpid() can overrite errno, we are saving it beforehand.
    */
    int saved_errno = errno;

    /*
        This is just reaping child process as long as there's one. 

        When a child process terminates, the kernel holds some information further. At this moment, the dead process is actually called a zombie process.
        This information will be alive until it is collected by the parent process, which is accomplished by the wait's family of functions. (wait() and waitpid()).
    */
    while(waitpid(-1, NULL, WNOHANG) > 0);

    errno = saved_errno;
}

/*
    Just a generic wrapper to get the internet address independently of ipv4 or ipv6.
*/
void *get_in_addr(struct sockaddr* sa)
{
    if (sa->sa_family == AF_INET)
    {
        return &(((struct sockaddr_in*)sa)->sin_addr);
    }

    return &(((struct sockaddr_in6*)sa)->sin6_addr);
}


int main(void)
{
    int sockfd, new_fd;
    struct addrinfo hints, *servinfo, *p;
    struct sockaddr_storage their_addr;
    socklen_t sin_size;
    struct sigaction sa;
    int yes=1;
    char s[INET6_ADDRSTRLEN];
    int returnValue;

    // Filling the hints for getaddrinfo
    memset(&hints, 0, sizeof hints);

    hints.ai_family = AF_INET; // specify ipv4
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_flags = AI_PASSIVE;

    if ((returnValue = getaddrinfo(NULL, PORT, &hints, &servinfo)) != 0)
    {
        fprintf(stderr, "getaddrinfo: %s\n", gai_strerror(returnValue));
        return 1;
    }
}