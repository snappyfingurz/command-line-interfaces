#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <string.h>
#include <errno.h>
#include <time.h>

#define MAX_CHILDREN 5
#define TIMEOUT_SEC 10

pid_t children[MAX_CHILDREN];
int child_count = 0;

void handle_sigchld(int sig) {
    int status;
    pid_t pid;
    while ((pid = waitpid(-1, &status, WNOHANG)) > 0) {
        if (WIFEXITED(status)) {
            printf("Child %d exited with status %d\n", pid, WEXITSTATUS(status));
        } else if (WIFSIGNALED(status)) {
            printf("Child %d killed by signal %d\n", pid, WTERMSIG(status));
        }
        for (int i = 0; i < child_count; i++) {
            if (children[i] == pid) {
                children[i] = 0;
                break;
            }
        }
    }
}

void simulate_web_request(int request_id) {
    srand(getpid());
    int work_time = (rand() % 8) + 1;

    printf("Child %d handling request %d (will take %d seconds)\n",
           getpid(), request_id, work_time);

    sleep(work_time);

    if (work_time > 6) {
        printf("Child %d is hanging! (simulating unresponsive process)\n", getpid());
        while (1) {
            sleep(1);
        }
    }

    printf("Child %d finished request %d\n", getpid(), request_id);
    exit(0);
}

void kill_unresponsive_children(time_t *start_times) {
    time_t now = time(NULL);

    for (int i = 0; i < child_count; i++) {
        if (children[i] == 0) continue;

        double elapsed = difftime(now, start_times[i]);
        if (elapsed > TIMEOUT_SEC) {
            printf("Child %d exceeded %d second timeout (%.0f seconds). Sending SIGTERM...\n",
                   children[i], TIMEOUT_SEC, elapsed);

            kill(children[i], SIGTERM);
            sleep(1);

            if (waitpid(children[i], NULL, WNOHANG) == 0) {
                printf("Child %d didn't respond to SIGTERM. Sending SIGKILL...\n",
                       children[i]);
                kill(children[i], SIGKILL);
            }
        }
    }
}

int main() {
    struct sigaction sa;
    memset(&sa, 0, sizeof(sa));
    sa.sa_handler = handle_sigchld;
    sa.sa_flags = SA_RESTART | SA_NOCLDSTOP;
    sigaction(SIGCHLD, &sa, NULL);

    time_t start_times[MAX_CHILDREN];

    printf("Web server simulator started (PID: %d)\n", getpid());
    printf("Spawning %d child processes...\n\n", MAX_CHILDREN);

    for (int i = 0; i < MAX_CHILDREN; i++) {
        pid_t pid = fork();

        if (pid < 0) {
            perror("fork failed");
            exit(1);
        }

        if (pid == 0) {
            simulate_web_request(i + 1);
        }

        children[i] = pid;
        start_times[i] = time(NULL);
        child_count++;
        printf("Parent spawned child %d for request %d\n", pid, i + 1);
    }

    printf("\nMonitoring children...\n\n");

    for (int cycle = 0; cycle < 15; cycle++) {
        sleep(2);

        int active = 0;
        for (int i = 0; i < child_count; i++) {
            if (children[i] != 0) active++;
        }

        printf("[Monitor] Cycle %d: %d active children\n", cycle + 1, active);

        if (active == 0) {
            printf("\nAll children have finished.\n");
            break;
        }

        kill_unresponsive_children(start_times);
    }

    while (waitpid(-1, NULL, WNOHANG) > 0);

    printf("\nServer shutdown complete.\n");
    return 0;
}
