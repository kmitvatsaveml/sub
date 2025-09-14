// // // #include "shell.h"

// // // // --- Global Variable Definitions ---
// // // char SHELL_HOME[PATH_MAX];
// // // char PREV_CWD[PATH_MAX] = "";
// // // char *history[MAX_HISTORY];
// // // int history_count = 0;
// // // int history_start_index = 0;
// // // Job background_jobs[MAX_JOBS];
// // // int bg_job_count = 0;
// // // volatile pid_t foreground_pgid = 0;

// // // // --- Signal Handlers ---
// // // void sigint_handler(int signo) {
// // //     (void)signo;
// // //     if (foreground_pgid != 0) {
// // //         kill(-foreground_pgid, SIGINT);
// // //     }
// // //     printf("\n");
// // // }

// // // void sigtstp_handler(int signo) {
// // //     (void)signo;
// // //     if (foreground_pgid != 0) {
// // //         kill(-foreground_pgid, SIGTSTP);
// // //     }
// // // }

// // // // Helper to trim whitespace from the end of a string
// // // void trim_trailing_whitespace(char *str) {
// // //     if (!str) return;
// // //     int i = strlen(str) - 1;
// // //     while (i >= 0 && isspace((unsigned char)str[i])) {
// // //         str[i--] = '\0';
// // //     }
// // // }

// // // int main() {
// // //     // --- Setup ---
// // //     signal(SIGINT, sigint_handler);
// // //     signal(SIGTSTP, sigtstp_handler);
// // //     signal(SIGTTIN, SIG_IGN);
// // //     signal(SIGTTOU, SIG_IGN);

// // //     pid_t shell_pgid = getpid();
// // //     setpgid(shell_pgid, shell_pgid);
// // //     tcsetpgrp(STDIN_FILENO, shell_pgid);

// // //     load_history();
// // //     getcwd(SHELL_HOME, sizeof(SHELL_HOME));

// // //     // --- Main Shell Loop ---
// // //     while (1) {
// // //         check_background_jobs();
// // //         display_prompt();

// // //         char *line = NULL;
// // //         size_t len = 0;
// // //         if (getline(&line, &len, stdin) == -1) {
// // //             printf("logout\n");
// // //             for(int i = 0; i < bg_job_count; ++i) {
// // //                 kill(-background_jobs[i].pgid, SIGKILL);
// // //             }
// // //             break; // Exit on Ctrl+D
// // //         }
        
// // //         line[strcspn(line, "\n")] = 0;
// // //         char *original_line_for_history = strdup(line);
// // //         char *line_copy = strdup(line);

// // //         // This loop handles sequential commands separated by ';' or '&'
// // //         char *current_cmd_start = line_copy;
// // //         while (current_cmd_start != NULL && *current_cmd_start != '\0') {
// // //             char *separator = strpbrk(current_cmd_start, ";&");
// // //             int is_background = 0;

// // //             if (separator != NULL) {
// // //                 if (*separator == '&') is_background = 1;
// // //                 *separator = '\0';
// // //             }
// // //             trim_trailing_whitespace(current_cmd_start);
// // //             if (separator == NULL && strlen(current_cmd_start) > 0 && current_cmd_start[strlen(current_cmd_start) - 1] == '&') {
// // //                 is_background = 1;
// // //                 current_cmd_start[strlen(current_cmd_start) - 1] = '\0';
// // //                 trim_trailing_whitespace(current_cmd_start);
// // //             }
            
// // //             if (strlen(current_cmd_start) > 0) {
// // //                  if (strncmp(current_cmd_start, "log", 3) != 0) {
// // //                     add_to_history(original_line_for_history);
// // //                 }
// // //                 int num_commands = 0;
// // //                 SimpleCommand **commands = parse_line(current_cmd_start, &num_commands);
// // //                 if (num_commands > 0) {
// // //                     execute_pipeline(commands, num_commands, is_background, current_cmd_start);
// // //                 }
// // //                 free_commands(commands, num_commands);
// // //             }
            
// // //             if (separator != NULL) {
// // //                 current_cmd_start = separator + 1;
// // //             } else {
// // //                 break;
// // //             }
// // //         }
// // //         free(line_copy);
// // //         free(original_line_for_history);
// // //         free(line);
// // //     }
    
// // //     // --- Cleanup ---
// // //     save_history();
// // //     for(int i = 0; i < history_count; i++) {
// // //         free(history[(history_start_index + i) % MAX_HISTORY]);
// // //     }
// // //     return 0;
// // // }


// // int main() {
// //     // --- Setup ---
// //     signal(SIGINT, sigint_handler);
// //     signal(SIGTSTP, sigtstp_handler);
// //     signal(SIGTTIN, SIG_IGN);
// //     signal(SIGTTOU, SIG_IGN);

// //     pid_t shell_pgid = getpid();
// //     setpgid(shell_pgid, shell_pgid);
// //     tcsetpgrp(STDIN_FILENO, shell_pgid);

// //     load_history();
// //     getcwd(SHELL_HOME, sizeof(SHELL_HOME));

// //     // --- Main Shell Loop ---
// //     while (1) {
// //         check_background_jobs();
// //         display_prompt();

// //         char *line = NULL;
// //         size_t len = 0;
// //         if (getline(&line, &len, stdin) == -1) {
// //             printf("logout\n");
// //             for(int i = 0; i < bg_job_count; ++i) kill(-background_jobs[i].pgid, SIGKILL);
// //             break;
// //         }
        
// //         line[strcspn(line, "\n")] = 0;
        
// //         // FIX: Add entire raw line to history first, if appropriate.
// //         if (strlen(line) > 0 && strncmp(line, "log", 3) != 0) {
// //             add_to_history(line);
// //         }

// //         char *line_copy = strdup(line);
// //         char *saveptr_semicolon;
// //         char *cmd_group = strtok_r(line_copy, ";", &saveptr_semicolon);

// //         while (cmd_group != NULL) {
// //             int is_background = 0;
// //             char* ampersand = strrchr(cmd_group, '&');
// //             if (ampersand && *(ampersand+1) == '\0') {
// //                 is_background = 1;
// //                 *ampersand = '\0';
// //             }
// //             trim_trailing_whitespace(cmd_group);

// //             if (strlen(cmd_group) > 0) {
// //                 int num_commands = 0;
// //                 SimpleCommand **commands = parse_line(cmd_group, &num_commands);
// //                 if (num_commands > 0) {
// //                     execute_pipeline(commands, num_commands, is_background, cmd_group);
// //                 }
// //                 free_commands(commands, num_commands);
// //             }
// //             cmd_group = strtok_r(NULL, ";", &saveptr_semicolon);
// //         }
// //         free(line_copy);
// //         free(line);
// //     }
    
// //     // --- Cleanup ---
// //     save_history();
// //     for(int i = 0; i < history_count; i++) {
// //         free(history[(history_start_index + i) % MAX_HISTORY]);
// //     }
// //     return 0;
// // }


// #include "shell.h"

// // --- Global Variable Definitions ---
// char SHELL_HOME[PATH_MAX];
// char PREV_CWD[PATH_MAX] = "";
// char *history[MAX_HISTORY];
// int history_count = 0;
// int history_start_index = 0;
// Job background_jobs[MAX_JOBS];
// int bg_job_count = 0;
// volatile pid_t foreground_pgid = 0;

// // --- Signal Handlers ---
// void sigint_handler(int signo) {
//     (void)signo;
//     if (foreground_pgid != 0) {
//         kill(-foreground_pgid, SIGINT);
//     }
//     printf("\n");
// }

// void sigtstp_handler(int signo) {
//     (void)signo;
//     if (foreground_pgid != 0) {
//         kill(-foreground_pgid, SIGTSTP);
//     }
// }

// // Helper to trim whitespace from the end of a string
// void trim_trailing_whitespace(char *str) {
//     if (!str) return;
//     int i = strlen(str) - 1;
//     while (i >= 0 && isspace((unsigned char)str[i])) {
//         str[i--] = '\0'; // FIX: Changed '\o' to '\0'
//     }
// }

// int main() {
//     // --- Setup ---
//     signal(SIGINT, sigint_handler);
//     signal(SIGTSTP, sigtstp_handler);
//     signal(SIGTTIN, SIG_IGN);
//     signal(SIGTTOU, SIG_IGN);

//     pid_t shell_pgid = getpid();
//     setpgid(shell_pgid, shell_pgid);
//     tcsetpgrp(STDIN_FILENO, shell_pgid);

//     load_history();
//     getcwd(SHELL_HOME, sizeof(SHELL_HOME));

//     // --- Main Shell Loop ---
//     while (1) {
//         check_background_jobs();
//         display_prompt();

//         char *line = NULL;
//         size_t len = 0;
//         if (getline(&line, &len, stdin) == -1) {
//             printf("logout\n");
//             for(int i = 0; i < bg_job_count; ++i) {
//                 kill(-background_jobs[i].pgid, SIGKILL);
//             }
//             break;
//         }
        
//         line[strcspn(line, "\n")] = 0;
        
//         if (strlen(line) > 0 && strncmp(line, "log", 3) != 0) {
//             add_to_history(line);
//         }

//         char *line_copy = strdup(line);
//         char *saveptr_semicolon;
//         char *cmd_group = strtok_r(line_copy, ";", &saveptr_semicolon);

//         while (cmd_group != NULL) {
//             int is_background = 0;
//             char* ampersand = strrchr(cmd_group, '&');
//             if (ampersand && *(ampersand+1) == '\0') {
//                 is_background = 1;
//                 *ampersand = '\0';
//             }
//             trim_trailing_whitespace(cmd_group);

//             if (strlen(cmd_group) > 0) {
//                 int num_commands = 0;
//                 SimpleCommand **commands = parse_line(cmd_group, &num_commands);
//                 if (num_commands > 0) {
//                     execute_pipeline(commands, num_commands, is_background, cmd_group);
//                 }
//                 free_commands(commands, num_commands);
//             }
//             cmd_group = strtok_r(NULL, ";", &saveptr_semicolon);
//         }
//         free(line_copy);
//         free(line);
//     }
    
//     // --- Cleanup ---
//     save_history();
//     for(int i = 0; i < history_count; i++) {
//         free(history[(history_start_index + i) % MAX_HISTORY]);
//     }
//     return 0;
// }



#include "shell.h"

// --- Global Variable Definitions ---
char SHELL_HOME[PATH_MAX];
char PREV_CWD[PATH_MAX] = "";
char *history[MAX_HISTORY];
int history_count = 0;
int history_start_index = 0;
Job background_jobs[MAX_JOBS];
int bg_job_count = 0;
volatile pid_t foreground_pgid = 0;

// --- Signal Handlers ---
void sigint_handler(int signo) {
    (void)signo;
    if (foreground_pgid != 0) {
        kill(-foreground_pgid, SIGINT);
    }
    printf("\n");
}

void sigtstp_handler(int signo) {
    (void)signo;
    if (foreground_pgid != 0) {
        kill(-foreground_pgid, SIGTSTP);
    }
}

// Helper to trim whitespace from the end of a string
void trim_trailing_whitespace(char *str) {
    if (!str) return;
    int i = strlen(str) - 1;
    while (i >= 0 && isspace((unsigned char)str[i])) {
        str[i--] = '\0';
    }
}

int main() {
    // --- Setup ---
    signal(SIGINT, sigint_handler);
    signal(SIGTSTP, sigtstp_handler);
    signal(SIGTTIN, SIG_IGN);
    signal(SIGTTOU, SIG_IGN);

    pid_t shell_pgid = getpid();
    setpgid(shell_pgid, shell_pgid);
    tcsetpgrp(STDIN_FILENO, shell_pgid);

    load_history();
    getcwd(SHELL_HOME, sizeof(SHELL_HOME));

    // --- Main Shell Loop ---
    while (1) {
        check_background_jobs();
        display_prompt();

        char *line = NULL;
        size_t len = 0;
        if (getline(&line, &len, stdin) == -1) {
            printf("logout\n");
            for(int i = 0; i < bg_job_count; ++i) {
                kill(-background_jobs[i].pgid, SIGKILL);
            }
            break; // Exit on Ctrl+D
        }
        
        line[strcspn(line, "\n")] = 0;
        char *original_line_for_history = strdup(line);
        char *line_copy = strdup(line);

        // This loop handles sequential commands separated by ';' or '&'
        char *current_cmd_start = line_copy;
        while (current_cmd_start != NULL && *current_cmd_start != '\0') {
            char *separator = strpbrk(current_cmd_start, ";&");
            int is_background = 0;

            if (separator != NULL) {
                if (*separator == '&') is_background = 1;
                *separator = '\0';
            }
            trim_trailing_whitespace(current_cmd_start);
            if (separator == NULL && strlen(current_cmd_start) > 0 && current_cmd_start[strlen(current_cmd_start) - 1] == '&') {
                is_background = 1;
                current_cmd_start[strlen(current_cmd_start) - 1] = '\0';
                trim_trailing_whitespace(current_cmd_start);
            }
            
            if (strlen(current_cmd_start) > 0) {
                 if (strncmp(current_cmd_start, "log", 3) != 0) {
                    add_to_history(original_line_for_history);
                }
                int num_commands = 0;
                SimpleCommand **commands = parse_line(current_cmd_start, &num_commands);
                if (num_commands > 0) {
                    execute_pipeline(commands, num_commands, is_background, current_cmd_start);
                }
                free_commands(commands, num_commands);
            }
            
            if (separator != NULL) {
                current_cmd_start = separator + 1;
            } else {
                break;
            }
        }
        free(line_copy);
        free(original_line_for_history);
        free(line);
    }
    
    // --- Cleanup ---
    save_history();
    for(int i = 0; i < history_count; i++) {
        free(history[(history_start_index + i) % MAX_HISTORY]);
    }
    return 0;
}