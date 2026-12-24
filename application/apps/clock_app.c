#include "clock_app.h"
#include <time.h>
#include <stdio.h>
void clock_format(char*out,unsigned size){time_t t=time(NULL);struct tm tmv;if(localtime_r(&t,&tmv))strftime(out,size,"%H:%M:%S",&tmv);else snprintf(out,size,"--:--:--");}
