/* ============================================================================
   SMP_SCHED - implementacao
   
   sched_switch_done()
     Corre ja' na pilha do processo NOVO, com IF=0 (interrupt gate).
     Faz tres coisas baratas: conta a troca, larga a referencia 'g_prev'
     deste CPU (a pilha antiga ja' nao esta em uso) e limpa a marca de
     "troca em curso". Nao toma locks, nao aloca, nao imprime.
     
     A ordem importa: primeiro larga a referencia, depois marca a troca
     como concluida. Invertido, o reaper podia ver inflight=0 com g_prev
     ainda a apontar para o processo antigo.
   
   smp_syscall()
     O kernel nao e' reentrante em FAT32 / video / drivers. Hoje todo
     o Ring 3 corre no BSP, logo a syscall ja' chega no CPU certo e
     isto e' um passthrough. Se algum dia chegar num AP, recusa e
     avisa UMA vez.
============================================================================ */

#include "drivers/smp_sched.h"
#include "drivers/smp.h"
#include "drivers/video.h"

/* Assinatura confirmada pelo stub ASM: 6 argumentos em
   rdi,rsi,rdx,rcx,r8,r9 e retorno em rax. */
extern uint64_t syscall_handler(uint64_t, uint64_t, uint64_t,
                                uint64_t, uint64_t, uint64_t);

static volatile uint32_t g_inflight[SMP_MAX_CPUS];
static volatile uint64_t g_switches[SMP_MAX_CPUS];
static volatile uint32_t g_off_bsp = 0;

static int cpu_now(void) {
    int c = smp_cpu_index();
    if (c < 0 || c >= SMP_MAX_CPUS) c = 0;
    return c;
}

void sched_switch_begin(void) {
    __atomic_store_n(&g_inflight[cpu_now()], 1u, __ATOMIC_RELEASE);
}

void sched_switch_done(void) {
    int c = cpu_now();
    g_switches[c]++;
    sched_prev_retire(c);                 /* ja estamos na pilha nova */
    __atomic_store_n(&g_inflight[c], 0u, __ATOMIC_RELEASE);
}

int sched_switch_in_flight(void) {
#if SCHED_REAP_GUARD
    for (int i = 0; i < SMP_MAX_CPUS; i++)
        if (__atomic_load_n(&g_inflight[i], __ATOMIC_ACQUIRE)) return 1;
#endif
    return 0;
}

uint64_t sched_switches(int cpu) {
    if (cpu < 0 || cpu >= SMP_MAX_CPUS) return 0;
    return g_switches[cpu];
}

uint32_t smp_syscall_off_bsp(void) {
    return __atomic_load_n(&g_off_bsp, __ATOMIC_RELAXED);
}

uint64_t smp_syscall(uint64_t num, uint64_t a1, uint64_t a2,
                     uint64_t a3, uint64_t a4, uint64_t a5) {
    if (cpu_now() != 0) {
        uint32_t n = __atomic_add_fetch(&g_off_bsp, 1u, __ATOMIC_RELAXED);
        if (n == 1u) {
            vga_print_string("\n[SMP] SYSCALL fora do BSP — recusada. "
                             "Ring 3 so' deve correr no CPU 0.\n", 0, 39);
        }
        return (uint64_t)-1;
    }
    return syscall_handler(num, a1, a2, a3, a4, a5);
}
