# this code reads 1 integer and prints it
# add code so that prints 1 iff
# the least significant (bottom) byte of the number read
# is equal to the 2nd least significant byte
# and it prints 0 otherwise


main:
	li		$v0, 5
	syscall
	move	$t0, $v0	# value

	and		$t1, $t0, 0xFF	# lsb_1

	srl		$t2, $t0, 8
	and		$t2, $t2, 0xFF	# lsb_2

	beq		$t1, $t2, equal

	li		$a0, 0
	li		$v0, 1		# printf("%d\n", x);
	syscall

	li		$a0, '\n'	# printf("%c", '\n');
	li		$v0, 11
	syscall
	j		end

equal:
	li		$a0, 1
	li		$v0, 1		# printf("%d\n", x);
	syscall

	li		$a0, '\n'	# printf("%c", '\n');
	li		$v0, 11
	syscall
end:
	jr		$ra

