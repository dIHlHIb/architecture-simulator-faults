#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef unsigned uns;
typedef int Flag;
typedef unsigned long long Counter;
#define ASSERT(p,x) assert(x)
#define DEBUG_RANGE_COND(x) 0
#define DPRINTF(...) ((void)0)
enum { NUM_CORES=2, L1_ASSOC=4, TRUE=1, FALSE=0, ENABLE_GLOBAL_DEBUG_PRINT=0,
       MAX_STR_LENGTH=256, L1_PART_USE_STALLING=0, L1_SHADOW_ACCESS_STALLING=10,
       L1_SHADOW_STALLING_HIT_POS0=11, L1_SHADOW_ACCESS_DEMAND=0,
       L1_SHADOW_DEMAND_HIT_POS0=1 };
typedef struct {double miss_rates[L1_ASSOC];} Proc_Info;
Proc_Info proc_infos[NUM_CORES];
int stat_mon;
uns new_partition[NUM_CORES], temp_partition[NUM_CORES];
Counter stat_mon_get_count(int mon, uns proc, uns slot) {
    // Total demand accesses followed by hits at stack positions 0 to 3.
    const Counter counts[][5]={{100,0,80,0,0},{100,0,50,0,0}};
    return counts[proc][slot];
}
// @src/memory/cache_part.c|^void measure_miss_curves\(void\) \{|^\}
// @src/memory/cache_part.c|^double get_global_miss_rate\(uns\* partition\) \{|^\}
double (*metric_func)(uns*)=get_global_miss_rate;
// @src/memory/cache_part.c|^void search_bruteforce\(void\) \{|^\}
int main(void) {
    measure_miss_curves();
    for (uns k=1;k<=3;k++) {
        uns ways[]={k,4-k};
        printf("%u + %u ways, score %.0f, misses %u\n",k,4-k,metric_func(ways),
               200-(k>=2?80:0)-(4-k>=2?50:0));
    }
    search_bruteforce();
    printf("chosen %u + %u\n",new_partition[0],new_partition[1]);
}
