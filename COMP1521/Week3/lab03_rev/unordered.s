# Reads 10 numbers into an array
# printing 0 if they are in non-decreasing order
# or 1 otherwise.
# YOUR-NAME-HERE, DD/MM/YYYY

# Constants
ARRAY_LEN = 10

main:
	# Registers:
	#  - $t0: int i
	#  - $t1: temporary result
	#  - $t2: temporary result
	#  TODO: add your registers here

scan_loop__init:
	li	$t0, 0				# i = 0;
scan_loop__cond:
	bge	$t0, ARRAY_LEN, scan_loop__end	# while (i < ARRAY_LEN) {

scan_loop__body:
	li	$v0, 5				#   syscall 5: read_int
	syscall					#   
						#
	mul	$t1, $t0, 4			#   calculate &numbers[i] == numbers + 4 * i
	la	$t2, numbers			#
	add	$t2, $t2, $t1			#
	sw	$v0, ($t2)			#   scanf("%d", &numbers[i]);

	addi	$t0, $t0, 1			#   i++;
	j	scan_loop__cond			# }
scan_loop__end:

swap_loop__init:
	li	$t0, 0				# swapped = 0
	li	$t1, 1				# i = 1

swap_loop__cond:
	bge	$t1, ARRAY_LEN, swap_loop__end

swap_loop__body:
	mul	$t2, $t1, 4			#   calculate numbers[i] == numbers + 4 * i
	la	$t3, numbers			#
	add	$t4, $t2, $t3		
	lw	$t5, ($t4)			# int x = numbers[i];
	lw	$t6, -4($t4)			# int y = numbers[i - 1]; need to minus 4 cos int

if_cond:
	bge	$t5, $t6, swap_loop__iter
	li	$t0, 1				# swapped = 1;

swap_loop__iter:
	addi	$t1, $t1, 1
	j	swap_loop__cond

swap_loop__end:

	li	$v0, 1				# syscall 1: print_int
	move	$a0, $t0 			#
	syscall					# printf("%d", swapped)

	li	$v0, 11				# syscall 11: print_char
	li	$a0, '\n'			#
	syscall					# printf("%c", '\n');

	li	$v0, 0
	jr	$ra				# return 0;

	.data
numbers:
	.word	0:ARRAY_LEN			# int numbers[ARRAY_LEN] = {0};
