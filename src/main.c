#include "main.h"

int main(int argc, char **argv) {
    //c
    struct sigaction act_c;
    act_c.sa_handler = c;
    act_c.sa_flags = 0;
    sigemptyset(&act_c.sa_mask);
    if(sigaction(SIGINT, &act_c, NULL) == -1)
        exit(1);
    //z
    sigset_t set;
    sigemptyset(&set);
    sigaddset(&set, SIGTSTP);
    if (sigprocmask(SIG_BLOCK, &set, NULL) < 0) {
        perror("sigprocmask failed");
        return 1;
    }
    int n = 10, delay = 1, first_occur = 1, show_graphics = 0;
    int show_only_system = 0, show_only_user = 0, sequential = 0;
    size_t j = 0;
    for (int i = 1; i < argc; i++) {
        if (strstr(argv[i], "--samples=") != NULL){
            n = strtol(argv[i] + 10, NULL, 10);
            continue;
        }
        else if (strstr(argv[i], "--tdelay=") != NULL){
            delay = strtol(argv[i] + 9, NULL, 10);
            continue;
        }
        else if (strcmp(argv[i], "--sequential") == 0){
            sequential = 1;
            continue;
        }
        else if (strcmp(argv[i], "--graphics") == 0){
            show_graphics = 1;
            continue;
        }
        else if (strcmp(argv[i], "-g") == 0) {
            show_graphics = 1;
            continue;
        }
        else if (strcmp(argv[i], "--user") == 0){
            show_only_user = 1;
            continue;
        }
        else if (strcmp(argv[i], "--system") == 0){
            show_only_system = 1;
            continue;
        }
        while(j < strlen(argv[i])){
            if(isdigit(argv[i][j++]) == 0)
                continue;
        }
        if(first_occur){ n = atoi(argv[i]); first_occur = 0;} 
        else delay = atoi(argv[i]);
    }
    char cpu_graphics[n][512];
    char mem_graphics[n][512];
    for (int i = 0; i < n; i++) {
        cpu_graphics[i][0]  = '\0';
        mem_graphics[i][0] = '\0';
    }
    long int cpu_idle[n], cpu_total[n];
    double mem_previous_used[n];
    int default_flag = !show_only_system && !show_only_user, status;
    pid_t cpu_pid, mem_pid, user_pid;
    for (int i = 0; i < n; i++) {
        //pipe part
        int cpu_fd[2], mem_fd[2], user_fd[2];
        // in any cases, we can create since it is just a chanal, but we need to
        // close them wisely
        if (pipe(mem_fd) < 0 || pipe(cpu_fd) < 0 || pipe(user_fd) < 0) {
            perror("pipe failed");
            exit(1);
        }
        // we need to split cases to avoid redundant child process
        // child process part, we need to fork properly, lazy evaluation
        //1. defualt  2. --system
        if(((default_flag && !show_only_user) || show_only_system) && ((cpu_pid = fork()) == 0)) {
            for (int z = 0; z < 2; z++)
                close(mem_fd[z]), close(user_fd[z]);      
            close(cpu_fd[0]);
            Cpu_info cpu_struct = cpu();
            write(cpu_fd[1], &cpu_struct, sizeof(cpu_struct));
            close(cpu_fd[1]);
            exit(0);
        } else if(cpu_pid < 0) {perror("Fork Failed"); exit(100);}
        // 1. defualt 2. --system
        if(((default_flag && !show_only_user) || show_only_system) && ((mem_pid = fork()) == 0)) {
            for (int z = 0; z < 2; z++)
                close(cpu_fd[z]), close(user_fd[z]);
            close(mem_fd[0]);
            Mem_info mem_struct = memory();
            write(mem_fd[1], &mem_struct, sizeof(mem_struct));
            close(mem_fd[1]);
            exit(0);
        } else if(mem_pid < 0) {perror("Fork Failed"); exit(100);}
        // 1. default 2. --user 
        if((default_flag || show_only_user) && (user_pid = fork()) == 0) {
            for (int z = 0; z < 2; z++)
                close(cpu_fd[z]), close(mem_fd[z]);
            close(user_fd[0]);
            user(user_fd);
            close(user_fd[1]);
            exit(0);
        } else if(user_pid < 0) {perror("Fork Failed"); exit(100);}
        close(mem_fd[1]), close(cpu_fd[1]), close(user_fd[1]);
        //waiting all child process to complete
        // so that we can avoid zombie
        while(wait(&status) > 0){}
        //------------------------

        //------------------------
        Cpu_info read_cpu_struct;
        Mem_info read_mem_struct;
        //read the cpu and process
        double total_usage = 0.0;
        if((default_flag && !show_only_user) || show_only_system) {
            read(cpu_fd[0], &read_cpu_struct, sizeof(read_cpu_struct));
            cpu_idle[i] = read_cpu_struct.idle;   //save the value
            cpu_total[i] = read_cpu_struct.total;   //save the value
            // CPU utilization will be given by following formula
            // I use the same idea formula from quercus
            // I also use this this in A1
            //if it is first sanple,the prev_idle and prev_total are 0
            if(i == 0) {
                total_usage = 100.0 - ((double) (read_cpu_struct.idle) * 100.0 / (double) (read_cpu_struct.total));
            } else { //otherwise, we need to access the previous data
                total_usage = 100.0 - ((double) (cpu_idle[i] - cpu_idle[i - 1]) * 100.0 / (double) (cpu_total[i] - cpu_total[i - 1]));
            }
            if(show_graphics) {
                char iiiii[128] = "         ";
                char bar[1024];
                if (i == 0) strcpy(bar, "|||");
                else {
                    int num = total_usage / 0.77, count = 0;
                    while (count < num) {
                        bar[count++] = '|';
                    }
                    bar[count] = '\0';
                }
                sprintf(cpu_graphics[i], "%s%s %.2lf", iiiii, bar, total_usage);
            }
        }
        //memory and process
        if(((default_flag && !show_only_user) || show_only_system)) {
            read(mem_fd[0], &read_mem_struct, sizeof(read_mem_struct));
            mem_previous_used[i] = read_mem_struct.vir_used;
            if(!show_graphics) {
                sprintf(mem_graphics[i], "%.2f GB / %.2f GB  -- %.2f GB / %.2f GB", read_mem_struct.phy_used,
                    read_mem_struct.MemoryTotal, read_mem_struct.vir_used, read_mem_struct.SwapTotal);
            } else {
                if(i == 0) process_memory_graphic(mem_graphics, i, 0, read_mem_struct); 
                else process_memory_graphic(mem_graphics, i, mem_previous_used[i-1], read_mem_struct);
            }
        }
        //read from the pipe
        User_info *head = NULL;
        if((default_flag || show_only_user)) {
            if(show_only_user || default_flag) {
                char user_info[512];
                ssize_t bytesRead;
                while ((bytesRead = read(user_fd[0], user_info, sizeof(user_info))) > 0) {
                    user_info[bytesRead] = '\0';
                    head = insert_tail(head, user_info);
                }
            }
        }
        //below part is print
        if(!show_only_system && !show_only_user) {
            check_seq(sequential, i);
            display_given_val(sequential, n, delay);
            if(!show_only_system) {
                print_memory(mem_graphics, sequential, i, n);
            }
            display_user_f(!show_only_user, !show_only_system, head);
            free_list(head); // free to avoid memory leaks
            if(show_graphics == 0) {
                if(!show_only_system){
                    printf("Number of cores: %d\n", get_num_cpu());
                    printf(" total cpu use = %.2lf%%\n", total_usage);
                }
            } else {
                printf("Number of cores: %d\n", get_num_cpu());
                printf(" total cpu use = %.2lf%%\n", total_usage);
                print_cpu(cpu_graphics, sequential, i, n);
            }
        } else {
            //other part print
            check_seq(sequential, i);
            display_given_val(sequential, n, delay);
            if(show_only_system) {
                print_memory(mem_graphics, sequential, i, n);
            }
            display_user_f(show_only_user, show_only_system, head);
            free_list(head); // free to avoid memory leaks
            if(show_graphics == 0) {
                if(show_only_system){
                    printf("Number of cores: %d\n", get_num_cpu());
                    for(int d = 0; d < n; d++){
                        printf(" total cpu use = %.2lf%%\n", total_usage);
                        if(d != n - 1){
                            printf("\033[1A");
                        }
                    }
                }
            } else {
                printf("Number of cores: %d\n", get_num_cpu());
                printf(" total cpu use = %.2lf%%\n", total_usage);
                print_cpu(cpu_graphics, sequential, i, n);
            }
        }
        sleep(delay);
    }
    printf("---------------------------------------\n");
    system_infomation();
    return 0;
}