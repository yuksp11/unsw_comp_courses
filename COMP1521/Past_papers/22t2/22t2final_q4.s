	.data
numbers:
	.word 0:10	# int numbers[10] = { 0 };

	.text
main:
	li	$t0, 0		# i = 0;

main__input_loop:
	bge	$t0, 10, main__input_finished	# while (i < 10) {

	li	$v0, 5			# syscall 5: read_int
	syscall
	mul	$t1, $t0, 4
	sw	$v0, numbers($t1)	#	scanf("%d", &numbers[i]);
	
	addi	$t0, 1			#	i++;
	b	main__input_loop	# }

main__input_finished:

max_run_loop_init:
	li 		$t2, 1			# int max_run = 1;
	li		$t3, 1			# int current_run = 1;
	li		$t0, 1			# i = 1;

max_run_loop_cond:
	bge		$t0, 10, max_run_loop_end

max_run_loop_if1:
	mul		$t4, $t0, 4
	lw		$t5, numbers($t4)	# numbers[i]

	add 	$t6, $t0, -1
	mul		$t6, $t6, 4
	lw		$t7, numbers($t6)	# numbers[i - 1]

	ble		$t5, $t7, max_run_loop_else1

	addi	$t3, $t3, 1			# current_run++;

	j		max_run_loop_if2

max_run_loop_else1:
	li		$t3, 1				# current_run = 1;

max_run_loop_if2:
	ble		$t3, $t2, max_run_loop_iter

	move	$t2, $t3

max_run_loop_iter:
	addi	$t0, $t0, 1			# i++
	j		max_run_loop_cond

max_run_loop_end:

main__print_42:
	li	$v0, 1		# syscall 1: print_int
	move	$a0, $t2
	syscall			# printf("max_run");

	li	$v0, 11		# syscall 11: print_char
	li	$a0, '\n'
	syscall			# printf("\n");

	li	$v0, 0
	jr	$ra		# return 0;
