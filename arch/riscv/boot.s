.option norvc
 
.section .text

.global start
start:
.option push
.option norelax
	la gp, global_pointer
.option pop

    csrw satp, zero

    la sp, kernel_stack
    csrr t0, mhartid
    addi t0, t0, 1
    li t1, 4096
    mul t1, t1, t0
    add sp, sp, t1

    call init

    mret
