.data
first:  .word 0
second: .word 0

.text
.globl main

main:
        # read first integer
        li $v0, 5
        syscall
        sw $v0, first

        # read second integer
        li $v0, 5
        syscall
        sw $v0, second

        # get addresses
        la $t0, first
        la $t1, second

        # find positions of U N I X
        li $t2, 0          # i = 0

find_loop:
        beq $t2, 4, done_find

        lb $t3, 0($t0)

        li $t4, 'U'
        beq $t3, $t4, save_U

        li $t4, 'N'
        beq $t3, $t4, save_N

        li $t4, 'I'
        beq $t3, $t4, save_I

        li $t4, 'X'
        beq $t3, $t4, save_X

next:
        addi $t0, $t0, 1
        addi $t2, $t2, 1
        j find_loop

save_U:
        move $s0, $t2
        j next

save_N:
        move $s1, $t2
        j next

save_I:
        move $s2, $t2
        j next

save_X:
        move $s3, $t2
        j next

done_find:

        # reconstruct result
        la $t1, second
        la $t5, result

        # U
        add $t6, $t1, $s0
        lb $t7, 0($t6)
        sb $t7, 0($t5)

        # N
        add $t6, $t1, $s1
        lb $t7, 0($t6)
        sb $t7, 1($t5)

        # I
        add $t6, $t1, $s2
        lb $t7, 0($t6)
        sb $t7, 2($t5)

        # X
        add $t6, $t1, $s3
        lb $t7, 0($t6)
        sb $t7, 3($t5)

        # print result
        lw $a0, result
        li $v0, 1
        syscall

        #printf("%c",'\n')
        li  $v0, 11        
        li  $a0, '\n'
        syscall

        li $v0, 10
        syscall

.data
result: .word 0