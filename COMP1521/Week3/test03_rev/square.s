main:
	li	$v0, 5		# scanf("%d", &x);
	syscall			#
	move	$t0, $v0	# x

	li	$t1, 0		# i = 0

outer_while:
	bge	$t1, $t0, end
	li	$t2, 0		# j = 0

inner_while:
	bge	$t2, $t0, outer_while_iter
	
	li	$a0, '*'	# printf("%c", '*');
	li	$v0, 11
	syscall	

	addi	$t2, $t2, 1
	j	inner_while

outer_while_iter:
	addi	$t1, $t1, 1

	li	$a0, '\n'	# printf("%c", '\n');
	li	$v0, 11
	syscall	

	j	outer_while

end:
	li	$v0, 0		# return 0
	jr	$ra
