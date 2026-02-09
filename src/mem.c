//This file reads /proc/meminfo and return values for mem.h i.e. total,available,used,usage_percentage stats

//open file

#include <stdio.h>
#include "mem.h"
#include <string.h>

#define MEMINFO_PATH "/proc/meminfo"

void mem_update(struct mem_stats *mem){
	FILE  *fp = fopen(MEMINFO_PATH,"r");
	if(!fp) return;
	char key[64];long val;char unit[64];
	while(fscanf(fp,"%63s %ld %15s " , key,&val,unit)==3) {
		if(strcmp(key,"MemTotal:") == 0)
			mem->total_kb = val;
		else if (strcmp(key,"MemAvailable:")==0) 
			mem->available_kb = val;
	}
	
	fclose(fp);
	mem->used_kb = mem->total_kb - mem->available_kb;
	mem->usage_percent = (double)mem->used_kb *100.0 / mem->total_kb;
}
















