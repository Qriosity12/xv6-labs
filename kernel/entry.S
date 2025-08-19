.section .text
.global _entry
_entry:
        # 设置栈指针
        la sp, stack0
        li a0, 1024*4
        csrr a1, mhartid
        addi a1, a1, 1
        mul a0, a0, a1
        add sp, sp, a0

        # 必须保存调用者寄存器（包括帧指针s0）！
        addi sp, sp, -16
        sd ra, 8(sp)    # 保存返回地址
        sd s0, 0(sp)    # 保存帧指针 <- 关键修复

        # 跳转到start()
        call start

        # 理论上不会执行到这里（start()永不返回）
        ld s0, 0(sp)
        ld ra, 8(sp)
        addi sp, sp, 16

spin:   j spin
