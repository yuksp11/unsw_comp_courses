# COMP1521 22T3 ... final exam, question 8

# The provided code reads a line of input from the user,
# and then prints out 'T' on a new line.
# Modify it so that it evaluates the inputted boolean
# expression such that it matches 22t3final_q8.c 

#################################################################################
# .DATA
# DO NOT MODIFY THE DATA SEGMENT
	.data
buffer:
	.space	10000

s:
	.space	4

# Useful strings
msg_result_false:
	.asciiz	"F\n"
msg_result_true:
	.asciiz	"T\n"
#################################################################################
# .TEXT <main>
	.text
main:

	begin
	push	$ra

	li	$v0, 8			# syscall 8: read_string
	la	$a0, buffer		#
	la	$a1, 10000		#
	syscall				# fgets(buffer, 256, stdin)

	sw	$a0, s

	jal	expression

	bnez	$v0, main__expression_is_true
	la	$a0, msg_result_false		# char *print_val = "F";
	j	main__print_result

main__expression_is_true:
	la	$a0, msg_result_true	#
main__print_result:
	li	$v0, 4			# syscall 11: print_character
	syscall				# printf("%s", "T");

main__epi:
	pop	$ra
	end

	li	$v0, 0			#
	jr	$ra			# return 0;


#################################################################################
# .TEXT <expression>
expression:
	begin
	push	$ra
	push	$s0	

	jal		term		# int lhs = term();
	lw		$t0, s
	lb		$t1, ($t0)
	bne		$t1, '|', expression_epi

	move	$s0, $v0
	addi	$t0, $t0, 1
	sw	$t0, s
	jal	expression			# int rhs = expression();

	# Technically, or performs a
	# bitwise or, but since we're
	# only dealing with 0 and 1,
	# it's the same as a logical or.
	or	$v0, $v0, $s0			# return lhs || rhs;

expression_epi:
	pop	$s0
	pop	$ra
	end
	jr	$ra

#################################################################################
# .TEXT <term>
term:
	begin		
	push	$ra
	push	$s0

	jal	value
	lw	$t0, s
	lb	$t1, ($t0)
	bne	$t1, '&', term__epi		# if (*s != '&') return lhs;

	move	$s0, $v0
	addi	$t0, $t0, 1
	sw	$t0, s
	jal	term

	and	$v0, $v0, $s0			# return lhs && rhs;

term__epi:
	pop	$s0
	pop	$ra
	end
	jr	$ra

#################################################################################
# .TEXT <value>
value:
	begin
	push	$ra

	li	$v0, 1				# int retval;

	lw	$t0, s
	lb	$t1, ($t0)
	beq	$t1, 'T', value_incre		# if (*s == 'T') retval = 1;
	li	$v0, 0				# else retval = 0;

value_incre:
	addi	$t0, $t0, 1
	sw	$t0, s

value__epi:
	pop	$ra
	end
	jr	$ra


