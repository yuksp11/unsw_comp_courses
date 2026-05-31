# A simple MIPS program that calculates the Gaussian sum between two numbers

# int main(void)
# {
#   int number1, number2;
#
#   printf("Enter first number: ");
#   scanf("%d", &number1);
#
#   printf("Enter second number: ");
#   scanf("%d", &number2);
#
#   int gaussian_sum = ((number2 - number1 + 1) * (number1 + number2)) / 2;
#
#   printf("The sum of all numbers between %d and %d (inclusive) is: %d\n", number1, number2, gaussian_sum);
#
#   return 0;
# }

main:
	la $a0, prompt1 #printing the string
	li $v0, 4
	syscall #system call
	
	li $v0, 5 #reading numnber 1
	syscall

	move $t0, $v0 #setting a temporary variable to save the value of number 1 in v0

	la $a0, prompt2 #printing the string
	li $v0, 4
	syscall #system call
	
	li $v0, 5 #reading number 2
	syscall

	move $t1, $v0 #setting another temporary variable to save the value of number 2 in v0

	# gaussian sum
	sub $t3, $t1, $t0 #num2-num1, storing in t3
	add $t4, $t3, 1 #above result + 1
	add $t5, $t0, $t1 #num1+num2
	mul $t6, $t4, $t5 #(number2 - number1 + 1) * (number1 + number2)
	div $t7, $t6, 2 #above result / 2

	la $a0, answer1 #printing the string
	li $v0, 4
	syscall #system call

	# printf %d, num1
	move $a0, $t0
	li $v0, 1
	syscall

	la $a0, answer2 #printing 'and'
	li $v0, 4
	syscall #system call

	# printf %d, num2
	move $a0, $t1
	li $v0, 1
	syscall

	la $a0, answer3 #printing the string
	li $v0, 4
	syscall #system call

	# printf %d, gaussian_sum
	move $a0, $t7
	li $v0, 1
	syscall

	li	$a0, '\n'       # printf("%c", '\n');
	li	$v0, 11
	syscall

	li	$v0, 0
	jr	$ra		# return

.data
prompt1: 
	.asciiz "Enter first number: "
prompt2: 
	.asciiz "Enter second number: "
answer1: 
	.asciiz "The sum of all numbers between "
answer2: 
	.asciiz " and "
answer3: 
	.asciiz " (inclusive) is: "
