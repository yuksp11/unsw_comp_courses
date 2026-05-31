main:
	# Locals
	# $t0 x
	# $t1 i
	# $t2 j

	li	$v0, 5		# scanf("%d", &x);
	syscall			#
	move	$t0, $v0

	li	$t1, 0 		# int i = 0;	

outer_loop: 
	bge	$t1, $t0, end	# if (i >= x) goto end
	li	$t2, 0		# int j = 0;
inner_loop: 
	bge	$t2, $t0, outer_step	# if (j >= x) goto outer_step

	li	$a0, '*'	# printf("*");
	li	$v0, 11
	syscall

	addi	$t2, $t2, 1	# j++
	j	inner_loop	# j to inner_loop

outer_step:
	addi	$t1, $t1, 1	# i++

	li	$a0, '\n'	# printf("%c", '\n');
	li	$v0, 11
	syscall	
	j	outer_loop	# j to outer_loop

end:
	li	$v0, 0		# return 0
	jr	$ra