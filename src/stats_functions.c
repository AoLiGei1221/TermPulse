#include "main.h"

void memory_usage() {
    struct rusage usage;
    if (getrusage(RUSAGE_SELF, &usage) != 0) return;
    printf(" Memory usage: %ld kilobytes\n", usage.ru_maxrss);
}

int get_num_cpu() {
    FILE *f;
    f = fopen("/proc/stat", "r");
    char buff[1024];
    int num = 0;
    while(fscanf(f, "%s", buff) != EOF) {
        if(strstr(buff, "cpu") != NULL)
            num++;
    }
    num = num - 1;
    fclose(f);
    return num;
}

void system_infomation() {
    struct utsname sys_info;
    uname(&sys_info);
    printf("### System Information ###\n");
    printf( "System Name = %s\n", sys_info.sysname);
    printf(" Machine Name = %s\n", sys_info.nodename);
    printf(" Version = %s\n", sys_info.version);
    printf(" Release = %s\n", sys_info.release);
    printf(" Architecture = %s\n", sys_info.machine);
    printf("---------------------------------------\n");
}

User_info* create_node() {
    User_info *new_node = (User_info *)malloc(sizeof(User_info));
    new_node->next = NULL;
    return new_node;
}

void free_list(User_info *head) {
    User_info *current;
    while (head != NULL) {
        current = head;
        head = head->next;
        free(current);
    }
}

User_info* insert_tail(User_info *head, const char *info) {
    User_info *new_node = create_node();
    strncpy(new_node->user_info, info, sizeof(new_node->user_info));
    new_node->user_info[sizeof(new_node->user_info) - 1] = '\0';
    if (!head) return new_node;
    User_info *current = head;
    while (current->next != NULL) {
        current = current->next;
    }
    current->next = new_node;
    return head;
}

User_info* session_users() {
    User_info *head = NULL;
    setutent();
    struct utmp *user;
    while ((user = getutent()) != NULL) {
        if (user->ut_type == USER_PROCESS) {
            char info[1024];
            snprintf(info, sizeof(info), " %-9s       %s (%s)\n",
                user->ut_user, user->ut_line, user->ut_host);
            head = insert_tail(head, info);
        }
    }
    endutent();
    return head;
}

Mem_info memory() {
    Mem_info mem_struct;
    struct sysinfo s_info;
    double MemoryTotal, phy_used, SwapTotal, vir_used;
    int error = sysinfo(&s_info);
    if(error) exit(1);
    MemoryTotal = s_info.totalram / (1024.0 * 1024.0 * 1024.0);
    phy_used = MemoryTotal - s_info.freeram / (1024.0 * 1024.0 * 1024.0);
    SwapTotal = MemoryTotal + s_info.totalswap / (1024.0 * 1024.0 * 1024.0);
    vir_used = phy_used + (s_info.totalswap - s_info.freeswap) / (1024.0 * 1024.0 * 1024.0);
    mem_struct.MemoryTotal = MemoryTotal;
    mem_struct.phy_used = phy_used;
    mem_struct.SwapTotal = SwapTotal;
    mem_struct.vir_used = vir_used;
    return mem_struct;
}

void process_memory_graphic(char mem_graphics[][512], int i_sample, double previous_used, Mem_info mem_struct) {
    double MemoryTotal = mem_struct.MemoryTotal;
    double phy_used = mem_struct.phy_used;
    double SwapTotal = mem_struct.SwapTotal;
    double vir_used = mem_struct.vir_used;
    double difference = 0;
    char sym1[128], sym2[128];
    sym1[0] = '\0';
    sym2[0] = '\0';
    char ooooo[100] = "   ";
    char rest[1024];
    if(i_sample == 0){
        sprintf(rest, "%s|o 0.00 (%.2f)", ooooo, vir_used);
    }
    //positive relative change
    else if(vir_used - previous_used > 0){
        //get the difference
        difference = vir_used - previous_used;
        //to make the difference only two decimal and after two dec all zero
        double temp_diff = (int)((difference * 100) + 0.5) / 100.0;
        //initialize the string that wanna insert
        char temp_res[128] = {'\0'};
        //pos_flag used to indicate the diff is > 0.01 or < 0.01
        int pos_flag = 0;
        //the temp_difference > 0.01, then need to insert
        //copy the the symbol and make the flag to 1 to
        //indicate the diff is > 0.01
        //   -> to divide to two parts 1. diff is big  2. diff is small
        if(temp_diff > 0.01) {
            pos_flag = 1;
            strcpy(sym1, "#");
            strcpy(sym2, "*");
        }
        //if diff is small
        if(pos_flag == 0) {
            strcpy(sym2, "*");
            //strcpy(temp_res, sym2);
            strcat(temp_res, sym2);
        }
        //if the difference is big(>0.01)
        if(pos_flag == 1){
            for(int d = 0; d < temp_diff * 100; d+=1) {
                //strcpy(temp_res, sym1);
                strcat(temp_res, sym1);
            }
            strcat(temp_res, sym2);
        }
        //it is big and after for loop we need to add the ending star
        //if(pos_flag) strcat(temp_res, sym2);
        sprintf(rest, "%s|%s %.2f (%.2f)", ooooo, temp_res, difference, vir_used);
    }
    //negative relative change
    else if(vir_used - previous_used < 0) {
        difference = vir_used - previous_used;
        double temp_diff = (int)((fabs(difference) * 100) + 0.5) / 100.0;
        char tempppp[128] = {'\0'};
        int neg_flag = 0;
        if(fabs(difference) > 0.01) {
            neg_flag = 1;
            strcpy(sym1, ":");
            strcpy(sym2, "@");
        }
        //still have difference but it is really small
        if(difference != 0 && neg_flag == 0) {
            strcpy(sym2, "@");
            strcat(tempppp, sym2);
        }
        //difference is big
        if(neg_flag == 1){
            for(int d = 0; d < temp_diff * 100; d+=1) {
                strcat(tempppp, sym1);
            }
            strcat(tempppp, sym2);
        }
        //it is big and after for loop we need to add the ending star
        sprintf(rest, "%s|%s %.2f (%.2f)", ooooo, tempppp, difference, vir_used);
    } else {
        char cccc[128] = {'\0'};
        sprintf(rest, "%s|%s %.2f (%.2f)", ooooo, cccc, difference, vir_used);
    }
    sprintf(mem_graphics[i_sample], "%.2f GB / %.2f GB  -- %.2f GB / %.2f GB%s",
        phy_used, MemoryTotal, vir_used, SwapTotal, rest);
}

Cpu_info cpu() {
    Cpu_info cpu_struct;
    long int usage, idle, total = 0;
    int index = 1, idx_str = 0;
    FILE *fp;
    char buff[1024], *temp, ch;
    fp = fopen("/proc/stat", "r");
    if(fp == NULL) exit(1);
    while((ch = fgetc(fp)) != EOF){
        if(ch == '\n') {buff[idx_str] = '\0'; break;}
        if (isdigit(ch) != 0) buff[idx_str++] = ch;
        else if(ch == 32) buff[idx_str++] = ch;
        else continue;
    }
    fclose(fp);
    temp = strtok(buff, " ");
    while (temp != NULL) {
        usage = strtol(temp, NULL, 10);
        total = total + usage;
        if (index++ == 4) {
            idle = usage;
        }
        temp = strtok(NULL, " ");
    }
    cpu_struct.idle = idle;
    cpu_struct.total = total;
    return cpu_struct;
}

void user(int user_fd[2]) {
    setutent();
    struct utmp *user;
    while ((user = getutent()) != NULL) {
        if (user -> ut_type == USER_PROCESS) {
            char info[512];
            snprintf(info, sizeof(info), " %-9s       %s (%s)\n", user->ut_user,
                user->ut_line, user->ut_host);
            write(user_fd[1], &info, sizeof(info));
        }
    }
    endutent();
}

