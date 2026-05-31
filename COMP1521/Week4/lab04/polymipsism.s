########################################################################
# .DATA
	.data
err_full_object_str:
	.asciiz "error: tried to add fn to full object\n"

err_find_fn_str:
	.asciiz "error: could not find function\n"

########################################################################
# .TEXT <make_object>
	.text
make_object:
	
	# Args:
	#   - $a0: void *data
	#   - $a1: size_t fn_capacity
	#
	# Returns: object
	#
	# Registers:
	#   - Frame:	[...]
	#   - Uses:	[...]
	#   - Clobbers:	[...]
	#
	# Locals:
	#   - ...
	#
	# Structure
	#   - make_object
	#     -> [prologue]
	#     -> [body]
	#     -> [epilogue]


make_object__prologue:
	begin
	push	$ra
	push	$s0
	push	$s1
	push	$s2

make_object__body:
	move	$s0, $a0		# $s0 = data
	move	$s1, $a1		# $s1 = fn_capacity

	# object_size(fn_capacity)
	move	$a0, $s1
	jal	object_size

	# bumpalo(object_size(...))
	move	$a0, $v0
	jal	bumpalo

	move	$s2, $v0		

	# *obj_data(obj) = data
	move	$a0, $s2
	jal	obj_data
	sw	$s0, ($v0)

	# *obj_capacity(obj) = fn_capacity
	move	$a0, $s2
	jal	obj_capacity
	sw	$s1, ($v0)

	# *obj_len(obj) = 0
	move	$a0, $s2
	jal	obj_len
	sw	$zero, ($v0)

	move	$v0, $s2		

make_object__epilogue:
	pop	$s2
	pop	$s1
	pop	$s0
	pop	$ra
	end

	jr	$ra

########################################################################
# .TEXT <obj_define>
	.text
obj_define:	

	# Args:
	#   - $a0: void *data
	#   - $a1: char *fn_name
	#   - $a2: void *fn_ptr
	#
	# Returns: object
	#
	# Registers:
	#   - Frame:	[...]
	#   - Uses:	[...]
	#   - Clobbers:	[...]
	#
	# Locals:
	#   - ...
	#
	# Structure
	#   - obj_define
	#     -> [prologue]
	#     -> [body]
	#     -> [epilogue]

obj_define__prologue:
	begin
	push	$ra
	push	$s0
	push	$s1
	push	$s2
	push	$s3
	push	$s4

obj_define__body:
	move	$s0, $a0		
	move	$s1, $a1		
	move	$s2, $a2		

	# fn_capacity = *obj_capacity(obj)
	move	$a0, $s0
	jal	obj_capacity
	lw	$s3, ($v0)		

	# fn_len = *obj_len(obj)
	move	$a0, $s0
	jal	obj_len
	lw	$s4, ($v0)		

	# if (fn_len >= fn_capacity) 
	blt	$s4, $s3, obj_define__else

	li	$v0, 4
	la	$a0, err_full_object_str
	syscall

	li	$v0, 17
	li	$a0, 1
	syscall

obj_define__else:
	# *obj_nth_fn_name(obj, fn_len) = fn_name
	move	$a0, $s0
	move	$a1, $s4
	jal	obj_nth_fn_name
	sw	$s1, ($v0)

	# *obj_nth_fn_ptr(obj, fn_len) = fn_ptr
	move	$a0, $s0
	move	$a1, $s4
	jal	obj_nth_fn_ptr
	sw	$s2, ($v0)

	# *obj_len(obj) = fn_len + 1
	move	$a0, $s0
	jal	obj_len
	addi	$s4, $s4, 1
	sw	$s4, ($v0)

	move	$v0, $s0		

obj_define__epilogue:
	pop	$s4
	pop	$s3
	pop	$s2
	pop	$s1
	pop	$s0
	pop	$ra
	end

	jr	$ra

########################################################################
# .TEXT <obj_call>
	.text
obj_call:

	# Args:
	#   - $a0: object obj
	#   - $a1: char *fn
	#
	# Returns: void *
	#
	# Registers:
	#   - Frame:	[$ra, $s0, $s1, $s2, $s3, $s4]
	#   - Uses:	[$v0, $a0, $a1, $s0, $s1, $s2, $s3, $s4]
	#   - Clobbers:	[$v0, $a0, $a1]
	#
	# Locals:
	#   - $s0: object obj
	#   - $s1: char *fn
	#   - $s2: size_t len
	#   - $s3: size_t i
	#   - $s4: void *fn_ptr(void *)
	#
	# Structure
	#   - obj_call
	#     -> [prologue]
	#     -> [body]
	#     -> [epilogue]

obj_call__prologue:
	begin
	push	$ra
	push	$s0
	push	$s1
	push	$s2
	push	$s3
	push	$s4

obj_call__body:
	move	$s0, $a0		# $s0 = obj
	move	$s1, $a1		# $s1 = fn

	# len = *obj_len(obj)
	move	$a0, $s0
	jal	obj_len
	lw	$s2, ($v0)		# $s2 = len

	li	$s3, 0			# i = 0

obj_call__loop_cond:
	bge	$s3, $s2, obj_call__not_found

obj_call__loop_body:
	# $a0 = *obj_nth_fn_name(obj, i)
	move	$a0, $s0
	move	$a1, $s3
	jal	obj_nth_fn_name
	lw	$a0, ($v0)

	# streq(*obj_nth_fn_name(obj, i), fn)
	move	$a1, $s1
	jal	streq

	beqz	$v0, obj_call__loop_next

	# match: load fn_ptr
	move	$a0, $s0
	move	$a1, $s3
	jal	obj_nth_fn_ptr
	lw	$s4, ($v0)		# $s4 = fn_ptr

	# call fn_ptr(*obj_data(obj))
	move	$a0, $s0
	jal	obj_data
	lw	$a0, ($v0)		# $a0 = *obj_data(obj)

	jalr	$s4			# fn_ptr(data)

	b	obj_call__epilogue

obj_call__loop_next:
	addi	$s3, $s3, 1
	b	obj_call__loop_cond

obj_call__not_found:
	li	$v0, 4
	la	$a0, err_find_fn_str
	syscall

	li	$v0, 17
	li	$a0, 1
	syscall

obj_call__epilogue:
	pop	$s4
	pop	$s3
	pop	$s2
	pop	$s1
	pop	$s0
	pop	$ra
	end

	jr	$ra

########################################################################
# @[multifile(polymipsism.s, provided.s, constants.s)]
#  (the above comment is for mipsy editor features)
