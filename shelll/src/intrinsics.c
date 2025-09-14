#include "shell.h"


############## LLM Generated Code Begins ##############
// --- STATIC HELPER FUNCTIONS ---
static int compare_strings(const void *a, const void *b) { return strcmp(*(const char **)a, *(const char **)b); }
static Job* find_job_by_id(int job_id) {
    for (int i = 0; i < bg_job_count; i++) if (background_jobs[i].job_id == job_id) return &background_jobs[i];
    return NULL;
}

// --- INTRINSIC COMMANDS ---

void do_hop(char *args) {
    if (args == NULL) { // FIX: Handle crash when no arguments are given
        char current_dir[PATH_MAX]; getcwd(current_dir, sizeof(current_dir));
        if (chdir(SHELL_HOME) == 0) strcpy(PREV_CWD, current_dir);
        return;
    }
    char current_dir[PATH_MAX]; getcwd(current_dir, sizeof(current_dir));
    char temp_args[MAX_CMD_LEN]; strncpy(temp_args, args, MAX_CMD_LEN-1);
    char *saveptr; char *token = strtok_r(temp_args, " \t\n\r", &saveptr);
    if (token == NULL) {
        if (chdir(SHELL_HOME) == 0) strcpy(PREV_CWD, current_dir);
        return;
    }
    while (token != NULL) {
        int r = -1;
        if (strcmp(token, "~")==0) r=chdir(SHELL_HOME); else if (strcmp(token, ".")==0) r=0;
        else if (strcmp(token, "..")==0) r=chdir(".."); else if (strcmp(token, "-")==0) {
            if (strlen(PREV_CWD)==0) { fprintf(stderr, "hop: PREV_CWD not set\n"); r=0; }
            else { printf("%s\n", PREV_CWD); r=chdir(PREV_CWD); }
        } else r=chdir(token);
        if (r==0) { char p[PATH_MAX]; strcpy(p, current_dir); getcwd(current_dir, sizeof(current_dir)); strcpy(PREV_CWD, p); }
        else { fprintf(stderr, "No such directory!\n"); break; }
        token = strtok_r(NULL, " \t\n\r", &saveptr);
    }
}

void do_reveal(char *args) {
    int show_all=0, long_format=0, path_arg_count=0; char path_arg[PATH_MAX]="";
    char temp_args[MAX_CMD_LEN]; strncpy(temp_args, args ? args : "", MAX_CMD_LEN-1);
    char *saveptr; char *token = strtok_r(temp_args, " \t\n\r", &saveptr);
    while (token != NULL) {
        if (token[0] == '-') for (int i=1; token[i]!='\0'; i++) { if(token[i]=='a') show_all=1; else if(token[i]=='l') long_format=1; }
        else { if (path_arg_count++ > 0) { fprintf(stderr, "reveal: Invalid Syntax!\n"); return; } strcpy(path_arg, token); }
        token = strtok_r(NULL, " \t\n\r", &saveptr);
    }
    char target_path[PATH_MAX];
    if (strlen(path_arg)==0) strcpy(target_path, ".");
    else if (strcmp(path_arg, "~")==0) strcpy(target_path, SHELL_HOME);
    else if (strcmp(path_arg, "-")==0) { // FIX: Correctly handle '-'
        if (strlen(PREV_CWD)==0) { fprintf(stderr, "No such directory!\n"); return; }
        strcpy(target_path, PREV_CWD);
    } else strcpy(target_path, path_arg);
    DIR *dir = opendir(target_path);
    if (!dir) { fprintf(stderr, "No such directory!\n"); return; }
    char **entries = NULL; int count = 0; struct dirent *entry;
    while ((entry = readdir(dir))) {
        if (!show_all && entry->d_name[0] == '.') continue;
        entries = realloc(entries, (count + 1) * sizeof(char *)); entries[count++] = strdup(entry->d_name);
    }
    closedir(dir);
    if (count > 0) qsort(entries, count, sizeof(char *), compare_strings);
    for (int i=0; i<count; i++) { if (long_format) printf("%s\n", entries[i]); else printf("%s\t", entries[i]); free(entries[i]); }
    if (count > 0 && !long_format) printf("\n");
    free(entries);
}

void do_log(char *args) {
    char *saveptr;
    char *token = strtok_r(args, " \t\n\r", &saveptr);
    if (token == NULL) {
        for (int i = 0; i < history_count; i++) {
            int index = (history_start_index + i) % MAX_HISTORY;
            printf("%s\n", history[index]);
        }
        return;
    }
    if (strcmp(token, "purge") == 0) {
        for (int i = 0; i < history_count; i++) {
            free(history[(history_start_index + i) % MAX_HISTORY]);
            history[(history_start_index + i) % MAX_HISTORY] = NULL;
        }
        history_count = 0;
        history_start_index = 0;
        FILE *fp = fopen(HISTORY_FILE, "w");
        if (fp != NULL) fclose(fp);
        return;
    }
    if (strcmp(token, "execute") == 0) {
        char *index_str = strtok_r(NULL, " \t\n\r", &saveptr);
        if (index_str == NULL) { fprintf(stderr, "log: Invalid Syntax!\n"); return; }
        int index = atoi(index_str);
        if (index <= 0 || index > history_count) { fprintf(stderr, "log: Invalid history index\n"); return; }
        int history_index = (history_start_index + history_count - index) % MAX_HISTORY;
        execute_command_from_string(history[history_index]);
        return;
    }
    fprintf(stderr, "log: Invalid Syntax!\n");
}

void do_activities(char *args) {
    (void)args;
    Job sorted_jobs[bg_job_count];
    memcpy(sorted_jobs, background_jobs, bg_job_count * sizeof(Job));
    for (int i = 0; i < bg_job_count - 1; i++) {
        for (int j = 0; j < bg_job_count - i - 1; j++) {
            if (strcmp(sorted_jobs[j].command_name, sorted_jobs[j+1].command_name) > 0) {
                Job temp = sorted_jobs[j];
                sorted_jobs[j] = sorted_jobs[j+1];
                sorted_jobs[j+1] = temp;
            }
        }
    }
    for (int i = 0; i < bg_job_count; i++) {
        printf("[%d] : %s - %s\n", sorted_jobs[i].pgid, sorted_jobs[i].command_name,
               sorted_jobs[i].state == RUNNING ? "Running" : "Stopped");
    }
}

void do_ping(char *args) {
    char *saveptr;
    char *pid_str = strtok_r(args, " \t\n\r", &saveptr);
    char *sig_str = strtok_r(NULL, " \t\n\r", &saveptr);
    if (pid_str == NULL || sig_str == NULL) { fprintf(stderr, "ping: Invalid syntax!\n"); return; }
    pid_t pid = atoi(pid_str); int sig = atoi(sig_str);
    if (kill(pid, 0) == -1) { fprintf(stderr, "No such process found\n"); }
    else {
        if (kill(pid, sig % 32) == 0) { printf("Sent signal %d to process with pid %d\n", sig, pid); }
        else { perror("kill"); }
    }
}

void do_fg(char *args) {
    char *saveptr; char *job_id_str = strtok_r(args, " \t\n\r", &saveptr);
    Job *job = NULL;
    if (job_id_str == NULL) { if (bg_job_count > 0) job = &background_jobs[bg_job_count - 1]; }
    else { job = find_job_by_id(atoi(job_id_str)); }
    if (job == NULL) { fprintf(stderr, "fg: No such job\n"); return; }

    printf("%s\n", job->command_name);
    if (job->state == STOPPED) { if (kill(-(job->pgid), SIGCONT) < 0) { perror("kill (SIGCONT)"); return; } }
    
    foreground_pgid = job->pgid;
    tcsetpgrp(STDIN_FILENO, job->pgid);
    
    remove_job_by_pgid(job->pgid);
    
    int status;
    if (waitpid(job->pgid, &status, WUNTRACED) == -1) { perror("waitpid"); }
    
    if (WIFSTOPPED(status)) {
        add_job(job->pgid, job->command_name, STOPPED);
    }

    tcsetpgrp(STDIN_FILENO, getpgrp());
    foreground_pgid = 0;
}

void do_bg(char *args) {
    char *saveptr; char *job_id_str = strtok_r(args, " \t\n\r", &saveptr);
    Job *job = NULL;
    if (job_id_str == NULL) {
        for (int i = bg_job_count - 1; i >= 0; i--) { if (background_jobs[i].state == STOPPED) { job = &background_jobs[i]; break; } }
    } else { job = find_job_by_id(atoi(job_id_str)); }
    if (job == NULL) { fprintf(stderr, "bg: No such job\n"); return; }
    if (job->state == RUNNING) { fprintf(stderr, "bg: Job already running\n"); return; }
    
    if (kill(-(job->pgid), SIGCONT) < 0) { perror("kill (SIGCONT)"); return; }
    job->state = RUNNING;
}

// --- HISTORY FUNCTIONS ---

void load_history() {
    FILE *fp = fopen(HISTORY_FILE, "r");
    if (fp == NULL) return;
    char *line = NULL; size_t len = 0;
    while (getline(&line, &len, fp) != -1) {
        line[strcspn(line, "\n")] = 0;
        add_to_history(line);
    }
    free(line); fclose(fp);
}

void save_history() {
    FILE *fp = fopen(HISTORY_FILE, "w");
    if (fp == NULL) { perror("fopen"); return; }
    for (int i = 0; i < history_count; i++) {
        int index = (history_start_index + i) % MAX_HISTORY;
        fprintf(fp, "%s\n", history[index]);
    }
    fclose(fp);
}

void add_to_history(const char *command) {
    if (command == NULL || strlen(command) == 0) return;
    if (history_count > 0) {
        int last_index = (history_start_index + history_count - 1) % MAX_HISTORY;
        if (strcmp(history[last_index], command) == 0) return;
    }
    if (history_count < MAX_HISTORY) {
        int next_index = (history_start_index + history_count) % MAX_HISTORY;
        history[next_index] = strdup(command);
        history_count++;
    } else {
        free(history[history_start_index]);
        history[history_start_index] = strdup(command);
        history_start_index = (history_start_index + 1) % MAX_HISTORY;
    }
}

// --- INTRINSIC HELPERS ---

int is_intrinsic(const char *command) {
    return command != NULL && (strcmp(command, "hop") == 0 || strcmp(command, "reveal") == 0 || strcmp(command, "log") == 0 ||
           strcmp(command, "ping") == 0 || strcmp(command, "activities") == 0 ||
           strcmp(command, "fg") == 0 || strcmp(command, "bg") == 0);
}

void run_intrinsic(SimpleCommand *command) {
    char args_str[MAX_CMD_LEN] = "";
    for (int i = 1; command->args[i] != NULL; i++) { strcat(args_str, command->args[i]); strcat(args_str, " "); }
    
    if (strcmp(command->args[0], "hop") == 0) do_hop(args_str);
    else if (strcmp(command->args[0], "reveal") == 0) do_reveal(args_str);
    else if (strcmp(command->args[0], "log") == 0) do_log(args_str);
    else if (strcmp(command->args[0], "ping") == 0) do_ping(args_str);
    else if (strcmp(command->args[0], "activities") == 0) do_activities(args_str);
    else if (strcmp(command->args[0], "fg") == 0) do_fg(args_str);
    else if (strcmp(command->args[0], "bg") == 0) do_bg(args_str);
}

############## LLM Generated Code Ends ##############