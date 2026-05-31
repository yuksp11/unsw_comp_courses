# Sieve of Eratosthenes
# https://en.wikipedia.org/wiki/Sieve_of_Eratosthenes
# Yuktha Pathi, 14/03/2026

# Constants
ARRAY_LEN = 1000

main:
	# Registers:
	#  - $t0: i
	#  - $t1: j
	#  - $t2: prime[i]
	#  - $t4: address temp

	li	$t0, 2			# int i = 2;
outer_loop:
	bge	$t0, ARRAY_LEN, end	# if (i >= ARRAY_LEN) goto end

	# Load prime[i]
	la	$t4, prime		# base address
	add	$t4, $t4, $t0		# &prime[i]
	lb	$t2, ($t4)		# t2 = prime[i]

	beq	$t2, 0, outer_step	# if (prime[i] == 0) goto outer_step
	
	li	$v0, 1		# syscall 1: print_int
	move	$a0, $t0
	syscall			# printf("%d\n", i);

	li	$v0, 11		# syscall 11: print_char
	li	$a0, '\n'	# 
	syscall			# printf("%c", '\n');

	mul	$t1, $t0, 2	# int j = 2 * i;
inner_loop:
	bge	$t1, ARRAY_LEN, outer_step	# if (j >= ARRAY_LEN) goto outer_step
	# prime[j] = 0;
	la	$t4, prime		# base address, &prime[0]
	add	$t4, $t4, $t1		# &prime[j]
	sb	$zero, ($t4)		# prime[i] = 0, store 0 at that address

	add	$t1, $t1, $t0		# j += i;
	j	inner_loop		# };

outer_step:
	addi	$t0, $t0, 1		# i++;
	j	outer_loop		# };
end:
	li	$v0, 0
	jr	$ra			# return 0;

	.data
prime:
	.byte	1:ARRAY_LEN		# uint8_t prime[ARRAY_LEN] = {1, 1, ...};
