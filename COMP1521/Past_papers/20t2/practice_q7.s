# this code reads 1 integer and prints it
# change it to read integers until their sum is >= 42
# and then print theintgers read in reverse order

# $t0: i
# $t1: sum
# $t2: x

main:
	li		$t0, 0		# int i = 0;
	li		$t1, 0		# int sum = 0;

loop_scan:
	bge		$t1, 42, loop_scan_end

	li		$v0, 5		# scanf("%d", &x);
	syscall	
	move	$t2, $v0	# int x;

	mul		$t3, $t0, 4
	sw		$t2, numbers($t3)	# numbers[i] = x;	
	
	addi	$t0, $t0, 1			# i++;
	add		$t1, $t1, $t2		# sum += x;

	j		loop_scan

loop_scan_end:

loop_print:
	ble		$t0, 0, loop_print_end

	addi	$t0, $t0, -1		# i--;

	mul		$t5, $t0, 4			
	lw		$a0, numbers($t5)	# numbers[i]
	# printf("%d\n", numbers[i]);
	li		$v0, 1
	syscall

	li		$a0, '\n'	# printf("%c", '\n');
	li		$v0, 11
	syscall

	j		loop_print

loop_print_end:
end:
	li		$v0, 0		# return 0
	jr		$ra

	.data
numbers:
	.space	4*1000			# int numbers[1000]
