# Read three numbers `start`, `stop`, `step`
# Print the integers bwtween `start` and `stop` moving in increments of size `step`
#
# Before starting work on this task, make sure you set your tab-width to 8!
# It is also suggested to indent with tabs only.
#
# YOUR-NAME-HERE, DD/MM/YYYY

#![tabsize(8)]

# $t0: start
# $t1: stop
# $t2: step

main:				# int main(void)
	la	$a0, prompt1	# printf("Enter the starting number: ");
	li	$v0, 4
	syscall

	li	$v0, 5		# scanf("%d", start);
	syscall
	move	$t0, $v0	

	la	$a0, prompt2	# printf("Enter the stopping number: ");
	li	$v0, 4
	syscall

	li	$v0, 5		# scanf("%d", stop);
	syscall
	move	$t1, $v0

	la	$a0, prompt3	# printf("Enter the step size: ");
	li	$v0, 4
	syscall

	li	$v0, 5		# scanf("%d", step);
	syscall
	move	$t2, $v0

	move	$t3, $t0	# int i = start	

	# if (stop > start) goto increasing_loop_init
	bgt	$t1, $t0, increasing_loop_init
	# if (stop < start) goto decreasing_loop_init
	blt	$t1, $t0, decreasing_loop_init

	b	end

decreasing_loop_init:
	# if (step >= 0) goto end
	bge	$t2, 0, end

decreasing_loop:
	blt	$t3, $t1, end

	move	$a0, $t3	# printf("%d", i);
	li	$v0, 1
	syscall

	li	$a0, '\n'	# printf("%c", '\n');
	li	$v0, 11
	syscall

	add 	$t3, $t3, $t2	# i += step

	j	decreasing_loop

increasing_loop_init:
	# if (step <= 0) goto end
	ble	$t2, 0, end

increasing_loop:
	bgt	$t3, $t1, end	

	move	$a0, $t3	# printf("%d", i);
	li	$v0, 1
	syscall

	li	$a0, '\n'	# printf("%c", '\n');
	li	$v0, 11
	syscall

	add 	$t3, $t3, $t2	# i += step

	j	increasing_loop

end:
	li	$v0, 0
	jr	$ra		# return 0

	.data
prompt1:
	.asciiz "Enter the starting number: "
prompt2:
	.asciiz "Enter the stopping number: "
prompt3:
	.asciiz "Enter the step size: "
