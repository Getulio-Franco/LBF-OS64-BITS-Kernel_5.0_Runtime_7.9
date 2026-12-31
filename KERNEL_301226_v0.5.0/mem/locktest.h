/* ============================================================================
   LOCKTEST — teste de contencao real dos locks SMP
   
   Corre nos 4 CPUs em simultaneo (BSP + APs), libertado por uma barreira.
   Os APs fazem o teste e VOLTAM a estacionar: nao entram no escalonador.
   
   Teste A: cada CPU aloca LT_PMM_PAGES paginas e procura duplicados no
            seu conjunto. O BSP procura duplicados ENTRE conjuntos.
            Um duplicado = dois CPUs com a mesma pagina fisica.
   Teste B: cada CPU aloca LT_HEAP_BLKS blocos, carimba todos, e so depois
            verifica. Se outro CPU recebeu o mesmo bloco, o carimbo mudou.
   Teste C: ciclos rapidos de alloc/free para forcar corridas.
============================================================================ */
#ifndef LBF_LOCKTEST_H
#define LBF_LOCKTEST_H

#include <stdint.h>

#define LT_MAX_CPUS   16
#define LT_PMM_PAGES  64
#define LT_HEAP_BLKS  32
#define LT_STRESS     400

typedef struct {
    volatile uint32_t done;
    uint32_t err_pmm_dup;      /* duplicados dentro do proprio conjunto */
    uint32_t err_heap_stamp;   /* carimbo corrompido */
    uint32_t err_alloc_fail;
    uint32_t ops;
    uint64_t pmm[LT_PMM_PAGES];
    void*    heap[LT_HEAP_BLKS];
    uint32_t heap_size[LT_HEAP_BLKS];
} lt_slot_t;

void       locktest_init(void);
void       locktest_barrier_wait(void);      /* AP: espera a ordem */
void       locktest_barrier_release(void);   /* BSP: liberta todos */
void       locktest_run(int cpu);
lt_slot_t* locktest_slot(int cpu);
int        locktest_report(int ncpus);       /* 0 = limpo; liberta no fim */

#endif /* LBF_LOCKTEST_H */
