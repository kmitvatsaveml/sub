#include "shell.h"

static void execute_simple_command(SimpleCommand *cmd) {
    if (cmd->input_file) {
        int fd_in = open(cmd->input_file, O_RDONLY);
        if (fd_in == -1) { fprintf(stderr, "No such file or directory!\n"); exit(EXIT_FAILURE); }
        if (dup2(fd_in, STDIN_FILENO) == -1) { perror("dup2"); exit(EXIT_FAILURE); }
        close(fd_in);
    }
    if (cmd->output_file) {
        int flags = O_WRONLY|O_CREAT|(cmd->append_output ? O_APPEND : O_TRUNC);
        int fd_out = open(cmd->output_file, flags, 0644);
        if (fd_out == -1) { fprintf(stderr, "Unable to create file for writing\n"); exit(EXIT_FAILURE); }
        if (dup2(fd_out, STDOUT_FILENO) == -1) { perror("dup2"); exit(EXIT_FAILURE); }
        close(fd_out);
    }
    execvp(cmd->args[0], cmd->args);
    fprintf(stderr, "Command not found\n");
    exit(EXIT_FAILURE);
}

void execute_pipeline(SimpleCommand **commands, int num_commands, int is_background, const char* original_command) {
    if (num_commands == 0) return;

    // FIX: Handle redirection for single intrinsic commands
    if (num_commands == 1 && is_intrinsic(commands[0]->args[0])) {
        int saved_stdin = dup(STDIN_FILENO), saved_stdout = dup(STDOUT_FILENO);
        // Temporarily apply redirection for the intrinsic
        if (commands[0]->input_file) { int fd = open(commands[0]->input_file, O_RDONLY); if(fd<0){fprintf(stderr, "No such file or directory!\n");return;} dup2(fd, STDIN_FILENO); close(fd);}
        if (commands[0]->output_file) { int flags = O_WRONLY|O_CREAT|(commands[0]->append_output ? O_APPEND : O_TRUNC); int fd = open(commands[0]->output_file, flags, 0644); if(fd<0){fprintf(stderr, "Unable to create file for writing\n");return;} dup2(fd, STDOUT_FILENO); close(fd);}
        
        run_intrinsic(commands[0]);
        
        // Restore standard I/O
        dup2(saved_stdin, STDIN_FILENO); dup2(saved_stdout, STDOUT_FILENO);
        close(saved_stdin); close(saved_stdout);
        return;
    }

    pid_t pgid = 0;
    int pipe_fds[2], in_fd = STDIN_FILENO;
    pid_t pids[num_commands];
    
    for (int i = 0; i < num_commands; i++) {
        if (i < num_commands - 1) { if (pipe(pipe_fds) < 0) { perror("pipe"); return; }}
        pids[i] = fork();
        if (pids[i] < 0) { perror("fork"); return; }

        if (pids[i] == 0) { // Child
            signal(SIGINT, SIG_DFL); signal(SIGTSTP, SIG_DFL);
            pgid = (pgid == 0) ? getpid() : pgid;
            setpgid(0, pgid);
            if (!is_background) tcsetpgrp(STDIN_FILENO, pgid);
            if (i > 0) { dup2(in_fd, STDIN_FILENO); close(in_fd); }
            if (i < num_commands - 1) { close(pipe_fds[0]); dup2(pipe_fds[1], STDOUT_FILENO); close(pipe_fds[1]); }
            if (is_background && in_fd == STDIN_FILENO) { int fd = open("/dev/null", O_RDONLY); dup2(fd, STDIN_FILENO); close(fd); }
            
            if (is_intrinsic(commands[i]->args[0])) { run_intrinsic(commands[i]); exit(EXIT_SUCCESS); }
            else { execute_simple_command(commands[i]); }
        }
        pgid = (pgid == 0) ? pids[i] : pgid;
        setpgid(pids[i], pgid);
        if (i > 0) close(in_fd);
        if (i < num_commands - 1) { close(pipe_fds[1]); in_fd = pipe_fds[0]; }
    }

    if (is_background) {
        int job_id = add_job(pgid, (char*)original_command, RUNNING);
        printf("[%d] %d\n", job_id, pgid);
    } else {
        foreground_pgid = pgid;
        tcsetpgrp(STDIN_FILENO, pgid);
        for (int i = 0; i < num_commands; i++) {
            int status;
            waitpid(pids[i], &status, WUNTRACED);
            if (WIFSTOPPED(status)) {
                int job_id = add_job(pgid, (char*)original_command, STOPPED);
                printf("\n[%d] Stopped %s\n", job_id, original_command); // FIX: Print suspend message
                break;
            }
        }
        tcsetpgrp(STDIN_FILENO, getpgrp());
        foreground_pgid = 0;
    }
}

// A helper function to execute a command from a string (for 'log execute')
void execute_command_from_string(char *command_string) {
    if (command_string == NULL) return;

    char *line = strdup(command_string);
    if (line == NULL) {
        perror("strdup");
        return;
    }

    int num_commands = 0;
    SimpleCommand **commands = parse_line(line, &num_commands);

    if (num_commands > 0) {
        // Execute the command from log; it's always in the foreground.
        execute_pipeline(commands, num_commands, 0, command_string);
    }

    free_commands(commands, num_commands);
    free(line);
}