#include "app.h"
#include "x_p2000.h"
ENTRY u32 entry(u32 e,u32 a){ if(!e) popen(); else if(e==1) ptick(); else if(e==2) return pkey((u32*)a); else pclose(); return 1; }
