# Read a number and print positive multiples of 7 or 11 < n
#
# Before starting work on this task, make sure you set your tab-width to 8!
# It is also suggested to indent with tabs only.
#
# Yuktha Pathi, 01/03/2026

#![tabsize(8)]

main:				# int main(void) {

	#Locals
	# $t0 number
	# $t1 i
	# $t2 i%7
	# $t3 i%11

	la	$a0, prompt	# printf("Enter a number: ");
	li	$v0, 4
	syscall

	li	$v0, 5		# scanf("%d", number);
	syscall

	move	$t0, $v0 # move num in $v0 to $t0

loop_i_to_num_init:
	li $t1, 1	# i = 1;

loop_i_to_num_cond:
	bge $t1, $t0, loop_i_to_num_end	# if (i >= num) goto loop_i_to_num_end;

loop_i_to_num_body:

	rem $t2, $t1, 7	# if (i % 7 
	beqz $t2, if_cond # == 0) go to if_cond;

	rem $t2, $t1, 11 # if (i % 11
	beqz $t2, if_cond # == 0) go to if_cond;

	# if the cond is false, skip printing and go to i++

	addi $t1, $t1, 1	# i++;
	b loop_i_to_num_cond	# goto loop_i_to_num_cond; -> loop in the while

if_cond:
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
