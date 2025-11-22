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

.global r_mhartid

.global w_tp
.global r_tp

.global r_sstatus

.global int_status
.global int_on
.global int_off

.global w_stvec
.global w_mtvec

.global w_sip

.global s_int
.global m_int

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

r_mhartid:
    csrr a0, mhartid
    ret

w_tp:
    mv tp, a0
    ret

r_tp:
    mv a0, tp
    ret

r_sstatus:
    csrr a0, sstatus
    ret

int_status:
    csrr a0, sstatus
    and a0, a0, 0b10
    srli a0, a0, 1
    ret

int_on:
    csrr t0, sstatus
    or t0, t0, 0b10
    csrw sstatus, t0
    ret

int_off:
    csrr t0, sstatus
    and t0, t0, ~0b10
    csrw sstatus, t0
    ret

w_stvec:
    csrw stvec, a0
    ret

w_mtvec:
    csrw mtvec, a0
    ret

w_sip:
    csrw sip, a0
    ret

w_sepc:
    csrw sepc, a0
    ret

r_sepc:
    csrr a0, sepc
    ret

.align 4
s_int:
    addi sp, sp, -256

    sd ra, 0(sp)
    sd sp, 8(sp)
    sd gp, 16(sp)
    sd tp, 24(sp)
    sd t0, 32(sp)
    sd t1, 40(sp)
    sd t2, 48(sp)
    sd s0, 56(sp)
    sd s1, 64(sp)
    sd a0, 72(sp)
    sd a1, 80(sp)
    sd a2, 88(sp)
    sd a3, 96(sp)
    sd a4, 104(sp)
    sd a5, 112(sp)
    sd a6, 120(sp)
    sd a7, 128(sp)
    sd s2, 136(sp)
    sd s3, 144(sp)
    sd s4, 152(sp)
    sd s5, 160(sp)
    sd s6, 168(sp)
    sd s7, 176(sp)
    sd s8, 184(sp)
    sd s9, 192(sp)
    sd s10, 200(sp)
    sd s11, 208(sp)
    sd t3, 216(sp)
    sd t4, 224(sp)
    sd t5, 232(sp)
    sd t6, 240(sp)

    call int_kernel
    
    ld ra, 0(sp)
    ld sp, 8(sp)
    ld gp, 16(sp)
    ld t0, 32(sp)
    ld t1, 40(sp)
    ld t2, 48(sp)
    ld s0, 56(sp)
    ld s1, 64(sp)
    ld a0, 72(sp)
    ld a1, 80(sp)
    ld a2, 88(sp)
    ld a3, 96(sp)
    ld a4, 104(sp)
    ld a5, 112(sp)
    ld a6, 120(sp)
    ld a7, 128(sp)
    ld s2, 136(sp)
    ld s3, 144(sp)
    ld s4, 152(sp)
    ld s5, 160(sp)
    ld s6, 168(sp)
    ld s7, 176(sp)
    ld s8, 184(sp)
    ld s9, 192(sp)
    ld s10, 200(sp)
    ld s11, 208(sp)
    ld t3, 216(sp)
    ld t4, 224(sp)
    ld t5, 232(sp)
    ld t6, 240(sp)

    addi sp, sp, 256

    sret

.align 4
m_int:
    call int_kernel
    mret
