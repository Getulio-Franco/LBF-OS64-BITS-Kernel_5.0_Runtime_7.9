/* ============================================================================
   LOCKTEST — implementacao
   
   Tudo estatico: o teste do heap NAO pode usar o heap para guardar os
   seus proprios resultados.
============================================================================ */
#include "locktest.h"
#include "spinlock.h"
#include "heap.h"
#include "pmm.h"
#include "../drivers/video.h"

static lt_slot_t g_lt[LT_MAX_CPUS];
static volatile uint32_t g_go = 0;

/* ---------------------------------------------------------------------------
   HELPERS DE IMPRESSAO (so o BSP imprime, no report)
--------------------------------------------------------------------------- */
static void lt_s(const char* s){ vga_print_string((char*)s, 0, 39); }
static void lt_n(uint64_t v){
    char t[24]; int n=0; char b[24];
    if(v==0){ lt_s("0"); return; }
    while(v>0 && n<23){ t[n++]=(char)('0'+(v%10)); v/=10; }
    int i=0; while(n>0 && i<23) b[i++]=t[--n];
    b[i]='\0'; lt_s(b);
}

/* ---------------------------------------------------------------------------
   INIT / BARREIRA
--------------------------------------------------------------------------- */
void locktest_init(void){
    for(int i=0;i<LT_MAX_CPUS;i++){
        g_lt[i].done = 0;
        g_lt[i].err_pmm_dup = 0;
        g_lt[i].err_heap_stamp = 0;
        g_lt[i].err_alloc_fail = 0;
        g_lt[i].ops = 0;
        for(int k=0;k<LT_PMM_PAGES;k++) g_lt[i].pmm[k]=0;
        for(int k=0;k<LT_HEAP_BLKS;k++){
            g_lt[i].heap[k]=0;
            g_lt[i].heap_size[k]=0;
        }
    }
    __atomic_store_n(&g_go, 0u, __ATOMIC_RELEASE);
}

void locktest_barrier_wait(void){
    while(!__atomic_load_n(&g_go, __ATOMIC_ACQUIRE)) klock_relax();
}
void locktest_barrier_release(void){
    __atomic_store_n(&g_go, 1u, __ATOMIC_RELEASE);
}

lt_slot_t* locktest_slot(int cpu){
    if(cpu < 0 || cpu >= LT_MAX_CPUS) return 0;
    return &g_lt[cpu];
}

/* carimbo: assinatura + cpu + indice do bloco */
static inline uint32_t stamp_of(int cpu,int k){
    return 0xA5000000u | ((uint32_t)cpu << 16) | (uint32_t)k;
}

/* ---------------------------------------------------------------------------
   O TESTE — corre em TODOS os CPUs, em simultaneo
--------------------------------------------------------------------------- */
void locktest_run(int cpu){
    lt_slot_t* s = locktest_slot(cpu);
    if(!s) return;

    /* ---- A: exclusividade do PMM ---- */
    for(int k=0;k<LT_PMM_PAGES;k++){
        void* p = pmm_alloc_block();
        s->pmm[k] = (uint64_t)(uintptr_t)p;
        if(!p) s->err_alloc_fail++;
        s->ops++;
    }
    for(int a=0;a<LT_PMM_PAGES;a++){
        if(!s->pmm[a]) continue;
        for(int b=a+1;b<LT_PMM_PAGES;b++)
            if(s->pmm[a] == s->pmm[b]) s->err_pmm_dup++;
    }

    /* ---- B: carimbos no heap (alocar TODOS, depois verificar) ---- */
    for(int k=0;k<LT_HEAP_BLKS;k++){
        uint32_t sz = 64u + (uint32_t)((cpu*37 + k*53) % 512);
        void* p = kmalloc((size_t)sz);
        s->heap[k] = p;
        s->heap_size[k] = sz;
        if(!p){ s->err_alloc_fail++; continue; }
        uint32_t* w = (uint32_t*)p;
        uint32_t st = stamp_of(cpu,k);
        for(uint32_t j=0;j<sz/4u;j++) w[j] = st ^ (j*2654435761u);
        s->ops++;
    }
    klock_mb();
    for(int k=0;k<LT_HEAP_BLKS;k++){
        if(!s->heap[k]) continue;
        uint32_t* w = (uint32_t*)s->heap[k];
        uint32_t st = stamp_of(cpu,k);
        for(uint32_t j=0;j<s->heap_size[k]/4u;j++){
            if(w[j] != (st ^ (j*2654435761u))){
                s->err_heap_stamp++;
                break;
            }
        }
    }

    /* ---- C: stress alloc/free ---- */
    for(int it=0;it<LT_STRESS;it++){
        uint32_t sz = 32u + (uint32_t)((it*79 + cpu*13) % 1024);
        void* p = kmalloc((size_t)sz);
        if(p){
            uint32_t marca = 0xDEADBEEFu ^ (uint32_t)it;
            ((uint32_t*)p)[0] = marca;
            klock_barrier();
            if(((uint32_t*)p)[0] != marca) s->err_heap_stamp++;
            kfree(p);
        } else s->err_alloc_fail++;

        void* pg = pmm_alloc_block();
        if(pg) pmm_free_block(pg);
        else   s->err_alloc_fail++;

        s->ops += 2;
    }

    klock_mb();
    __atomic_store_n(&s->done, 1u, __ATOMIC_RELEASE);
}

/* ---------------------------------------------------------------------------
   REPORT — so o BSP, depois de todos os done.
   Verifica duplicados ENTRE CPUs e liberta tudo.
--------------------------------------------------------------------------- */
int locktest_report(int ncpus){
    if(ncpus > LT_MAX_CPUS) ncpus = LT_MAX_CPUS;

    int cross = 0;
    for(int a=0;a<ncpus;a++){
        for(int i=0;i<LT_PMM_PAGES;i++){
            if(!g_lt[a].pmm[i]) continue;
            for(int b=a+1;b<ncpus;b++)
                for(int j=0;j<LT_PMM_PAGES;j++)
                    if(g_lt[a].pmm[i] == g_lt[b].pmm[j]) cross++;
        }
    }

    uint32_t dup=0, stamp=0, falha=0, ops=0;
    for(int i=0;i<ncpus;i++){
        dup   += g_lt[i].err_pmm_dup;
        stamp += g_lt[i].err_heap_stamp;
        falha += g_lt[i].err_alloc_fail;
        ops   += g_lt[i].ops;
    }

    lt_s("\n[LOCKTEST] ==== contencao real, ");
    lt_n((uint64_t)ncpus); lt_s(" CPUs ====\n");
    lt_s("[LOCKTEST] operacoes: "); lt_n(ops); lt_s("\n");
    for(int i=0;i<ncpus;i++){
        lt_s("  CPU "); lt_n((uint64_t)i);
        lt_s("  ops="); lt_n(g_lt[i].ops);
        lt_s("  dup="); lt_n(g_lt[i].err_pmm_dup);
        lt_s("  carimbo="); lt_n(g_lt[i].err_heap_stamp);
        lt_s("  falhas="); lt_n(g_lt[i].err_alloc_fail);
        lt_s("\n");
    }
    lt_s("[LOCKTEST] paginas iguais entre CPUs: "); lt_n((uint64_t)cross); lt_s("\n");

    /* liberta o que ficou retido nos testes A e B */
    for(int i=0;i<ncpus;i++){
        for(int k=0;k<LT_PMM_PAGES;k++)
            if(g_lt[i].pmm[k]) pmm_free_block((void*)(uintptr_t)g_lt[i].pmm[k]);
        for(int k=0;k<LT_HEAP_BLKS;k++)
            if(g_lt[i].heap[k]) kfree(g_lt[i].heap[k]);
    }

    int erros = cross + (int)dup + (int)stamp;
    if(erros == 0){
        lt_s("[LOCKTEST] LIMPO — os locks aguentaram contencao real.\n");
        lt_s("[LOCKTEST] ================================\n\n");
    } else {
        lt_s("[LOCKTEST] >>> "); lt_n((uint64_t)erros);
        lt_s(" ERROS. NAO avancar para o escalonador multi-core.\n");
        lt_s("[LOCKTEST] ================================\n\n");
    }
    return erros;
}
