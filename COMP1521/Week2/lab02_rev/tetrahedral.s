# Read a number n and print the first n tetrahedral numbers
# https://en.wikipedia.org/wiki/Tetrahedral_number
#
# Before starting work on this task, make sure you set your tab-width to 8!
# It is also suggested to indent with tabs only.
#
# YOUR-NAME-HERE, DD/MM/YYYY

#![tabsize(8)]

# $t0: how many
# $t1: n
# $t2: total
# $t3: j
# $t4: i

main:				# int main(void) {

	la	$a0, prompt	# printf("Enter how many: ");
	li	$v0, 4
	syscall

	li	$v0, 5		# scanf("%d", number);
	syscall
	move	$t0, $v0

	li	$t1, 1		# n = 1;

loop_outer:
	bgt	$t1, $t0, end
	
	li	$t2, 0		# total = 0;
	li	$t3, 1 		# j = 1;

loop_middle:
	bgt	$t3, $t1, loop_outer_step

	li	$t4, 1		# i = 1;

loop_inner:
	bgt	$t4, $t3, loop_middle_step

	add	$t2, $t2, $t4	# total = total + i;
	addi	$t4, $t4, 1	# i++;

	j	loop_inner	

loop_middle_step:
	addi	$t3, $t3, 1	# j++;

	j	loop_middle

loop_outer_step:
	move	$a0, $t2	# printf("%d", total);
	li	$v0, 1
	syscall

	li	$a0, '\n'	# printf("%c", '\n');
	li	$v0, 11
	syscall

	addi	$t1, $t1, 1	# j++;

	j	loop_outer

end:
	li	$v0, 0
	jr	$ra		# return 0

	.data
prompt:
	.asciiz "Enter how many: "
