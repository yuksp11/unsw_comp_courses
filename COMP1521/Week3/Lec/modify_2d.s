NROWS=3
NCOLS=5

	.text
main:
	# locals
	# $t0 i (rows)
	# $t1 j	(cols)
	# $t2 row
	# $t3 col
	# t4 value

	li	$v0, 4			# printf("Enter row, col and value: ");
	la 	$a0, prompt
	syscall

	li	$v0, 5			#scanf("%d", &row);
	syscall
	move	$t2, $v0

	li	$v0, 5			#scanf("%d", &col);
	syscall
	move	$t3, $v0

	li	$v0, 5			#scanf("%d", &value);
	syscall
	move	$t4, $v0

	# $t2 row
	# $t3 col
	# $t4 value
	# $t5 offset

	# offset = (row * NCOLS + col) * sizeof(int)
	mul	$t5, $t2, NCOLS
	add	$t5, $t5, $t3
	mul	$t5, $t5, 4 

	sw	$t4, numbers($t5)	#numbers[row][col] = value;

	li	$t0, 0			# int i = 0;
loop1:
	bge	$t0, 3, end1		# if (i >= 3) goto end1;
	li	$t1, 0			# int j = 0;
loop2:
	bge	$t1, 5, end2		# if (j >= 5) goto end2;
	 				
	li	$t2, NCOLS   		# ((NCOLS * row) + col) *4
	mul	$t2, $t2, $t0
	add	$t2, $t2, $t1
	mul	$t2, $t2, 4

	li	$v0, 1			# printf("%d", numbers[i][j]);
	lw	$a0, numbers($t2)
	syscall
	li	$a0, ' '		# printf("%c", ' ');
	li	$v0, 11
	syscall
	addi	$t1, $t1, 1		# j++;
	b	loop2			# goto loop2;
end2:
	li	$a0, '\n'		# printf("%c", '\n');
	li	$v0, 11
	syscall

	addi	$t0, $t0, 1		# i++
	b	loop1			# goto loop1
end1:

	li	$v0, 0			# return 0
	jr	$ra

	.data
# int numbers[3][5] = {0};
numbers:
	.word  0:15
prompt:
	.asciiz "Enter row, col and value: "	