.global lock_mutex
.type lock_mutex, %function
.global release_mutex
.type release_mutex, %function
.ifdef ARMV6M
.cpu cortex-m0plus
.else
.cpu cortex-m4
.endif
.syntax unified
.thumb

.EQU locked,1
.EQU unlocked,0

.ifdef ARMV6M

// ARMv6-M (Cortex-M0/M0+) has no exclusive load/store (LDREX/STREX).
// Test-and-set is done with interrupts masked instead (single core).
lock_mutex:
    MRS     r2, PRIMASK       //; Save current interrupt mask
    CPSID   i
    LDR     r3, [r0]
    CMP     r3, #locked       //; Test if mutex is locked or unlocked
    BEQ     1f                //; Locked - restore mask and retry
    MOVS    r3, #locked
    STR     r3, [r0]          //; Not locked, lock it
    MSR     PRIMASK, r2
    DMB                       //; Required before accessing protected resource
    BX      lr
1:
    MSR     PRIMASK, r2       //; Allow interrupts while waiting
    B       lock_mutex

release_mutex:
    MOVS    r1, #unlocked
    DMB                       //; Required before releasing protected resource
    STR     r1, [r0]          //; Unlock mutex
    BX      lr

.else

lock_mutex:
    ldrex   r2, [r0]
    CMP   r2, locked        //; Test if mutex is locked or unlocked
    BEQ     lock_mutex      //; If locked - wait for it to be released, from 2
    STREX r2, r1, [r0]  //; Not locked, attempt to lock it
    CMP   r2, #1        //; Check if Store-Exclusive failed
    BEQ     lock_mutex           //; Failed - retry from 1
    DMB                   //; Required before accessing protected resource
    BX      lr

release_mutex:
    ldr r1, =unlocked
    DMB                   //; Required before releasing protected resource
    STR     r1, [r0]      //; Unlock mutex
    BX      lr

.endif
