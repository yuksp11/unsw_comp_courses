N_ROWS = 6
N_COLS = 12
	.text
main:
	# Locals
	# $t0, row
	# $t1, col
	# $t2 tmp offset
	
main__row_loop_init:
	li	$t0, 0				# int row = 0;

main__row_loop_cond:
	bge	$t0, N_ROWS, main__row_loop_end	# if (row >= N_ROWS) goto main__row_loop_end;

main__row_loop_body:

main__col_loop_init:
	li	$t1, 0				# int col = 0;

main__col_loop_cond:
	bge	$t1, N_COLS, main__col_loop_end	# if (col >= N_COLS) goto main__col_loop_end;

main__col_loop_body:
	mul	$t2, N_COLS, $t0		# offset = N_COLS * row + col
	add	$t2, $t2, $t1

	li	$v0, 11				# printf("%c", flag[row][col]);
	lb	$a0, flag($t2)
	syscall
main__col_loop_step:
	addi	$t1, $t1, 1			# col++;
	b	main__col_loop_cond

main__col_loop_end:
	li	$v0, 11				# syscall 11: print_char
	li	$a0, '\n'			#
	syscall					# putchar('\n');

main__row_loop_step:
	addi	$t0, $t0, 1			# i++;
	b	main__row_loop_cond
main__row_loop_end:			

	li	$v0, 0
	jr	$ra

	.data
flag:
	.byte '#', '#', '#', '#', '#', '.', '.', '#', '#', '#', '#', '#',
	.byte '#', '#', '#', '#', '#', '.', '.', '#', '#', '#', '#', '#',
	.byte '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.',
	.byte '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.',
	.byte '#', '#', '#', '#', '#', '.', '.', '#', '#', '#', '#', '#',
	.byte '#', '#', '#', '#', '#', '.', '.', '#', '#', '#', '#', '#'

