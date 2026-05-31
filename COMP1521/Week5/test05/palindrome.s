# Reads a line and prints whether it is a palindrome or not

LINE_LEN = 256

########################################################################
# .TEXT <main>
main:
	# Locals:
	#   - $t0: int i
	#   - $t1: line[i]
	#   - $t2: int j
	#   - $t3: int k
	#   - $t4: line[j]
	#   - $t5: line[k]

	li	$v0, 4				# syscall 4: print_string
	la	$a0, line_prompt_str		#
	syscall					# printf("Enter a line of input: ");

	li	$v0, 8				# syscall 8: read_string
	la	$a0, line			#
	la	$a1, LINE_LEN			#
	syscall					# fgets(buffer, LINE_LEN, stdin)

	li	$t0, 0				# int i = 0;

while_loop1:
	lb	$t1, line($t0)			# line[i]
	# if (line[i] == 0) goto end_while
	beq	$t1, 0, end_while1
	addi	$t0, $t0, 1			# i++;
	j	while_loop1			# };

end_while1:
	li	$t2, 0				# int j = 0;
	add	$t3, $t0, -2			# int k = i - 2;

while_loop2:
	# if (j >= k) goto print_pali
	bge	$t2, $t3, print_pali	
	
	lb	$t4, line($t2)			# line[j]
	lb	$t5, line($t3)			# line[k]

	# if (line[j] != line[k]) goto print_not_pali
	bne	$t4, $t5, print_not_pali

	addi	$t2, $t2, 1			# j++;
	addi	$t3, $t3, -1			# k--;

	j	while_loop2

print_not_pali:
	li	$v0, 4				# syscall 4: print_string
	la	$a0, result_not_palindrome_str	#
	syscall					# printf("not palindrome\n");

	j	main_end

print_pali:
	li	$v0, 4				# syscall 4: print_string
	la	$a0, result_palindrome_str	#
	syscall					# printf("palindrome\n");

	j	main_end

main_end:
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

