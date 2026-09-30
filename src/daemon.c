#include "daemon.h"

int daemonize(void)
{
    pid_t pid;

    // 1) Set file mode creation mask to 0
    umask(0); // remove file creation mask

    // File creation mask:
    // If umask = 0022, and permissions when creating a file are 0666:
    //   0666
    // - 0022
    // ------
    //   0644

    // 2) Call fork and have the parent exit
    // If pid < 0 - error
    // If pid == 0 - child proccess
    // If pid > 0 - parent proccess

    pid = fork();

    if (pid < 0)
    {
        // fork failed
        syslog(LOG_ERR, "fork() failed.");
        return -1;
    }

    if (pid > 0)
    {
        // parent (exit to kill the parent proccess)
        printf("Hello from parent, I'm gonna die now!\n");
        exit(EXIT_SUCCESS);
    }
    printf("PID: %d\n", getpid());
    printf("Hello from child! :)\n");

    // 3) Call setsid with no argument to detach from current terminal session
    if (setsid() < 0)
    {
        syslog(LOG_ERR, "setsid() failed.");
        return -1;
    }

    // 4) Change working directory to root directory
    if (chdir("/") < 0)
    {
        syslog(LOG_ERR, "chdir - error changing directories.");
        return -1;
    }

    // 5) Close all open file descriptors
    close(STDIN_FILENO);
    close(STDOUT_FILENO);
    close(STDERR_FILENO);

    return 0;
}