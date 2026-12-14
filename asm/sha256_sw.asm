# SHA-256
    ADDI r9, r0, 200
    LW r10, 136(r0)
block:
    LW r12, 0(r9)
    SW r12, 0(r0)
    LW r12, 1(r9)
    SW r12, 1(r0)
    LW r12, 2(r9)
    SW r12, 2(r0)
    LW r12, 3(r9)
    SW r12, 3(r0)
    LW r12, 4(r9)
    SW r12, 4(r0)
    LW r12, 5(r9)
    SW r12, 5(r0)
    LW r12, 6(r9)
    SW r12, 6(r0)
    LW r12, 7(r9)
    SW r12, 7(r0)
    LW r12, 8(r9)
    SW r12, 8(r0)
    LW r12, 9(r9)
    SW r12, 9(r0)
    LW r12, 10(r9)
    SW r12, 10(r0)
    LW r12, 11(r9)
    SW r12, 11(r0)
    LW r12, 12(r9)
    SW r12, 12(r0)
    LW r12, 13(r9)
    SW r12, 13(r0)
    LW r12, 14(r9)
    SW r12, 14(r0)
    LW r12, 15(r9)
    SW r12, 15(r0)
    ADDI r11, r0, 16
    ADDI r16, r0, 64
sched:
    LW r12, -2(r11)
    ROL r13, r12, 15
    ROL r18, r12, 13
    XOR r13, r13, r18
    ROL r18, r12, 22
    LUI r17, 63
    ORI r17, r17, 65535
    AND r18, r18, r17
    XOR r13, r13, r18
    LW r12, -15(r11)
    ROL r14, r12, 25
    ROL r18, r12, 14
    XOR r14, r14, r18
    ROL r18, r12, 29
    LUI r17, 8191
    ORI r17, r17, 65535
    AND r18, r18, r17
    XOR r14, r14, r18
    ADD r13, r13, r14
    LW r12, -7(r11)
    ADD r13, r13, r12
    LW r12, -16(r11)
    ADD r13, r13, r12
    SW r13, 0(r11)
    ADDI r11, r11, 1
    BNE r11, r16, sched
    LW r1, 128(r0)
    LW r2, 129(r0)
    LW r3, 130(r0)
    LW r4, 131(r0)
    LW r5, 132(r0)
    LW r6, 133(r0)
    LW r7, 134(r0)
    LW r8, 135(r0)
    ADDI r11, r0, 0
round:
    ROL r12, r5, 26
    ROL r18, r5, 21
    XOR r12, r12, r18
    ROL r18, r5, 7
    XOR r12, r12, r18
    XOR r13, r6, r7
    AND r13, r13, r5
    XOR r13, r13, r7
    ADD r12, r12, r13
    ADD r12, r12, r8
    LW r13, 64(r11)
    ADD r12, r12, r13
    LW r13, 0(r11)
    ADD r12, r12, r13
    ROL r14, r1, 30
    ROL r18, r1, 19
    XOR r14, r14, r18
    ROL r18, r1, 10
    XOR r14, r14, r18
    AND r13, r1, r2
    OR r15, r1, r2
    AND r15, r15, r3
    OR r13, r13, r15
    ADD r14, r14, r13
    ADD r8, r7, r0
    ADD r7, r6, r0
    ADD r6, r5, r0
    ADD r5, r4, r12
    ADD r4, r3, r0
    ADD r3, r2, r0
    ADD r2, r1, r0
    ADD r1, r12, r14
    ADDI r11, r11, 1
    BNE r11, r16, round
    LW r12, 128(r0)
    ADD r12, r12, r1
    SW r12, 128(r0)
    LW r12, 129(r0)
    ADD r12, r12, r2
    SW r12, 129(r0)
    LW r12, 130(r0)
    ADD r12, r12, r3
    SW r12, 130(r0)
    LW r12, 131(r0)
    ADD r12, r12, r4
    SW r12, 131(r0)
    LW r12, 132(r0)
    ADD r12, r12, r5
    SW r12, 132(r0)
    LW r12, 133(r0)
    ADD r12, r12, r6
    SW r12, 133(r0)
    LW r12, 134(r0)
    ADD r12, r12, r7
    SW r12, 134(r0)
    LW r12, 135(r0)
    ADD r12, r12, r8
    SW r12, 135(r0)
    ADDI r9, r9, 16
    ADDI r10, r10, -1
    BNE r10, r0, block
    HALT
