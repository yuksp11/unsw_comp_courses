# Reads a 4-byte value and reverses the byte order, then prints it

########################################################################
# .TEXT <main>
main:
	# Locals:
	#	- $t0: int network_bytes
	#	- $t1: int computer_bytes
	#	- $t2: uint32_t byte_mask (0xFF)
	#	- $t3: temp


	li	$v0, 5		# scanf("%d", &network_bytes);
	syscall

	move	$t0, $v0
	li	$t1, 0		# computer_bytes = 0;
	li	$t2, 0xFF	# byte_mask = 0xFF

	# computer_bytes |= (network_bytes & byte_mask) << 24;
	and	$t3, $t0, $t2	# t3 = network_bytes & 0xFF
	sll	$t3, $t3, 24	# t3 <<= 24
	or	$t1, $t1, $t3	# computer_bytes |= t3

	# computer_bytes |= (network_bytes & (byte_mask << 8)) << 8;
	# byte_mask << 8 = 0xFF00
	sll	$t2, $t2, 8
	and	$t3, $t0, $t2
	sll	$t3, $t3, 8
	or	$t1, $t1, $t3

	# computer_bytes |= (network_bytes & (byte_mask << 16)) >> 8;
	# byte_mask << 16 = 0xFF0000 
	sll	$t2, $t2, 8	
	and	$t3, $t0, $t2	
	srl	$t3, $t3, 8	
	or	$t1, $t1, $t3	

	# computer_bytes |= (network_bytes & (byte_mask << 24)) >> 24;
	# byte_mask << 24 = 0xFF000000 
	sll	$t2, $t2, 8	
	and	$t3, $t0, $t2	
	srl	$t3, $t3, 24	
	or	$t1, $t1, $t3	

	move	$a0, $t1	# printf("%d\n", computer_bytes);
	li	$v0, 1
	syscall

	li	$a0, '\n'	# printf("%c", '\n');
	li	$v0, 11
	syscall

main__end:
	li	$v0, 0		# return 0;
	jr	$ra
