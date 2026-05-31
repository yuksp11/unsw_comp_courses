# Reads a 4-byte value and reverses the byte order, then prints it
MASK = 0xFF

########################################################################
# .TEXT <main>
main:
	# Locals:
	#	- $t0: int network_bytes
	#	- $t1: int computer_bytes
	#	- $t2: byte_mask


	li	$v0, 5		# scanf("%d", &x);
	syscall
	move	$t0, $v0	# network_bytes

	li	$t1, 0 		# int32_t computer_bytes = 0;
	li	$t2, MASK	# uint32_t byte_mask = BYTE_MASK;

	and	$t3, $t0, $t2	# network_bytes & byte_mask
	sll	$t1, $t3, 24	# (network_bytes & byte_mask) << 24
	# can skip or the first time because computer_bytes is empty

	# computer_bytes |= (network_bytes & (byte_mask << 8)) << 8;
	sll	$t2, $t2, 8
	and	$t3, $t0, $t2
	sll	$t3, $t3, 8
	or	$t1, $t1, $t3

	# computer_bytes |= (network_bytes & (byte_mask << 16)) >> 8;
	sll	$t2, $t2, 8
	and	$t3, $t0, $t2
	srl	$t3, $t3, 8
	or	$t1, $t1, $t3

	# computer_bytes |= (network_bytes & (byte_mask << 24)) >> 24;
	sll	$t2, $t2, 8
	and	$t3, $t0, $t2
	srl	$t3, $t3, 24
	or	$t1, $t1, $t3

	move	$a0, $t1	# printf("%d\n", x);
	li	$v0, 1
	syscall

	li	$a0, '\n'	# printf("%c", '\n');
	li	$v0, 11
	syscall

main__end:
	li	$v0, 0		# return 0;
	jr	$ra
