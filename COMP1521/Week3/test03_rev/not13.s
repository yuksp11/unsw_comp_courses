main:
	li	$v0, 5		# scanf("%d", &x);
	syscall			#
	move	$t0, $v0	# x

	li	$v0, 5		# scanf("%d", &y);
	syscall			#
	move	$t1, $v0	# y

while_init:
	add	$t3, $t0, 1	# int i = x + 1;

while_loop:
	bge	$t3, $t1, end
if_cond:
	beq	$t3, 13, while_iter

	move	$a0, $t3		# printf("%d\n", i);
	li	$v0, 1
	syscall	

	li	$a0, '\n'	# printf("%c", '\n');
	li	$v0, 11
	syscall	

while_iter:
	addi	$t3, $t3, 1
	j	while_loop

end:
	li	$v0, 0         # return 0
	jr	$ra
