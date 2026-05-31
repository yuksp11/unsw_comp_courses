# Read a number n and print the first n tetrahedral numbers
# https://en.wikipedia.org/wiki/Tetrahedral_number
#
# Before starting work on this task, make sure you set your tab-width to 8!
# It is also suggested to indent with tabs only.
#
# Yuktha Pathi, 01/03/2026

#![tabsize(8)]

main:				# int main(void) 
	#Locals
	# $t0 how_many
	# $t1 n
	# $t2 total
	# $t3 j
	# $t4 i

	la	$a0, prompt	# printf("Enter how many: ");
	li	$v0, 4
	syscall

	li	$v0, 5		# scanf("%d", number);
	syscall

	move	$t0, $v0

	li $t1, 1 # n = 1

loop_outer:
	bgt $t1, $t0, end # if n > how_many goto end
	li $t2, 0 # total = 0;
	li $t3, 1 # j = 1;

loop_middle:
	bgt $t3, $t1, loop_outer_print_step # if j > n goto end
	li $t4, 1 # i = 1

loop_inner:
	bgt $t4, $t3, loop_middle_step # if i > j goto end
	add $t2, $t2, $t4 # total = total + i;
	addi $t4, $t4, 1 # i = i + 1;

	b loop_inner # }

loop_middle_step:
	addi $t3, $t3, 1 # j = j + 1;
	b loop_middle # }

loop_outer_print_step:
	move $a0, $t2		
	li	$v0, 1		# printf("%d", total);
	syscall

	li	$a0, '\n'	# printf("%c", '\n');
	li	$v0, 11
	syscall
	addi $t1, $t1, 1 # n = n + 1;
	b loop_outer # }

end:
	li	$v0, 0
	jr	$ra		# return 0

	.data
prompt:
	.asciiz "Enter how many: "
