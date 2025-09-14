// // #include "shell.h"

// // void display_prompt() {
// //     // Get username
// //     struct passwd *pw = getpwuid(getuid());
// //     if (pw == NULL) {
// //         perror("getpwuid");
// //         return;
// //     }
// //     char *username = pw->pw_name;

// //     // Get system name
// //     char hostname[HOST_NAME_MAX];
// //     if (gethostname(hostname, HOST_NAME_MAX) != 0) {
// //         perror("gethostname");
// //         return;
// //     }

// //     // Get current working directory
// //     char cwd[PATH_MAX];
// //     if (getcwd(cwd, sizeof(cwd)) == NULL) {
// //         perror("getcwd");
// //         return;
// //     }

// //     // Replace shell home path with "~"
// //     char display_path[PATH_MAX];
// //     if (strncmp(cwd, SHELL_HOME, strlen(SHELL_HOME)) == 0) {
// //         snprintf(display_path, PATH_MAX, "~%s", cwd + strlen(SHELL_HOME));
// //     } else {
// //         strncpy(display_path, cwd, PATH_MAX);
// //     }

// //     // Print the prompt
// //     printf("<%s@%s:%s> ", username, hostname, display_path);
// //     fflush(stdout);
// // }

// #include "shell.h"

// void display_prompt() {
//     struct passwd *pw = getpwuid(getuid());
//     char *username = pw ? pw->pw_name : "user";

//     char hostname[HOST_NAME_MAX];
//     gethostname(hostname, HOST_NAME_MAX);

//     char cwd[PATH_MAX];
//     getcwd(cwd, sizeof(cwd));

//     char display_path[PATH_MAX];
//     if (strncmp(cwd, SHELL_HOME, strlen(SHELL_HOME)) == 0) {
//         snprintf(display_path, PATH_MAX, "~%s", cwd + strlen(SHELL_HOME));
//     } else {
//         strncpy(display_path, cwd, PATH_MAX);
//     }

//     printf("<%s@%s:%s> ", username, hostname, display_path);
//     fflush(stdout);
// }


#include "shell.h"

void display_prompt() {
    struct passwd *pw = getpwuid(getuid());
    char *username = pw ? pw->pw_name : "user";

    char hostname[HOST_NAME_MAX];
    gethostname(hostname, HOST_NAME_MAX);

    char cwd[PATH_MAX];
    if (getcwd(cwd, sizeof(cwd)) == NULL) {
        perror("getcwd");
        return;
    }

    char display_path[PATH_MAX];
    // Check if the current directory is within the shell's home directory
    if (strncmp(cwd, SHELL_HOME, strlen(SHELL_HOME)) == 0) {
        // If yes, replace the home path with a tilde '~'
        snprintf(display_path, PATH_MAX, "~%s", cwd + strlen(SHELL_HOME));
    } else {
        // Otherwise, use the full path
        strncpy(display_path, cwd, PATH_MAX);
    }

    printf("<%s@%s:%s> ", username, hostname, display_path);
    fflush(stdout);
}