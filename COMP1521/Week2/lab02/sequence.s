# Read three numbers `start`, `stop`, `step`
# Print the integers bwtween `start` and `stop` moving in increments of size `step`
#
# Before starting work on this task, make sure you set your tab-width to 8!
# It is also suggested to indent with tabs only.
#
# Yuktha Pathi, 01/03/2026

#![tabsize(8)]

main:				# int main(void)

	#Locals
	# $t0 start
	# $t1 stop
	# $t2 step
	# $t3 i
	
	la	$a0, prompt1	# printf("Enter the starting number: ");
	li	$v0, 4
	syscall

	li	$v0, 5		# scanf("%d", number);
	syscall

	move $t0, $v0

	la	$a0, prompt2	# printf("Enter the stopping number: ");
	li	$v0, 4
	syscall

	li	$v0, 5		# scanf("%d", number);
	syscall

	move $t1, $v0

	la	$a0, prompt3	# printf("Enter the step size: ");
	li	$v0, 4
	syscall

	li	$v0, 5		# scanf("%d", number);
	syscall

	move $t2, $v0

	move $t3, $t0 # 	int i = start;

	bgt $t2, 0, loop_i_to_stop_inc_cond # if (step > 0) goto loop_i_to_stop_cond:;	

	j loop_i_to_stop_dec_cond

loop_i_to_stop_inc_cond: # increasing case
	bgt $t3, $t1, loop_i_to_stop_end # 	if (i > stop) goto loop_i_to_stop_end;

	move $a0, $t3		
	li	$v0, 1		# printf("%d", i);
	syscall

	li	$a0, '\n'	# printf("%c", '\n');
	li	$v0, 11
	syscall

	add $t3, $t3, $t2	# 	i += step;
	b loop_i_to_stop_inc_cond	# 	goto loop_i_to_stop_cond;

loop_i_to_stop_dec_cond: # decreasing case
	blt $t3, $t1, loop_i_to_stop_end # 	if (i < stop) goto loop_i_to_stop_end;

	move $a0, $t3		
	li	$v0, 1		# printf("%d", i);
	syscall

	li	$a0, '\n'	# printf("%c", '\n');
	li	$v0, 11
	syscall

	add $t3, $t3, $t2	# 	i += step;
	b loop_i_to_stop_dec_cond	# 	goto loop_i_to_stop_cond;

loop_i_to_stop_end:
	li	$v0, 0
	jr	$ra		# return 0

	.data
prompt1:
	.asciiz "Enter the starting number: "
prompt2:
	.asciiz "Enter the stopping number: "
prompt3:
	.asciiz "Enter the step size: "
