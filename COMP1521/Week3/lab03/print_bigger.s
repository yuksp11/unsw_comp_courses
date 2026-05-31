# Reads 10 numbers into an array and prints numbers which are
# larger than the final number read.

# Constants
ARRAY_LEN = 10

main:
	# Registers:
	#  - $t0: int i
	# - $t1: The number of bytes in the array we need to offset
	# - $t2: The base address of the array we are reading into
	# - $t3: Final number
	# - $t4: Current number


	# the provided C program.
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

	move $t3, $v0 			# final_number = numbers[i];
	addi	$t0, $t0, 1			#   i++;
	j	scan_loop__cond			# }
scan_loop__end:

print_loop__init:
	li	$t0, 0				# i = 0
print_loop__cond:
# if i >= ARRAY_LEN goto print_loop__end
	bge	$t0, ARRAY_LEN, print_loop__end # while (i < ARRAY_LEN) {

print_loop__body:
	mul	$t1, $t0, 4			#   calculate &numbers[i] == numbers + 4 * i
	la	$t2, numbers			#
	add	$t2, $t2, $t1			# to find the next slot in the array
	lw	$a0, ($t2)			#

	move $t4, $a0    # numbers[i] = current number

	bge $t4, $t3, print_current # if curr_num >= final_number goto printf curr_num

	addi $t0, $t0, 1        #   i++
	j print_loop__cond      # }

print_current:
	move $a0, $t4
	li	$v0, 1				#   syscall 1: print_int
	syscall					#   printf("%d", numbers[i]);

	li	$v0, 11				#   syscall 11: print_char
	li	$a0, '\n'			#
	syscall					#   printf("%c", '\n');

	addi	$t0, $t0, 1			#   i++;
	j	print_loop__cond		# }


print_loop__end:

	li	$v0, 0				
	jr	$ra				# return 0;

	.data
numbers:
	.word	0:ARRAY_LEN			# int numbers[ARRAY_LEN] = {0};