#include "menu.h"
static const char *items[]={"SYSTEM MONITOR","CLOCK","STOPWATCH","COUNTDOWN","HARDWARE TEST","EXIT"};
int menu_count(void){return 6;}
const char *menu_name(int i){return i>=0&&i<6?items[i]:"";}
