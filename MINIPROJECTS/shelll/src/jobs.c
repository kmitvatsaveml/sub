#include "shell.h"

void check_background_jobs() {
    for (int i = 0; i < bg_job_count; i++) {
        int status;
        pid_t result = waitpid(background_jobs[i].pgid, &status, WNOHANG | WUNTRACED | WCONTINUED);
        if (result == background_jobs[i].pgid) {
            if (WIFEXITED(status)) {
                printf("\n%s with pid %d exited normally\n", background_jobs[i].command_name, background_jobs[i].pgid);
                remove_job_by_pgid(background_jobs[i].pgid); i--;
            } else if (WIFSIGNALED(status)) {
                printf("\n%s with pid %d exited abnormally\n", background_jobs[i].command_name, background_jobs[i].pgid);
                remove_job_by_pgid(background_jobs[i].pgid); i--;
            } else if (WIFSTOPPED(status)) {
                background_jobs[i].state = STOPPED;
            } else if (WIFCONTINUED(status)) {
                background_jobs[i].state = RUNNING;
            }
        }
    }
}

int add_job(pid_t pgid, char *cmd_name, JobState state) {
    if (bg_job_count < MAX_JOBS) {
        background_jobs[bg_job_count].pgid = pgid;
        background_jobs[bg_job_count].command_name = strdup(cmd_name);
        background_jobs[bg_job_count].state = state;
        background_jobs[bg_job_count].job_id = bg_job_count > 0 ? background_jobs[bg_job_count - 1].job_id + 1 : 1;
        bg_job_count++;
        return background_jobs[bg_job_count - 1].job_id;
    } else {
        fprintf(stderr, "Shell: Too many background jobs.\n"); return -1;
    }
}

void remove_job_by_pgid(pid_t pgid) {
    int job_index = -1;
    for (int i=0; i < bg_job_count; i++) if (background_jobs[i].pgid == pgid) job_index = i;
    if (job_index != -1) {
        free(background_jobs[job_index].command_name);
        for (int j = job_index; j < bg_job_count - 1; j++) {
            background_jobs[j] = background_jobs[j + 1];
        }
        bg_job_count--;
    }
}