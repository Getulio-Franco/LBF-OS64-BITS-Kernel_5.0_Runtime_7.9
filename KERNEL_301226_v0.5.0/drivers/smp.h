/* ============================================================================
   SMP — deteccao, arranque dos Application Processors, estado por CPU
   LBF-OS64
   
   ETAPA B (esta implementacao)
   Os APs arrancam, chegam ao C, registam-se e ESTACIONAM em cli;hlt.
   Nao correm o escalonador, nao alocam memoria, nao tocam em drivers.
   O sistema continua a ser single-core do ponto de vista do trabalho.
   
   PORQUÊ ESTACIONAR
   pmm / kmalloc / proc / fat32 ainda nao tem locks. Acordar um AP e
   po-lo a correr o escalonador corromperia o heap no primeiro kmalloc
   simultaneo. A Etapa C so entra depois de:
     1. spinlock no pmm_alloc_block / pmm_free_block
     2. spinlock no kmalloc / kfree
     3. run-queue por CPU + lock no proc.c
     4. TLB shootdown no vmm (IPI APIC_VEC_TLB_SHOOT)
     5. lock no vfs / fat32
============================================================================ */
#ifndef LBF_SMP_H
#define LBF_SMP_H

#include <stdint.h>
#include "../mem/spinlock.h"

#define SMP_MAX_CPUS       16
#define SMP_AP_STACK_SIZE  8192
#define SMP_LOCKTEST   1   /* 1 = corre o teste de contencao no arranque */
/* pagina fisica do trampoline: abaixo de 1 MB, alinhada a 4 KB,
   fora da faixa que o PMM entrega (pmm_init comeca em 0x200000) */
//#define SMP_TRAMP_PHYS     0x8000u
//#define SMP_TRAMP_VECTOR   (SMP_TRAMP_PHYS >> 12)   /* 0x08 */

#define SMP_TRAMP_PHYS     0x6000u
#define SMP_TRAMP_VECTOR   (SMP_TRAMP_PHYS >> 12)   /* 0x06 */

typedef struct {
    /* --- escrito pelo AP, lido pelo BSP --- */
    volatile uint32_t started;        /* 1 = chegou ao C */
    volatile uint32_t parked;         /* 1 = entrou no loop de repouso */
    volatile uint32_t apic_id;
    volatile uint64_t tsc_at_start;
    volatile uint64_t heartbeats;

    /* --- escrito pelo BSP antes do SIPI --- */
    uint32_t cpu_index;
    uint64_t stack_top;

    /* --- Etapa C: escalonador (ainda nao usado) --- */
    void*       current;
    void*       runqueue;
    klock_t  lock;
    uint64_t    ticks;
} smp_percpu_t;

/* sequencia completa da Etapa A: ACPI + LAPIC + I/O APIC.
   Devolve o numero de CPUs encontrados (>=1). Nao acorda ninguem. */
int  smp_init(void);

/* Etapa B: acorda os APs e estaciona-os. Devolve quantos arrancaram. */
int  smp_start_aps(void);

int  smp_cpu_count(void);          /* CPUs no MADT */
int  smp_online_count(void);       /* APs que realmente arrancaram + BSP */
int  smp_cpu_index(void);          /* indice do CPU actual */
int  smp_is_bsp(void);
smp_percpu_t* smp_percpu(int idx);
smp_percpu_t* smp_this(void);

/* chamado pelo trampoline — nao chamar de mais lado nenhum */
void smp_ap_main(uint32_t cpu_index);

void smp_dump(void);

/* caminho rapido do indice de CPU: enquanto so' o BSP corre codigo
   de kernel, devolve o indice dele sem ler o LAPIC (MMIO = VM-exit).
   Desligado enquanto os APs executam qualquer coisa. */
void smp_set_bsp_fast(int on);
int  smp_ipi_selftest(void);

#endif /* LBF_SMP_H */
