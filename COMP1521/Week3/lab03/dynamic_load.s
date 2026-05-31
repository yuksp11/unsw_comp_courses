# Reads MIPS instructions as signed decimal integers until it reads 
# the value -1, then executes the instructions.
# It should read instructions until it reads the value -1.
# print a message, load the instructions, print another message

# Yuktha Pathi, 08/03/2026

# Constants
MAX_INSTRUCTIONS = 1024

main:
	# Registers:
	# - $t0: int i
	# - $t1: The number of bytes in the array we need to offset
	# - $t2: The base address of the array we are reading into
	# - $t3: instruction

    la $a0, prompt_msg
    li $v0, 4
    syscall 

scan_loop__init:
	li	$t0, 0				# i = 0;
scan_loop__cond:
	bge	$t0, MAX_INSTRUCTIONS, scan_loop__end	# while (i < MAX_INSTRUCTIONS) {

scan_loop__body:
	li	$v0, 5				#   syscall 5: read_int
	syscall					#   
	move $t3, $v0           # int instruction stored

    beq $t3, -1, scan_loop__end # if (instruction == -1) goto scan_loop_end
	mul	$t1, $t0, 4			#   calculate &instructions[i] == instructions + 4 * i
	la	$t2, instructions			# Find the base address of the array
	add	$t2, $t2, $t1			# Add the offset to the base address
	sw	$t3, ($t2)			#   scanf("%d", &instructions[i]);

	addi	$t0, $t0, 1			#   i++;
	j	scan_loop__cond			# }
scan_loop__end:

    la $a0, starting_msg
    li $v0, 4
    syscall 

    la $ra, finish_run       # set $ra so when loaded code does jr $ra, it returns HERE
    la $t0, instructions     # load the address of the buffer
    jr $t0                   # jump into the buffer and start executing

finish_run:
    la $a0, finished_msg
    li $v0, 4
    syscall 

    li	$v0, 10
	syscall			# return 0;

	.data
prompt_msg:
	.asciiz	"Enter mips instructions as integers, -1 to finish:\n"
starting_msg:
	.asciiz	"Starting executing instructions\n"
finished_msg:
	.asciiz	"Finished executing instructions\n"

.text
.align 2
instructions:
	.space	4096				# int instructions[MAX_INSTRUCTIONS] = {0};