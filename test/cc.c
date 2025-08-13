// #include <stdio.h>
// #include <stdlib.h>
// #include <string.h>
// #include <unistd.h>
// #include <sys/wait.h>

// #define MAX_COMMAND_LENGTH 1024
// #define MAX_ARGS 64

// int main() {
//     char command[MAX_COMMAND_LENGTH];
//     char *args[MAX_ARGS];
//     pid_t pid;
//     int status;

//     while (1) {
//         printf("simple_shell> "); // Prompt
//         if (!fgets(command, MAX_COMMAND_LENGTH, stdin)) {
//             break; // Handle EOF (Ctrl+D)
//         }

//         // Remove newline character from input
//         command[strcspn(command, "\n")] = 0;

//         // Tokenize the command and arguments
//         int i = 0;
//         char *token = strtok(command, " ");
//         while (token != NULL && i < MAX_ARGS - 1) {
//             args[i++] = token;
//             token = strtok(NULL, " ");
//         }
//         args[i] = NULL; // Null-terminate the argument list for execvp

//         // Handle 'exit' built-in command
//         if (args[0] != NULL && strcmp(args[0], "exit") == 0) {
//             break;
//         }

//         pid = fork();
//         if (pid == -1) {
//             perror("fork failed");
//             exit(EXIT_FAILURE);
//         } else if (pid == 0) { // Child process
//             execvp(args[0], args);
//             perror("execvp failed"); // Only reached if execvp fails
//             exit(EXIT_FAILURE);
//         } else { // Parent process
//             waitpid(pid, &status, 0);
//         }
//     }

//     return 0;
// }


// minishell_sig.c
// #include <stdio.h>
// #include <stdlib.h>
// #include <string.h>
// #include <unistd.h>
// #include <signal.h>
// #include <sys/wait.h>

// volatile sig_atomic_t g_interrupted = 0;

// void sigint_handler(int sig) {
//     (void)sig;
//     write(1, "\n", 1);
//     g_interrupted = 1;
// }

// int main(void) {
//     char cmd[256];
//     int status;

//     // Handle Ctrl+C
//     signal(SIGINT, sigint_handler);

//     while (1) {
//         g_interrupted = 0;
//         printf("minishell$ ");
//         fflush(stdout);

//         if (!fgets(cmd, sizeof(cmd), stdin)) {
//             printf("exit\n");
//             break;
//         }

//         // Remove trailing newline
//         cmd[strcspn(cmd, "\n")] = 0;

//         // Skip empty input
//         if (cmd[0] == '\0')
//             continue;

//         pid_t pid = fork();
//         if (pid == 0) {
//             // In child
//             signal(SIGINT, SIG_DFL); // Let Ctrl+C kill the child
//             execlp(cmd, cmd, NULL);
//             perror("exec failed");
//             exit(127); // command not found
//         } else if (pid > 0) {
//             waitpid(pid, &status, 0);

//             if (WIFSIGNALED(status)) {
//                 int sig = WTERMSIG(status);
//                 printf("terminated by signal %d\n", sig);
//                 printf("exit code: %d\n", 128 + sig);
//             } else if (WIFEXITED(status)) {
//                 printf("exit code: %d\n", WEXITSTATUS(status));
//             }
//         } else {
//             perror("fork failed");
//         }
//     }
//     return 0;
// }


#include <signal.h>
#include <stdio.h>
#include <unistd.h>

volatile sig_atomic_t g_sig = 0;
int exit_status = 0;

void sig_handler(int sig)
{
    if (sig == SIGINT)
        g_sig = 128 + SIGINT;
    else if ( sig == SIGQUIT)
        g_sig = 128 + SIGQUIT;
    else
        g_sig = 0;
}

int main()
{
    signal(SIGINT, sig_handler);
    signal(SIGQUIT, sig_handler);


    while (1)
    {
        if (g_sig == )
        {
            write(1, "\nCaught Ctrl+C!\n", 16);
            g_ctrl_c = 0; // reset
        }
        write(1, ".", 1);
        sleep(1);
    }
}
