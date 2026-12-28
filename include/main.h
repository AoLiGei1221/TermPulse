#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/resource.h>
#include <sys/utsname.h>
#include <sys/sysinfo.h>
#include <sys/types.h>
#include <utmp.h>
#include <unistd.h>
#include <math.h>
#include <ctype.h>
#include <sys/wait.h>
#include <unistd.h>
#include <sys/wait.h>
#include <signal.h>

#ifndef MAIN_H
#define MAIN_H

typedef struct {
    double MemoryTotal;
    double phy_used;
    double SwapTotal;
    double vir_used;
} Mem_info;

typedef struct cpu_info {
    long int idle;
    long int total;
} Cpu_info;

typedef struct user_info{
    char user_info[1024];
    struct user_info *next;
} User_info;

typedef struct {
    pid_t cpu_pid;
    pid_t mem_pid;
    pid_t user_pid;
} ChildPids;

void memory_usage();
int get_num_cpu();
void system_infomation();
User_info* create_node();
void free_list(User_info *head);
User_info* insert_tail(User_info *head, const char *info);
User_info* session_users();
Mem_info memory();
void process_memory_graphic(char mem_graphics[][512], int i_sample, double previous_used, Mem_info mem_struct);
Cpu_info cpu();
void display_user_f(int flag, int system, User_info* head);
void check_seq(int seq, int iter);
void display_given_val(int seq, int num, int dly);
void print_cpu(char cpu_graphics[][512], int sequential, int i, int n);
void print_memory(char mem_graphics[][512], int sequential, int i, int n);
void c(int signum);
void user(int user_fd[2]);

#endif
