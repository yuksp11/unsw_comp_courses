# Reads 10 numbers into an array and prints numbers which are
# larger than the final number read.

# Constants
ARRAY_LEN = 10

main:
	# Registers:
	#  - $t0: int i
	#  - $t1: temporary result
	#  - $t2: temporary result
	#  TODO: add your registers here


	# TODO: modify the code below to behave like
	# the provided C program.
scan_loop__init:
	li	$t0, 0				# i = 0;
scan_loop__cond:
	bge	$t0, ARRAY_LEN, scan_loop__end	# while (i < ARRAY_LEN) {

scan_loop__body:
	li	$v0, 5				#   syscall 5: read_int
	syscall					#   
		
	mul	$t1, $t0, 4
	la	$t2, numbers
	add	$t2, $t1, $t2	
	sw	$v0, ($t2)	

	move	$t3, $v0			# final_number = numbers[i]

	addi	$t0, $t0, 1			#   i++;
	j	scan_loop__cond			# }
scan_loop__end:

print_loop__init:
	li	$t0, 0				# i = 0
print_loop__cond:
	bge	$t0, ARRAY_LEN, print_loop__end # while (i < ARRAY_LEN) {

print_loop__body:
	mul	$t1, $t0, 4
	la	$t2, numbers
	add	$t2, $t1, $t2	
	lw	$a0, ($t2)

	blt	$a0, $t3, print_loop__continue

	li	$v0, 1
	syscall

	li	$a0, '\n'
	li	$v0, 11
	syscall

print_loop__continue:
	addi	$t0, $t0, 1			#   i++
	j	print_loop__cond		# }

print_loop__end:

	li	$v0, 0				
	jr	$ra				# return 0;

	.data
numbers:
	.word	0:ARRAY_LEN			# int numbers[ARRAY_LEN] = {0};
