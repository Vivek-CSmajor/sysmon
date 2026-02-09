#include <stdio.h>
#include "cpu.h"
#include <string.h>

#define CPUINFO_PATH "/proc/stat"



static void read_cpu_raw(unsigned long long *idle,
                         unsigned long long *total){
        FILE *fp = fopen(CPUINFO_PATH,"r");
        if(!fp) return;

        long long user,nice,system,idle_t,iowait,irq,softirq,steal;
        char cpu[10];
        fscanf(fp,"%s %llu %llu %llu %llu %llu %llu %llu %llu",
           cpu, &user, &nice, &system, &idle_t, &iowait,
           &irq, &softirq, &steal);

        *idle = idle_t+iowait;
        *total = user + nice + system + idle_t + iowait + irq + softirq;

        fclose(fp);
}


void cpu_update(struct cpu_stats *cpu){
	unsigned long long idle;
	unsigned long long total;
	read_cpu_raw(&idle,&total);

	//compute diff deltas
	
	unsigned long long idle_delta = idle - cpu->prev_idle;
	unsigned long long total_delta = total  - cpu->prev_total;

	cpu->usage_percent = 100.0 * (1.0 - (double)idle_delta / total_delta);

	cpu->prev_idle = idle;
	cpu->prev_total = total;
}

void cpu_init(struct cpu_stats *cpu) {
    read_cpu_raw(&cpu->prev_idle, &cpu->prev_total);
    cpu->usage_percent = 0.0;
}




