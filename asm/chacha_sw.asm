# ChaCha20 encrypt
    LW r20, 16(r0)
    BEQ r20, r0, done
block:
    LW r1, 0(r0)
    LW r2, 1(r0)
    LW r3, 2(r0)
    LW r4, 3(r0)
    LW r5, 4(r0)
    LW r6, 5(r0)
    LW r7, 6(r0)
    LW r8, 7(r0)
    LW r9, 8(r0)
    LW r10, 9(r0)
    LW r11, 10(r0)
    LW r12, 11(r0)
    LW r13, 12(r0)
    LW r14, 13(r0)
    LW r15, 14(r0)
    LW r16, 15(r0)
    ADDI r17, r0, 10
rounds:
    ADD r1,r1,r5
    XOR r13,r13,r1
    ROL r13,r13,16
    ADD r9,r9,r13
    XOR r5,r5,r9
    ROL r5,r5,12
    ADD r1,r1,r5
    XOR r13,r13,r1
    ROL r13,r13,8
    ADD r9,r9,r13
    XOR r5,r5,r9
    ROL r5,r5,7
    ADD r2,r2,r6
    XOR r14,r14,r2
    ROL r14,r14,16
    ADD r10,r10,r14
    XOR r6,r6,r10
    ROL r6,r6,12
    ADD r2,r2,r6
    XOR r14,r14,r2
    ROL r14,r14,8
    ADD r10,r10,r14
    XOR r6,r6,r10
    ROL r6,r6,7
    ADD r3,r3,r7
    XOR r15,r15,r3
    ROL r15,r15,16
    ADD r11,r11,r15
    XOR r7,r7,r11
    ROL r7,r7,12
    ADD r3,r3,r7
    XOR r15,r15,r3
    ROL r15,r15,8
    ADD r11,r11,r15
    XOR r7,r7,r11
    ROL r7,r7,7
    ADD r4,r4,r8
    XOR r16,r16,r4
    ROL r16,r16,16
    ADD r12,r12,r16
    XOR r8,r8,r12
    ROL r8,r8,12
    ADD r4,r4,r8
    XOR r16,r16,r4
    ROL r16,r16,8
    ADD r12,r12,r16
    XOR r8,r8,r12
    ROL r8,r8,7
    ADD r1,r1,r6
    XOR r16,r16,r1
    ROL r16,r16,16
    ADD r11,r11,r16
    XOR r6,r6,r11
    ROL r6,r6,12
    ADD r1,r1,r6
    XOR r16,r16,r1
    ROL r16,r16,8
    ADD r11,r11,r16
    XOR r6,r6,r11
    ROL r6,r6,7
    ADD r2,r2,r7
    XOR r13,r13,r2
    ROL r13,r13,16
    ADD r12,r12,r13
    XOR r7,r7,r12
    ROL r7,r7,12
    ADD r2,r2,r7
    XOR r13,r13,r2
    ROL r13,r13,8
    ADD r12,r12,r13
    XOR r7,r7,r12
    ROL r7,r7,7
    ADD r3,r3,r8
    XOR r14,r14,r3
    ROL r14,r14,16
    ADD r9,r9,r14
    XOR r8,r8,r9
    ROL r8,r8,12
    ADD r3,r3,r8
    XOR r14,r14,r3
    ROL r14,r14,8
    ADD r9,r9,r14
    XOR r8,r8,r9
    ROL r8,r8,7
    ADD r4,r4,r5
    XOR r15,r15,r4
    ROL r15,r15,16
    ADD r10,r10,r15
    XOR r5,r5,r10
    ROL r5,r5,12
    ADD r4,r4,r5
    XOR r15,r15,r4
    ROL r15,r15,8
    ADD r10,r10,r15
    XOR r5,r5,r10
    ROL r5,r5,7
    ADDI r17, r17, -1
    BNE r17, r0, rounds
    LW r19, 0(r0)
    ADD r1, r1, r19
    LW r19, 64(r21)
    XOR r19, r19, r1
    SW r19, 1088(r21)
    LW r19, 1(r0)
    ADD r2, r2, r19
    LW r19, 65(r21)
    XOR r19, r19, r2
    SW r19, 1089(r21)
    LW r19, 2(r0)
    ADD r3, r3, r19
    LW r19, 66(r21)
    XOR r19, r19, r3
    SW r19, 1090(r21)
    LW r19, 3(r0)
    ADD r4, r4, r19
    LW r19, 67(r21)
    XOR r19, r19, r4
    SW r19, 1091(r21)
    LW r19, 4(r0)
    ADD r5, r5, r19
    LW r19, 68(r21)
    XOR r19, r19, r5
    SW r19, 1092(r21)
    LW r19, 5(r0)
    ADD r6, r6, r19
    LW r19, 69(r21)
    XOR r19, r19, r6
    SW r19, 1093(r21)
    LW r19, 6(r0)
    ADD r7, r7, r19
    LW r19, 70(r21)
    XOR r19, r19, r7
    SW r19, 1094(r21)
    LW r19, 7(r0)
    ADD r8, r8, r19
    LW r19, 71(r21)
    XOR r19, r19, r8
    SW r19, 1095(r21)
    LW r19, 8(r0)
    ADD r9, r9, r19
    LW r19, 72(r21)
    XOR r19, r19, r9
    SW r19, 1096(r21)
    LW r19, 9(r0)
    ADD r10, r10, r19
    LW r19, 73(r21)
    XOR r19, r19, r10
    SW r19, 1097(r21)
    LW r19, 10(r0)
    ADD r11, r11, r19
    LW r19, 74(r21)
    XOR r19, r19, r11
    SW r19, 1098(r21)
    LW r19, 11(r0)
    ADD r12, r12, r19
    LW r19, 75(r21)
    XOR r19, r19, r12
    SW r19, 1099(r21)
    LW r19, 12(r0)
    ADD r13, r13, r19
    LW r19, 76(r21)
    XOR r19, r19, r13
    SW r19, 1100(r21)
    LW r19, 13(r0)
    ADD r14, r14, r19
    LW r19, 77(r21)
    XOR r19, r19, r14
    SW r19, 1101(r21)
    LW r19, 14(r0)
    ADD r15, r15, r19
    LW r19, 78(r21)
    XOR r19, r19, r15
    SW r19, 1102(r21)
    LW r19, 15(r0)
    ADD r16, r16, r19
    LW r19, 79(r21)
    XOR r19, r19, r16
    SW r19, 1103(r21)
    LW r19, 12(r0)
    ADDI r19, r19, 1
    SW r19, 12(r0)
    ADDI r21, r21, 16
    ADDI r20, r20, -1
    BNE r20, r0, block
done:
    HALT
