# return the number of peaks in an array of integers
#
# A peak is a value that is both preceded and succeeded
# by a value smaller than itself
#
# ie:
# Both the value before and the value after the current value
# are smaller than the current value
#
# eg:
# [1, 3, 2, 5, 4, 4, 9, 0, 1, -9, -5, -7]
#     ^     ^        ^     ^       ^
# The value 3, 5, 9, 1, -5 are all peaks in this array
# So your function should return 5

.text
.globl final_q4

# $t0: array
# $t1: length
# $t2: total
# $t3: i
# $t4: length - 1

final_q4:
	# YOU DO NOT NEED TO CHANGE THE LINES ABOVE HERE

	move	$t0, $a0	# array
	move	$t1, $a1	# length
	
	li	$t2, 0		# int total = 0
	li	$t3, 1		# int i = 1

	sub	$t4, $t1, 1	# length - 1

loop:
	bge	$t3, $t4, end	# if (i >= length - 1) goto end

	mul	$t5, $t3, 4	# i * 4 to make space for each int
	add	$t9, $t0, $t5	# base + i*4
	lw	$t6, ($t9)      # array[i]
	lw	$t7, -4($t9)	# array[i - 1]  (one int behind)
	lw   	$t8, 4($t9)     # array[i + 1]  (one int ahead)

	# if array[i] <= array[i - 1] goto loop_end
	ble	$t6, $t7, loop_end

	# array[i] <= array[i + 1] goto loop_end
	ble	$t6, $t8, loop_end

	addi	$t2, $t2, 1	# total++;

loop_end:
	addi	$t3, $t3, 1	# i++;
	j	loop		# }

end:
	move 	$v0, $t2
	jr	$ra

# ADD ANY EXTRA FUNCTIONS BELOW THIS LINE
