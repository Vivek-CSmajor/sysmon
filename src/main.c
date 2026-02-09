#include<stdio.h>
#include <unistd.h>
#include "mem.h"
#include <time.h> 
#include <cpu.h>
#include <termios.h>

int main(){
	struct termios oldt,newt;

	tcgetattr(STDIN_FILENO, &oldt);
	newt = oldt;

	newt.c_lflag &= ~(ICANON | ECHO);

	newt.c_cc[VMIN] = 0;
	newt.c_cc[VTIME] = 0;
	tcsetattr(STDIN_FILENO, TCSANOW, &newt);
       struct mem_stats mem;
       int counter =0;
       
       struct cpu_stats cpu;
              cpu_init(&cpu);
       while(1){
	       char ch;
       if(read(STDIN_FILENO,&ch,1)==1){
	       if(ch == 'q') break;
       }
	       printf("\033[2J\033[H");
	       printf("%d", counter);
               counter++;
	       struct tm *tm_info;
               time_t now;
               time(&now);
               tm_info = localtime(&now);
               char timebuf[16];
               strftime(timebuf,sizeof(timebuf), "%H:%M:%S", tm_info);
               printf("Time : %s\n",timebuf);
	       mem_update(&mem);
	       cpu_update(&cpu);
		printf("CPU: %.2f %%\n", cpu.usage_percent);
		printf("MEM: %.2f %% (%ld / %ld MB)\n",
       			mem.usage_percent,
       			mem.used_kb / 1024,
       			mem.total_kb / 1024);
	       sleep(2);
       }
       tcsetattr(STDIN_FILENO,TCSANOW,&oldt);
}



