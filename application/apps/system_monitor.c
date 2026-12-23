#include "system_monitor.h"
#include <stdio.h>
#include <string.h>
void monitor_read(unsigned *cpu,unsigned *mem){*cpu=0;*mem=0;
#ifdef M5_PI
FILE*f=fopen("/proc/meminfo","r");if(f){char key[64];unsigned long total=0,avail=0;while(fscanf(f,"%63s %lu kB",key,&avail)==2){if(!strcmp(key,"MemTotal:"))total=avail;else if(!strcmp(key,"MemAvailable:")){*mem=total?(unsigned)((total-avail)*100/total):0;break;}}fclose(f);}f=fopen("/proc/stat","r");if(f){unsigned long u,n,s,id,io,irq,soft; if(fscanf(f,"cpu %lu %lu %lu %lu %lu %lu %lu",&u,&n,&s,&id,&io,&irq,&soft)==7){unsigned long all=u+n+s+id+io+irq+soft;*cpu=all? (unsigned)((all-id)*100/all):0;}fclose(f);}
#else
*cpu=23;*mem=41;
#endif
}
