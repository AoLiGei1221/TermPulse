#include "main.h"

void display_user_f(int flag, int system, User_info* head) {
    if(flag) {
        if(system) {
            printf("---------------------------------------\n");
            printf("### Sessions/users ###\n");
            for(User_info* curr = head; curr != NULL; curr = curr -> next)
                printf("%s", curr -> user_info);
            printf("---------------------------------------\n");
        } else {
            printf("### Sessions/users ###\n");
            for(User_info* curr = head; curr != NULL; curr = curr -> next)
                printf("%s", curr -> user_info);
            printf("---------------------------------------\n");
        }
    }
}

void check_seq(int seq, int iter) {
    if (seq) {
        printf(">>> Iteration %d\n", iter);
        memory_usage();
        printf("---------------------------------------\n");
    } else {
        printf("\x1b[H\x1b[2J");
    }
}

void display_given_val(int seq, int num, int dly) {
    if(!seq) {
        printf("Nbr of samples: %d -- every %d secs\n", num, dly);
        memory_usage();
        printf("---------------------------------------\n");
    }
}

void print_cpu(char cpu_graphics[][512], int sequential, int i, int n) {
    for (int b = 0; b < n; b++) {
        if (!sequential || b == i) {
            printf("%s\n", cpu_graphics[b]);
        } else {
            printf("    \n");
        }
    }
}

void print_memory(char mem_graphics[][512], int sequential, int i, int n) {
    printf("### Memory ### (Phys.Used/Tot -- Virtual Used/Tot)\n");
    for (int k = 0; k < n; k++) {
        if (!sequential || k == i) {
            printf("%s\n", mem_graphics[k]);
        } else {
            printf("    \n");
        }
    }
}