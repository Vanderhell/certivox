#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define TRACE_MAX_FUNCTIONS 128u
#define TRACE_MAX_DEPTH 24u
#define TRACE_HASH_SIZE 256u
typedef struct { uintptr_t address; uint64_t total; uint32_t calls,min,max; } trace_stat;
static trace_stat stats[TRACE_MAX_FUNCTIONS];
static uint16_t hash_table[TRACE_HASH_SIZE];
static uintptr_t active_fn[TRACE_MAX_DEPTH];
static trace_stat *active_stat[TRACE_MAX_DEPTH];
static uint32_t active_start[TRACE_MAX_DEPTH];
static uint32_t used,depth,dropped,skip_depth;
void __attribute__((no_instrument_function)) hw_trace_reset(void){memset(stats,0,sizeof(stats));memset(hash_table,0,sizeof(hash_table));memset(active_fn,0,sizeof(active_fn));memset(active_stat,0,sizeof(active_stat));memset(active_start,0,sizeof(active_start));used=depth=dropped=skip_depth=0u;}
static __attribute__((no_instrument_function)) uint32_t read_cycles(void){uint32_t x;__asm__ volatile("rsr.ccount %0":"=a"(x));return x;}
static __attribute__((no_instrument_function)) trace_stat *find(uintptr_t fn){
    uint32_t b=(uint32_t)((fn>>2)&(TRACE_HASH_SIZE-1u));
    for(uint32_t n=0;n<TRACE_HASH_SIZE;++n){uint16_t i=hash_table[b];if(!i){if(used>=TRACE_MAX_FUNCTIONS){++dropped;return 0;}i=(uint16_t)++used;hash_table[b]=i;stats[i-1u].address=fn;stats[i-1u].min=UINT32_MAX;return &stats[i-1u];}if(stats[i-1u].address==fn)return &stats[i-1u];b=(b+1u)&(TRACE_HASH_SIZE-1u);}++dropped;return 0;
}
void __attribute__((no_instrument_function)) __cyg_profile_func_enter(void *fn,void *caller){(void)caller;if(skip_depth){++skip_depth;return;}if(depth>=TRACE_MAX_DEPTH){++dropped;skip_depth=1u;return;}active_fn[depth]=(uintptr_t)fn;active_stat[depth]=find((uintptr_t)fn);active_start[depth]=read_cycles();++depth;}
void __attribute__((no_instrument_function)) __cyg_profile_func_exit(void *fn,void *caller){(void)caller;uint32_t end=read_cycles();if(skip_depth){--skip_depth;return;}if(!depth){++dropped;return;}--depth;trace_stat*s=active_stat[depth];if(active_fn[depth]!=(uintptr_t)fn){++dropped;return;}if(!s)return;uint32_t d=end-active_start[depth];s->total+=d;++s->calls;if(d<s->min)s->min=d;if(d>s->max)s->max=d;}
void __attribute__((no_instrument_function)) hw_trace_dump(void){uint32_t n=0;for(uint32_t i=0;i<used;++i){trace_stat*s=&stats[i];if(!s->calls)continue;++n;printf("TRACE|%08lx|calls=%lu|mean=%llu|min=%lu|max=%lu\n",(unsigned long)s->address,(unsigned long)s->calls,(unsigned long long)(s->total/s->calls),(unsigned long)s->min,(unsigned long)s->max);}printf("TRACE_SUMMARY|functions=%lu|dropped=%lu\n",(unsigned long)n,(unsigned long)dropped);}
