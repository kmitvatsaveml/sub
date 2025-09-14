#include "shell.h"

// Frees all memory associated with the parsed command structures.
void free_commands(SimpleCommand **commands, int num_commands) {
    if (!commands) return;
    for (int i = 0; i < num_commands; i++) {
        if (commands[i]) {
            for (int j = 0; commands[i]->args[j] != NULL; j++) {
                free(commands[i]->args[j]);
            }
            if (commands[i]->input_file) free(commands[i]->input_file);
            if (commands[i]->output_file) free(commands[i]->output_file);
            free(commands[i]);
        }
    }
    free(commands);
}

// This parser correctly handles pipes, redirection, and quoted arguments.
SimpleCommand** parse_line(char *line, int *num_commands) {
    *num_commands = 0;
    if (line == NULL || strlen(line) == 0) return NULL;

    SimpleCommand **commands = NULL;
    char *line_copy = strdup(line);
    char *saveptr_pipe;
    
    // First, split the command group by pipes '|'
    char *cmd_str = strtok_r(line_copy, "|", &saveptr_pipe);
    while (cmd_str != NULL) {
        (*num_commands)++;
        commands = realloc(commands, (*num_commands) * sizeof(SimpleCommand *));
        
        SimpleCommand *cmd = calloc(1, sizeof(SimpleCommand));
        int arg_count = 0;
        char *current = cmd_str;

        // Manually parse each command segment for arguments and redirection
        while (*current != '\0') {
            while (isspace(*current)) current++; // Skip leading whitespace
            if (*current == '\0') break;

            // Handle redirection operators (<, >, >>)
            if (*current == '<' || *current == '>') {
                char op[3] = {0};
                op[0] = *current++;
                if (op[0] == '>' && *current == '>') op[1] = *current++;
                
                while (isspace(*current)) current++; // Skip space after operator
                
                char *filename_start = current;
                while (*current != '\0' && !isspace(*current) && !strchr("<>|", *current)) {
                    current++;
                }
                char *filename = strndup(filename_start, current - filename_start);

                if (op[0] == '<') {
                    if (cmd->input_file) free(cmd->input_file);
                    cmd->input_file = filename;
                } else {
                    if (cmd->output_file) free(cmd->output_file);
                    cmd->output_file = filename;
                    cmd->append_output = (op[1] == '>');
                }
                continue;
            }

            // Handle arguments, respecting quotes
            char *arg_start = current;
            int in_quotes = 0;
            while (*current != '\0') {
                if (*current == '"') {
                    in_quotes = !in_quotes;
                    current++;
                    continue;
                }
                if (!in_quotes && isspace(*current)) break;
                current++;
            }
            int len = current - arg_start;
            if (len > 0 && arg_count < MAX_ARGS - 1) {
                char *final_arg = calloc(len + 1, sizeof(char));
                int k = 0;
                // Copy the argument, excluding the quote characters themselves
                for (int j = 0; j < len; j++) {
                    if (arg_start[j] != '"') {
                        final_arg[k++] = arg_start[j];
                    }
                }
                cmd->args[arg_count++] = final_arg;
            }
        }
        cmd->args[arg_count] = NULL;
        commands[*num_commands - 1] = cmd;
        cmd_str = strtok_r(NULL, "|", &saveptr_pipe);
    }
    free(line_copy);
    return commands;
}