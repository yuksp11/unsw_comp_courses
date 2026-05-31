# Reads a line and prints whether it is a palindrome or not

LINE_LEN = 256

########################################################################
# .TEXT <main>
main:
	# Locals:
	#   - $t0: i
	#   - $t2: j
	#   - $t3: k

	li	$v0, 4				# syscall 4: print_string
	la	$a0, line_prompt_str		#
	syscall					# printf("Enter a line of input: ");

	li	$v0, 8				# syscall 8: read_string
	la	$a0, line			#
	la	$a1, LINE_LEN			#
	syscall					# fgets(buffer, LINE_LEN, stdin)

	li	$t0, 0				# int i = 0;

loop_count:
	lb	$t1, line($t0)		# line[i]
	beqz	$t1, loop_count_end

	addi	$t0, $t0, 1		# i++;

	j	loop_count

loop_count_end:

loop_print_init:
	li	$t2, 0			# int j = 0;
	sub	$t3, $t0, 2		# int k = i - 2;

loop_print_cond:
	bge	$t2, $t3, loop_print_end

loop_print_body:
	lb	$t4, line($t2)		# line[j]
	lb	$t5, line($t3)		# line[k]

	beq	$t4, $t5, loop_print_iter	# line[j] == line[k]

	li	$v0, 4				# syscall 4: print_string
	la	$a0, result_not_palindrome_str	#
	syscall					# printf("not palindrome\n");
	
	j	end

loop_print_iter:
	addi	$t2, $t2, 1			# j++;
	addi	$t3, $t3, -1			# k--;

	j	loop_print_cond

loop_print_end:

	li	$v0, 4				# syscall 4: print_string
	la	$a0, result_palindrome_str	#
	syscall					# printf("palindrome\n");

end:
	li	$v0, 0
	jr	$ra				# return 0;


########################################################################
# .DATA
	.data
# String literals
line_prompt_str:
	.asciiz	"Enter a line of input: "
result_not_palindrome_str:
	.asciiz	"not palindrome\n"
result_palindrome_str:
	.asciiz	"palindrome\n"

# Line of input stored here
line:
	.space	LINE_LEN

