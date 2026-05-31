# Yuktha Pathi, 14/03/2026

########################################################################
# .DATA
# Here are some handy strings for use in your code.

	.data
prompt_str:
	.asciiz "Enter a random seed: "
result_str:
	.asciiz "The random result is: "

########################################################################
# .TEXT <main>
	.text
main:

	# Args: void
	# Returns: int
	#
	# Frame:	[...]
	# Uses: 	[...]
	# Clobbers:	[...]
	#
	# Locals:
	#   - $t0: random_seed
	#   - $t1: value
	#
	# Structure:
	#   - main
	#     -> [prologue]
	#     -> [body]
	#     -> [epilogue]

main__prologue:
	begin
	push	$ra

main__body:
	li	$v0, 4					
	la	$a0, prompt_str		# printf("Enter a random seed: ");
	syscall	

	li	$v0, 5			# syscall 5: read_int
	syscall				#
	move	$t0, $v0		# scanf("%d", &random_seed);

	# seed_rand(random_seed);
	move	$a0, $t0	
	jal	seed_rand

	# int value = rand(100);
	li	$a0, 100
	jal	rand
	move	$t1, $v0

	# value = add_rand(value);
	move	$a0, $t1
	jal	add_rand
	move	$t1, $v0

	# value = sub_rand(value);
	move	$a0, $t1
	jal	sub_rand
	move	$t1, $v0

	# value = seq_rand(value);
	move	$a0, $t1
	jal	seq_rand
	move	$t1, $v0

	# printf("The random result is: %d\n", value);
	li	$v0, 4					
	la	$a0, result_str	# printf("The random result is: ");
	syscall	

	li	$v0, 1		# syscall 1: print_int
	move	$a0, $t1
	syscall			# printf("%d\n", i);

	li	$v0, 11		# syscall 11: print_char
	li	$a0, '\n'	# 
	syscall			# printf("%c", '\n');

main__epilogue:
	pop	$ra
	end

	li	$v0, 0
	jr	$ra				# return 0;

########################################################################
# .TEXT <add_rand>
	.text
add_rand:
	# Args:
	#   - $a0: int value
	# Returns: int
	#
	# Frame:	[...]
	# Uses: 	[...]
	# Clobbers:	[...]
	#
	# Locals:
	#   - ...
	#
	# Structure:
	#   - add_rand
	#     -> [prologue]
	#     -> [body]
	#     -> [epilogue]

add_rand__prologue:
	begin
	push	$ra
	push	$s0

add_rand__body:
	move	$s0, $a0	# Save incoming value into $s0

	# rand(0xFFFF);
	li	$a0, 0xFFFF
	jal	rand

	# return value + rand(0xFFFF);
	addu	$v0, $s0, $v0

add_rand__epilogue:
	pop	$s0
	pop	$ra

	end

	jr	$ra


########################################################################
# .TEXT <sub_rand>
	.text
sub_rand:
	# Args:
	#   - $a0: int value
	# Returns: int
	#
	# Frame:	[...]
	# Uses: 	[...]
	# Clobbers:	[...]
	#
	# Locals:
	#   - ...
	#
	# Structure:
	#   - sub_rand
	#     -> [prologue]
	#     -> [body]
	#     -> [epilogue]

sub_rand__prologue:
	begin
	push	$ra
	push	$s0

sub_rand__body:
	move	$s0, $a0	# Save incoming value into $s0

	# rand(value);
	move	$a0, $s0
	jal	rand

	# return value - rand(value);
	subu	$v0, $s0, $v0

sub_rand__epilogue:
	pop	$s0
	pop	$ra

	end

	jr	$ra

########################################################################
# .TEXT <seq_rand>
	.text
seq_rand:
	# Args:
	#   - $a0: int value
	# Returns: int
	#
	# Frame:	[...]
	# Uses: 	[...]
	# Clobbers:	[...]
	#
	# Locals:
	#   - $s0: int value
	#   - $s1: int i
	#   - $s2: int limit
	#
	# Structure:
	#   - seq_rand
	#     -> [prologue]
	#     -> [body]
	#     -> [epilogue]

seq_rand__prologue:
	begin
	push	$ra
	push	$s0	# save value
	push	$s1	# save i
	push	$s2	# save limit

seq_rand__body:
	move	$s0, $a0	# Save incoming value into $s0
	# int limit = rand(100);
	li	$a0, 100
	jal	rand
	move	$s2, $v0	# storing int limit = $t0

	li	$s1, 0		# int i = 0;

seq_rand_loop:
	bge	$s1, $s2, seq_rand_loop_end	# if (i >= limit) goto seq_rand__epilogue
	# value = add_rand(value);
	move	$a0, $s0
	jal	add_rand
	move	$s0, $v0	# storing int value = $s0
	
	addi	$s1, $s1, 1	# i ++
	j	seq_rand_loop	# };

seq_rand_loop_end:
	move	$v0, $s0	# move into $v0 the value from $s0

seq_rand__epilogue:
	pop	$s2
	pop	$s1
	pop	$s0
	pop	$ra

	end
	
	jr	$ra



##
## The following are two utility functions, provided for you.
##
## You don't need to modify any of the following,
## but you may find it useful to read through.
## You'll be calling these functions from your code.
##

OFFLINE_SEED = 0x7F10FB5B

########################################################################
# .DATA
	.data
	
# int random_seed;
	.align 2
random_seed:
	.space 4


########################################################################
# .TEXT <seed_rand>
	.text
seed_rand:
# DO NOT CHANGE THIS FUNCTION

	# Args:
	#   - $a0: unsigned int seed
	# Returns: void
	#
	# Frame:	[]
	# Uses:		[$a0, $t0]
	# Clobbers:	[$t0]
	#
	# Locals:
	#   - $t0: offline_seed
	#
	# Structure:
	#   - seed_rand

	li	$t0, OFFLINE_SEED		# const unsigned int offline_seed = OFFLINE_SEED;
	xor	$t0, $a0			# random_seed = seed ^ offline_seed;
	sw	$t0, random_seed

	jr	$ra				# return;

########################################################################
# .TEXT <rand>
	.text
rand:
# DO NOT CHANGE THIS FUNCTION

	# Args:
	#   - $a0: unsigned int n
	# Returns:
	#   - $v0: int
	#
	# Frame:    []
	# Uses:     [$a0, $v0, $t0]
	# Clobbers: [$v0, $t0]
	#
	# Locals:
	#   - $t0: int rand
	#
	# Structure:
	#   - rand

	lw	$t0, random_seed 		# unsigned int rand = random_seed;
	multu	$t0, 0x5bd1e995  		# rand *= 0x5bd1e995;
	mflo	$t0
	addiu	$t0, 12345       		# rand += 12345;
	sw	$t0, random_seed 		# random_seed = rand;

	remu	$v0, $t0, $a0    
	jr	$ra              		# return rand % n;
