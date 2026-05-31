# Read a number and print positive multiples of 7 or 11 < n
#
# Before starting work on this task, make sure you set your tab-width to 8!
# It is also suggested to indent with tabs only.
#
# YOUR-NAME-HERE, DD/MM/YYYY

#![tabsize(8)]

main:				# int main(void) {

	la	$a0, prompt	# printf("Enter a number: ");
	li	$v0, 4
	syscall

	li	$v0, 5		# scanf("%d", number);
	syscall
	
	move	$t0, $v0	# number 

	li	$t1, 1		# i = 1

loop:
	bge	$t1, $t0, end

	rem	$t2, $t1, 7	# i % 7
	rem	$t3, $t1, 11	# i % 11

	beqz	$t2, if_cond	 # if (i % 7 == 0) goto print
	bnez	$t3, loop_i_count	# if (i % 11 != 0) goto loop_i_count

if_cond:
	move	$a0, $t1	# printf(i)
	li	$v0, 1
	syscall

	li	$a0, '\n'	# printf("%c", '\n');
	li	$v0, 11
	syscall

loop_i_count:
	addi	$t1, $t1, 1	# i++;

	j	loop

end:
	li	$v0, 0
	jr	$ra		# return 0

	.data
prompt:
	.asciiz "Enter a number: "
