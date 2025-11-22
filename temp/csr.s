.section .text

.global w_mstatus
.global r_mstatus

.global w_mepc
.global r_mepc

.global w_satp
.global r_satp

.global w_medeleg
.global w_mideleg

.global w_sie
.global r_sie

.global w_pmpaddr0
.global w_pmpcfg0

.global w_mhartid
.global r_mhartid

.global w_tp
.global r_tp

.global w_sstatus
.global r_sstatus

.global w_stvec
.global w_mtvec

.global w_sepc
.global r_sepc

w_mstatus:
    csrw mstatus, a0
    ret

r_mstatus:
    csrr a0, mstatus
    ret

w_mepc:
    csrw mepc, a0
    ret

r_mepc:
    csrr a0, mepc
    ret

w_satp:
    csrw satp, a0
    ret

r_satp:
    csrr a0, satp
    ret

w_medeleg:
    csrw medeleg, a0
    ret

w_mideleg:
    csrw mideleg, a0
    ret

w_sie:
    csrw sie, a0
    ret

r_sie:
    csrr a0, sie
    ret

w_pmpaddr0:
    csrw pmpaddr0, a0
    ret

w_pmpcfg0:
    csrw pmpcfg0, a0
    ret

w_mhartid:
    csrr a0, mhartid
    ret

r_mhartid:
    csrr a0, mhartid
    ret

w_tp:
    mv tp, a0
    ret

r_tp:
    mv a0, tp
    ret

w_sstatus:
    csrw sstatus, a0
    ret

r_sstatus:
    csrr a0, sstatus
    ret

w_stvec:
    csrw stvec, a0
    ret

w_mtvec:
    csrw mtvec, a0
    ret

w_sepc:
    csrw sepc, a0
    ret

r_sepc:
    csrr a0, sepc
    ret
