# COMP1521 22T3 ... final exam, question 5

# Modify the program below such that its output
# matches that of 22t3final_q4.

main:
	li	$v0, 5				# syscall 5: read_int
	syscall					#
	move	$t0, $v0			# scanf("%d, &x);

	li		$t1, 0			# int longest = 0;
	li		$t2, 0			# int current = 0; 
	li		$t3, 0			# int i = 0

loop:
	bge		$t3, 32, end

if_cond:
	srav	$t4, $t0, $t3
	and		$t4, $t4, 0x1
	beqz	$t4, else_cond

	addi	$t2, $t2, 1

long_update:
	ble 	$t2, $t1, loop_iter
	move	$t1, $t2
	j		loop_iter

else_cond:
	li		$t2, 0		# current = 0;

loop_iter:
	addi	$t3, $t3, 1
	j		loop

end:

	li	$v0, 1				# syscall 1: print_int
	move	$a0, $t1				#
	syscall					# printf("%d", longest);

	li	$v0, 11				# syscall 11: print_char
	li	$a0, '\n'			#
	syscall					# putchar('\n');

	li	$v0, 0				#
	jr	$ra				# return 0;
