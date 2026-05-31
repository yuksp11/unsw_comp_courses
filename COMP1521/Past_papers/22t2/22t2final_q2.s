# COMP1521 22T2 ... final exam, question 2

main:
	li	$v0, 5		# syscall 5: read_int
	syscall
	move	$t0, $v0	# read integer into $t0

	li 		$t1, 0		# count = 0;
	li 		$t2, 0		# i = 0;

loop:
	bge		$t2, 32, loop_end

if_cond:
	li		$t3, 0x1  # 1u
	sllv 	$t4, $t3, $t2
	and		$t4, $t0, $t4

	bnez	$t4, loop_iter	# if $t4 != 0 goto iter

	addi	$t1, $t1, 1		# count++

loop_iter:
	addi	$t2, $t2, 1		# i++
	j		loop

loop_end:
	li	$v0, 1		# syscall 1: print_int
	move	$a0, $t1
	syscall			

	li	$v0, 11		# syscall 11: print_char
	li	$a0, '\n'
	syscall			# printf("\n");

main__end:
	li	$v0, 0		# return 0;
	jr	$ra
