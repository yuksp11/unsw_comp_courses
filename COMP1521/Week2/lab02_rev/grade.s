# read a mark and print the corresponding UNSW grade
#
# Before starting work on this task, make sure you set your tab-width to 8!
# It is also suggested to indent with tabs only.
#
# YOUR-NAME-HERE, DD/MM/YYYY

#![tabsize(8)]

main:
	la	$a0, prompt	# printf("Enter a mark: ");
	li	$v0, 4
	syscall

	li	$v0, 5		# scanf("%d", mark);
	syscall

	move	$t1, $v0

FL:
	bge	$t1, 50, PS

	la	$a0, fl		# printf("FL\n");
	li	$v0, 4
	syscall

	j	end

PS:
	bge	$t1, 65, CR

	la	$a0, ps		# printf("PS\n");
	li	$v0, 4
	syscall

	j	end

CR:
	bge	$t1, 75, DN

	la	$a0, cr		# printf("CR\n");
	li	$v0, 4
	syscall

	j	end

DN:
	bge	$t1, 85, HD

	la	$a0, dn		# printf("DN\n");
	li	$v0, 4
	syscall
	
	j	end

HD:
	la	$a0, hd		# printf("HD\n");
	li	$v0, 4
	syscall

end:
	li	$v0, 0
	jr	$ra		# return 0

	.data
prompt:
	.asciiz "Enter a mark: "
fl:
	.asciiz "FL\n"
ps:
	.asciiz "PS\n"
cr:
	.asciiz "CR\n"
dn:
	.asciiz "DN\n"
hd:
	.asciiz "HD\n"
