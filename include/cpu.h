#ifndef CPU_H
#define CPU_H

struct cpu_stats{
	unsigned long long prev_idle;
	unsigned long long prev_total;
	double usage_percent;
};

void cpu_init(struct cpu_stats *cpu);
void cpu_update(struct cpu_stats *cpu);

#endif


