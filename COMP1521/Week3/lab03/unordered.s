# Reads 10 numbers into an array
# printing 0 if they are in non-decreasing order
# or 1 otherwise.
# Yuktha Pathi, 08/03/2026

# Constants
ARRAY_LEN = 10

main:
	# Registers:
	#  - $t0: int i
	# - $t1: The number of bytes in the array we need to offset
	# - $t2: The base address of the array we are reading into
	# - $t3: swapped
	# - $t4: int x
	# - $t5: int y

scan_loop__init:
	li	$t0, 0				# i = 0;
scan_loop__cond:
	bge	$t0, ARRAY_LEN, scan_loop__end	# while (i < ARRAY_LEN) {

scan_loop__body:
	li	$v0, 5				#   syscall 5: read_int
	syscall					#   
						#
	mul	$t1, $t0, 4			#   calculate &numbers[i] == numbers + 4 * i
	la	$t2, numbers			# Find the base address of the array
	add	$t2, $t2, $t1			# Add the offset to the base address
	sw	$v0, ($t2)			#   scanf("%d", &numbers[i]);

	addi	$t0, $t0, 1			#   i++;
	j	scan_loop__cond			# }
scan_loop__end:

	# TODO: add your code here!
swap_loop_init:
	li	$t0, 1	# i = 0;
	li	$t3, 0 # swapped = 0;

swap_loop_cond:
	bge $t0, ARRAY_LEN, swap_loop_end # while (i < ARRAY_LEN) goto swap_loop_end

swap_loop_body:

	mul	$t1, $t0, 4			#   calculate numbers[i] == numbers + 4 * i
	la	$t2, numbers			#
	add	$t2, $t2, $t1			# to find the next slot in the array
	lw	$t4, ($t2)  # int x = numbers[i];
	# to find index of numbers[i - 1]; -4 because one byte of integer
    lw $t5, -4($t2) # int y = numbers[i - 1];

	blt $t4, $t5, swap_one # if (x < y) goto swap_one

continue_loop:
	addi	$t0, $t0, 1			#   i++;
	j	swap_loop_cond	# }

swap_one:
	li $t3, 1	# swapped = 1;
	j continue_loop	# }

swap_loop_end:

	move $a0, $t3           # move swapped address
	li	$v0, 1				# syscall 1: print_int
	syscall					# printf("%d", 42)

	li	$v0, 11				# syscall 11: print_char
	li	$a0, '\n'			#
	syscall					# printf("%c", '\n');

	li	$v0, 0
	jr	$ra				# return 0;

	.data
numbers:
	.word	0:ARRAY_LEN			# int numbers[ARRAY_LEN] = {0};
