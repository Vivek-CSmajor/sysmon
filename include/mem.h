#ifndef MEM_H
#define MEM_H

// What all does memory module provide? Basics --> Total,available,used,% memory.

struct mem_stats{
	long total_kb;
	long available_kb;
	long used_kb;
	double usage_percent;
};

void mem_update(struct mem_stats *mem);

#endif 
