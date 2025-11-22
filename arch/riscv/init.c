#include <csr.h>
#include <mem.h>
#include <pci.h>
#include <stddef.h>

__attribute__ ((aligned(16))) char kernel_stack[NUMCPU*PAGESIZE];

extern void kmain();

void init() {
    uint64_t x = r_mstatus();
    x &= ~(3 << 11);
    x |= 1 << 11;
    w_mstatus(x);

    w_mepc((uint64_t)kmain);
    
    w_satp(0);
    
    w_medeleg(0xffff);
    w_mideleg(0xffff);

    uint64_t y = r_sie();
    y |= (1 << 9) | (1 << 5) | (1 << 1);
    w_sie(y);

    w_pmpaddr0(0x3fffffffffffffull);
    w_pmpcfg0(0xf);

    // w_mtvec((uint64_t) m_int);

    w_tp(r_mhartid());
}
