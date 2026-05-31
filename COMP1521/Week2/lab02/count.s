# read a number n and print the integers 1..n one per line
#
# Before starting work on this task, make sure you set your tab-width to 8!
# It is also suggested to indent with tabs only.
#
# Yuktha Pathi, 01/03/2026

#![tabsize(8)]

main:                 		# int main(void)

	#Locals
	# $t0 number
	# $t1 i

	la	$a0, prompt	# printf("Enter a number: ");
	li	$v0, 4
	syscall

	li	$v0, 5		# scanf("%d", number);
	syscall

	move $t0, $v0 # move num in $v0 to $t0

loop_i_to_num_init:
	li $t1, 1	# i = 1;

loop_i_to_num_cond:
	bgt $t1, $t0, loop_i_to_num_end	# if (i > num) goto loop_i_to_num_end;

loop_i_to_num_body:
	move $a0, $t1		
	li	$v0, 1		# printf("%d", i);
	syscall

	li	$a0, '\n'	# printf("%c", '\n');
	li	$v0, 11
	syscall

loop_i_to_num_step:
	addi $t1, $t1, 1	# i++;
	b loop_i_to_num_cond	# goto loop_i_to_num_cond; -> loop in the while

loop_i_to_num_end:
	li	$v0, 0
	jr	$ra		# return 0

	.data
prompt:
	.asciiz "Enter a number: "
