# read a mark and print the corresponding UNSW grade
#
# Before starting work on this task, make sure you set your tab-width to 8!
# It is also suggested to indent with tabs only.
#
# Yuktha Pathi, 01/03/2026

#![tabsize(8)]

# Constants
FL = 50
PS = 65
CR = 75
DN = 85

main:
	la	$a0, prompt	# printf("Enter a mark: ");
	li	$v0, 4
	syscall

	li	$v0, 5		# scanf("%d", mark);
	syscall

	move $t0, $v0

	blt $t0, FL, print_fl # if mark < FL, goto print_fl
	blt $t0, PS, print_ps # if mark < PS, goto print_ps
	blt $t0, CR, print_cr # if mark < CR, goto print_cr
	blt $t0, DN, print_dn # if mark < DN, goto print_dn
	j print_hd # else jump to HD 


print_fl:
	la	$a0, fl		# printf("FL\n");
	li	$v0, 4
	syscall
	j end # jump to the end

print_ps:
	la	$a0, ps		# printf("FL\n");
	li	$v0, 4
	syscall
	j end

print_cr:
	la	$a0, cr		# printf("FL\n");
	li	$v0, 4
	syscall
	j end

print_dn:
	la	$a0, dn		# printf("FL\n");
	li	$v0, 4
	syscall
	j end

print_hd:
	la	$a0, hd		# printf("FL\n");
	li	$v0, 4
	syscall
	j end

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
