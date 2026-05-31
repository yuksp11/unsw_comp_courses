# COMP1521 20T3 final exam Q9 starter code

# MIPS below implements C function main
# do not change the MIPS

# int main(void) {
#     int size;
#     scanf("%d", &size);
#     int array[size];
#     read_array(size, array);
#     sort(size, array);
#     print_array(size, array);
# }

# register $s0 used for variable size
# register $s1 used for address of array
# register $t0 used for temporary calculations

main:
    addi $sp, $sp, -12    # save registers on stack
    sw   $ra, 12($sp)
    sw   $s0, 8($sp)
    sw   $s1, 4($sp)

    li   $v0, 5         # scanf("%d", &size);
    syscall
    move $s0, $v0

    mul  $t0, $s0, 4    #  allocate space for array
    sub  $sp, $sp, $t0
    addi $s1, $sp, 4

    move $a0, $s0       # read_array(size, array);
    move $a1, $s1
    jal read_array

    move $a0, $s0       # sort(size, array);
    move $a1, $s1
    jal sort

    move $a0, $s0       # print_array(size, array);
    move $a1, $s1
    jal print_array

    mul  $t0, $s0, 4    # deallocate space for array
    add  $sp, $sp, $t0

    lw   $ra, 12($sp)
    lw   $s0, 8($sp)
    lw   $s1, 4($sp)
    addi $sp, $sp, 12

    li   $v0, 0
    jr   $ra


# DO NOT CHANGE CODE ABOVE HERE


# The MIPS you write below should implement the C function sort

# void sort(int n, int a[]) {
#     if (n > 1) {
#       int p = partition(n, a);
#       sort(p, a);
#       sort(n - (p + 1), a + p + 1);
#     }
# }

sort:

sort_prologue:
    begin
    push    $ra
    push    $s0
    push    $s1
    push    $s2
    move    $s0, $a0    # int n
    move    $s1, $a1    # int a[]

sort_body:
    ble     $s0, 1, sort_epilogue

    jal     partition
    
    move    $s2, $v0    # int p
    move    $a0, $s2
    move    $a1, $s1
    
    jal     sort

    # n - (p + 1)
    add     $t1, $s2, 1
    sub     $t1, $s0, $t1
    move    $a0, $t1

    # a + p + 1
    # base_address of a + (p + 1) * 4
    add     $a1, $s2, 1
    mul     $a1, $a1, 4
    add     $a1, $s1, $a1

    jal     sort

sort_epilogue:
    pop     $s2
    pop     $s1
    pop     $s0
    pop     $ra
    end
    jr      $ra


# The MIPS you write below should implement the C function partition

# int partition(int n, int a[]) {
#     int pivot_value = a[n - 1];
#     int i = 0;
#     for (int j = 0; j < n; j++) {
#         if (a[j] < pivot_value) {
#           swap(&a[i], &a[j]);
#           i = i + 1;
#         }
#     }
#   swap(&a[i], &a[n - 1]);
#   return i;
# }

partition:

partition_prologue:
    begin
    push    $ra
    push    $s0
    push    $s1
    move    $s0, $a0    # int n
    move    $s1, $a1    # int a[]
    push    $s2
    push    $s3
    push    $s4

partition_body:
    mul     $t0, $s0, 4
    add     $t1, $t0, $s1
    lw      $t2, -4($t1)    # int pivot_value = a[n - 1];

    move    $s2, $t2

    li      $s3, 0     # i
    li      $s4, 0     # j

loop:
    bge     $s4, $s0, end    

if_cond:
    mul     $t5, $s4, 4
    add     $t5, $t5, $s1   # a[j] 
    lw      $t6, ($t5)

    bge     $t6, $s2, loop_iter

    mul     $t7, $s3, 4 
    add     $t7, $t7, $s1   # a[i]

    move    $a0, $t7
    move    $a1, $t5

    jal     swap

    addi    $s3, $s3, 1     # i++;

loop_iter:
    addi    $s4, $s4, 1     # j++;
    j       loop

end:
    mul     $t7, $s3, 4 
    add     $t7, $t7, $s1   # a[i]

    add     $t0, $s0, -1
    mul     $t0, $t0, 4
    add     $t1, $t0, $s1   # a[n - 1];

    move    $a0, $t7
    move    $a1, $t1

    jal     swap

    move    $v0, $s3

partition_epilogue:
    pop     $s4
    pop     $s3
    pop     $s2
    pop     $s1
    pop     $s0
    pop     $ra
    end
    jr      $ra




# The MIPS you write below should implement the C function swap

# void swap(int *x, int *y) {
#   int temp = *x;
#   *x = *y;
#   addu $5, $0, $17*y = temp;
# }
#

swap:

    lw  $t0, ($a0)  # int *x
    lw  $t1, ($a1)  # int y*

    sw  $t1, ($a0)
    sw  $t0, ($a1)

    jr $ra


# DO NOT CHANGE CODE BELOW HERE


# MIPS below implements C function read_array
# do not change this MIPS code

# void read_array(int rows, int cols, int a[rows][cols]) {
#     for (int r = 0; r < rows; r++) {
#         for (int c = 0; c < cols; c++) {
#             scanf("%d", &a[r][c]);
#         }
#     }
# }

# register $a0 n
# register $a1 a

# register $t0 used for variable i
# register $t1 used to save n
# register $t2 used for temporary calculation

read_array:
    move $t1, $a0
    li   $t0, 0
ra_loop:
    bge  $t0, $t1, ra_end
    mul  $t2, $t0, 4
    add  $t2, $t2, $a1
    move $a0, $t2
    li   $v0, 5
    syscall
    sw   $v0, ($t2)
    addi $t0, $t0, 1
    j    ra_loop
ra_end:
    jr $ra


# MIPS below implements C function print_array
# do not change this MIPS code

# void print_array(int rows, int cols, int a[rows][cols]) {
#     for (int r = 0; r < rows; r++) {
#         for (int c = 0; c < cols; c++) {
#             printf("%d ", a[r][c]);
#         }
#         printf("\n");
#     }
# }

# register $a0 n
# register $a1 a

# register $t0 used for variable i
# register $t1 used to save n
# register $t2 used for temporary calculation

print_array:
    move $t1, $a0
    li   $t0, 0
pa_loop:
    bge  $t0, $t1, pa_end
    mul  $t2, $t0, 4
    add  $t2, $t2, $a1
    lw   $a0, ($t2)
    li   $v0, 1
    syscall
    li   $a0, ' '
    li   $v0, 11
    syscall
    addi $t0, $t0, 1
    j    pa_loop
pa_end:
    li   $a0, '\n'
    li   $v0, 11
    syscall
    jr $ra
