	.text
main:
	li 	$t0, 0x12345678
        sw 	$t0, my_word

	lb	$t1, my_word

	jr	$ra

	.data
my_word:        
	.space 4