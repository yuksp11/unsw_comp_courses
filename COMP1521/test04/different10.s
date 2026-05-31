# Constants
ARRAY_LEN = 10

main:
	# Registers:
	#   - $t0: int x
	#   - $t1: int i
	#   - $t2: int n_seen
	#   - $t3: temporary result
	#   - $t4: temporary result

slow_loop__init:
	li	$t2, 0				# n_seen = 0;
slow_loop__cond:
	bge	$t2, ARRAY_LEN, slow_loop__end	# while (n_seen < ARRAY_LEN) {

slow_loop__body:
	li	$v0, 4				#   syscall 4: print_string
	la	$a0, prompt_str			#
	syscall					#   printf("Enter a number: ");

	li	$v0, 5				#   syscall 5: read_int
	syscall					#
	move	$t0, $v0			#   scanf("%d", &x);

inner_loop__init:
	li	$t1, 0				# int i = 0;

inner_loop__cond:
	# if (i >=  n_seen) goto inner_end
	bge	$t1, $t2, inner_loop__end

	mul     $t3, $t1, 4
	la      $t4, numbers
	add     $t4, $t4, $t3
	lw      $t5, 0($t4)      		# numbers[i]
	# if (x == numbers[i]) goto inner_end
	beq     $t0, $t5, inner_loop__end

	addi	$t1, $t1, 1			# i++;
	j       inner_loop__cond			# };

inner_loop__end:
	# if (i == n_seen) goto if_n_seen
	beq     $t1, $t2, if_n_seen

	j	slow_loop__cond			# };

if_n_seen:
	mul	$t3, $t2, 4			#
	sw	$t0, numbers($t3)		#   numbers[n_seen] = x;

	addi	$t2, $t2, 1			#   n_seen++;
	j	slow_loop__cond
slow_loop__end:					# }

	li	$v0, 4				# syscall 4: print_string
	la	$a0, result_str			#
	syscall					# printf("10th different number was: ");

	li	$v0, 1				# syscall 1: print_int
	move	$a0, $t0			#
	syscall					# printf("%d", x);

	li	$v0, 11				# syscall 11: print_char	
	li	$a0, '\n'			#
	syscall					# putchar('\n');

	li	$v0, 0
	jr	$ra				# return 0;

########################################################################
# .DATA
	.data
numbers:
	.space 4 * ARRAY_LEN			# int numbers[ARRAY_LEN];
prompt_str:
	.asciiz	"Enter a number: "
result_str:
	.asciiz	"10th different number was: "
