// #ifndef SHELL_H
// #define SHELL_H

// // --- Standard Library Headers ---
// #include <stdio.h>
// #include <stdlib.h>
// #include <string.h>
// #include <unistd.h>
// #include <sys/utsname.h>
// #include <sys/wait.h>
// #include <pwd.h>
// #include <limits.h>
// #include <ctype.h>
// #include <dirent.h>
// #include <sys/stat.h>
// #include <fcntl.h>
// #include <signal.h>
// #include <termios.h> // For terminal control

// // --- Constants ---
// #define MAX_HISTORY 15
// #define MAX_CMD_LEN 4096
// #define MAX_ARGS 64
// #define MAX_JOBS 64
// #define HISTORY_FILE ".shell_history"

// // --- Data Structures ---
// typedef enum { RUNNING, STOPPED } JobState;

// typedef struct {
//     char *args[MAX_ARGS];
//     char *input_file;
//     char *output_file;
//     int append_output;
// } SimpleCommand;

// typedef struct {
//     pid_t pgid; // Process Group ID is more important than PID for jobs
//     char *command_name;
//     int job_id;
//     JobState state;
// } Job;

// // --- Global Variables ---
// extern char SHELL_HOME[PATH_MAX];
// extern char PREV_CWD[PATH_MAX];
// extern char *history[MAX_HISTORY];
// extern int history_count;
// extern int history_start_index;
// extern Job background_jobs[MAX_JOBS];
// extern int bg_job_count;
// extern volatile pid_t foreground_pgid; // Using PGID for foreground job

// // --- Function Prototypes ---
// void display_prompt();
// SimpleCommand** parse_line(char *line, int *num_commands);
// void free_commands(SimpleCommand **commands, int num_commands);
// void do_hop(char *args);
// void do_reveal(char *args);
// void do_log(char *args);
// void do_ping(char *args);
// void do_activities(char *args);
// void do_fg(char *args);
// void do_bg(char *args);
// void load_history();
// void save_history();
// void add_to_history(const char *command);
// int is_intrinsic(const char *command);
// void run_intrinsic(SimpleCommand *command);
// void execute_pipeline(SimpleCommand **commands, int num_commands, int is_background, const char* original_command);
// void execute_command_from_string(char *command_string);
// void check_background_jobs();
// int add_job(pid_t pgid, char *cmd_name, JobState state);
// void remove_job_by_pgid(pid_t pgid);

// #endif // SHELL_H



#ifndef SHELL_H
#define SHELL_H

// --- Standard Library Headers ---
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/utsname.h>
#include <sys/wait.h>
#include <pwd.h>
#include <limits.h>
#include <ctype.h>
#include <dirent.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <signal.h>
#include <termios.h>

// --- Constants ---
#define MAX_HISTORY 15
#define MAX_CMD_LEN 4096
#define MAX_ARGS 64
#define MAX_JOBS 64
#define HISTORY_FILE ".shell_history"

// --- Data Structures ---
typedef enum { RUNNING, STOPPED } JobState;

typedef struct {
    char *args[MAX_ARGS];
    char *input_file;
    char *output_file;
    int append_output;
} SimpleCommand;

typedef struct {
    pid_t pgid;
    char *command_name;
    int job_id;
    JobState state;
} Job;

// --- Global Variable Declarations (using extern) ---
extern char SHELL_HOME[PATH_MAX];
extern char PREV_CWD[PATH_MAX];
extern char *history[MAX_HISTORY];
extern int history_count;
extern int history_start_index;
extern Job background_jobs[MAX_JOBS];
extern int bg_job_count;
extern volatile pid_t foreground_pgid;

// --- Function Prototypes ---
void display_prompt();
SimpleCommand** parse_line(char *line, int *num_commands);
void free_commands(SimpleCommand **commands, int num_commands);
void do_hop(char *args);
void do_reveal(char *args);
void do_log(char *args);
void do_ping(char *args);
void do_activities(char *args);
void do_fg(char *args);
void do_bg(char *args);
void load_history();
void save_history();
void add_to_history(const char *command);
int is_intrinsic(const char *command);
void run_intrinsic(SimpleCommand *command);
void execute_pipeline(SimpleCommand **commands, int num_commands, int is_background, const char* original_command);
void execute_command_from_string(char *command_string);
void check_background_jobs();
int add_job(pid_t pgid, char *cmd_name, JobState state);
void remove_job_by_pgid(pid_t pgid);

#endif // SHELL_H