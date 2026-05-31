# COMP1521 22T2 ... final exam, question 8

	.data

# char default_char = ' ';
default_char:	.byte ' '


	.text
# void move_disks(char size, char *target, char *peg1, char *peg2) {
move_disks:
move_disks_prologue:
	begin
	push	$ra
	push	$s0
	push	$s1
	push	$s2
	push	$s3
	push	$s4
	push	$s5
	push	$s6
	move	$s0, $a0
	move	$s1, $a1
	move	$s2, $a2
	move	$s3, $a3	

move_disk_body:
	la	$s0, default_char	# $s0 = peg_max
	li	$s1, 0			# $s1 = source
	li	$s2, 0			# $s2 = other
	move	$s3, $a0		# $s3 = size
	move	$s4, $a1		# $s4 = target

move_disks__for_init:
	li	$t3, 0			# $t3 = i

move_disks__for_cond:
	add	$t4, $a2, $t3
	lb	$t4, ($t4)		# $t4 = peg1[i]
	bne	$t4, '\0', move_disks__for_body
	b	move_disks__for_post


move_disks_end:



move_disks_epilogue:


	pop		$s0
	pop		$ra
	end
	jr		$ra


	.text
# char *find_lowest_target(char *target) {
find_lowest_target:
	lb		$t0, ($a0)
	beq		$t0, ' ', find_lowest_target__return

	addi	$a0, 1
	b		find_lowest_target__return

find_lowest_target__return:
	move	$v0, $a0
	jr	$ra
