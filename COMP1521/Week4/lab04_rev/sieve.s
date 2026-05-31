# Sieve of Eratosthenes
# https://en.wikipedia.org/wiki/Sieve_of_Eratosthenes
# YOUR-NAME-HERE, DD/MM/YYYY

# Constants
ARRAY_LEN = 1000

main:
	li	$t0, 2			# i = 2

outer_loop:
	bge	$t0, ARRAY_LEN, end

if_cond:
	lb	$t2, prime($t0)	# prime[i]

	beqz	$t2, outer_loop_iter

	move	$a0, $t0
	li	$v0, 1
	syscall

	li	$v0, 11		# syscall 11: print_char
	li	$a0, '\n'	# 
	syscall			# printf("%c", '\n');

	mul	$t3, $t0, 2	# j = 2 * i

inner_loop:
	bge	$t3, ARRAY_LEN, outer_loop_iter

	sb	$0, prime($t3)	# prime[j] = 0;

	add	$t3, $t3, $t0

	j	inner_loop

outer_loop_iter:
	addi	$t0, $t0, 1

	j	outer_loop

end:
	li	$v0, 0
	jr	$ra			# return 0;

	.data
prime:
	.byte	1:ARRAY_LEN		# uint8_t prime[ARRAY_LEN] = {1, 1, ...};
