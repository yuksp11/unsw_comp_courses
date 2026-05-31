################################################################################
# COMP1521 26T1 -- Assignment 1 -- MIPS Metro!
#
#
# !!! IMPORTANT !!!
# Before starting work on the assignment, make sure you set your tab-width to 8!
# It is also suggested to indent with tabs only.
# Instructions to configure your text editor can be found here:
#   https://cgi.cse.unsw.edu.au/~cs1521/26T1/resources/mips-editors.html
# !!! IMPORTANT !!!
#
#
# This program was written by Yuktha Pathi (z5324137)
# on 11/03/2026
#
# Version 1.0 (2026-03-02): Team COMP1521 <cs1521@cse.unsw.edu.au>
#
################################################################################

#![tabsize(8)]

# ------------------------------------------------------------------------------
#                                   Constants
# ------------------------------------------------------------------------------

# -------------------------------- C Constants ---------------------------------
TRUE = 1
FALSE = 0

JUMP_KEY = 'w'
LEFT_KEY = 'a'
CROUCH_KEY = 's'
RIGHT_KEY = 'd'
TICK_KEY = '\''
QUIT_KEY = 'q'

ACTION_DURATION = 3
CHUNK_DURATION = 10

SCROLL_SCORE_BONUS = 1
TRAIN_SCORE_BONUS = 1
BARRIER_SCORE_BONUS = 2
CASH_SCORE_BONUS = 3

MAP_HEIGHT = 20
MAP_WIDTH = 5
PLAYER_ROW = 1

PLAYER_RUNNING = 0
PLAYER_CROUCHING = 1
PLAYER_JUMPING = 2

STARTING_COLUMN = MAP_WIDTH / 2

TRAIN_CHAR = 't'
BARRIER_CHAR = 'b'
CASH_CHAR = 'c'
EMPTY_CHAR = ' '
WALL_CHAR = 'w'
RAIL_EDGE = '|'

SAFE_CHUNK_INDEX = 0
NUM_CHUNKS = 14

# --------------------- Useful Offset and Size Constants -----------------------

# struct BlockSpawner offsets
BLOCK_SPAWNER_NEXT_BLOCK_OFFSET = 0
BLOCK_SPAWNER_SAFE_COLUMN_OFFSET = 20
BLOCK_SPAWNER_SIZE = 24

# struct Player offsets
PLAYER_COLUMN_OFFSET = 0
PLAYER_STATE_OFFSET = 4
PLAYER_ACTION_TICKS_LEFT_OFFSET = 8
PLAYER_ON_TRAIN_OFFSET = 12
PLAYER_SCORE_OFFSET = 16
PLAYER_SIZE = 20

SIZEOF_PTR = 4


# ------------------------------------------------------------------------------
#                                 Data Segment
# ------------------------------------------------------------------------------
	.data

# !!! DO NOT ADD, REMOVE, OR MODIFY ANY OF THESE DEFINITIONS !!!

# ----------------------------- String Constants -------------------------------

print_welcome__msg_1:
	.asciiz "Welcome to MIPS Metro!\n"
print_welcome__msg_2_1:
	.asciiz "Use the following keys to control your character: ("
print_welcome__msg_2_2:
	.asciiz "):\n"
print_welcome__msg_3:
	.asciiz ": Move left\n"
print_welcome__msg_4:
	.asciiz ": Move right\n"
print_welcome__msg_5_1:
	.asciiz ": Crouch ("
print_welcome__msg_5_2:
	.asciiz ")\n"
print_welcome__msg_6_1:
	.asciiz ": Jump ("
print_welcome__msg_6_2:
	.asciiz ")\n"
print_welcome__msg_7_1:
	.asciiz "or press "
print_welcome__msg_7_2:
	.asciiz " to continue moving forward.\n"
print_welcome__msg_8_1:
	.asciiz "You must crouch under barriers ("
print_welcome__msg_8_2:
	.asciiz ")\n"
print_welcome__msg_9_1:
	.asciiz "and jump over trains ("
print_welcome__msg_9_2:
	.asciiz ").\n"
print_welcome__msg_10_1:
	.asciiz "You should avoid walls ("
print_welcome__msg_10_2:
	.asciiz ") and collect cash ("
print_welcome__msg_10_3:
	.asciiz ").\n"
print_welcome__msg_11:
	.asciiz "On top of collecting cash, running on trains and going under barriers will get you extra points.\n"
print_welcome__msg_12_1:
	.asciiz "When you've had enough, press "
print_welcome__msg_12_2:
	.asciiz " to quit. Have fun!\n"

get_command__invalid_input_msg:
	.asciiz "Invalid input!\n"

main__game_over_msg:
	.asciiz "Game over, thanks for playing 😊!\n"

display_game__score_msg:
	.asciiz "Score: "

handle_collision__barrier_msg:
	.asciiz "💥 You ran into a barrier! 😵\n"
handle_collision__train_msg:
	.asciiz "💥 You ran into a train! 😵\n"
handle_collision__wall_msg:
	.asciiz "💥 You ran into a wall! 😵\n"

maybe_pick_new_chunk__column_msg_1:
	.asciiz "Column "
maybe_pick_new_chunk__column_msg_2:
	.asciiz ": "
maybe_pick_new_chunk__safe_msg:
	.asciiz "New safe column: "

get_seed__prompt_msg:
	.asciiz "Enter a non-zero number for the seed: "
get_seed__prompt_invalid_msg:
	.asciiz "Invalid seed!\n"
get_seed__set_msg:
	.asciiz "Seed set to "

TRAIN_SPRITE:
	.asciiz "🚆"
BARRIER_SPRITE:
	.asciiz "🚧"
CASH_SPRITE:
	.asciiz "💵"
EMPTY_SPRITE:
	.asciiz "  "
WALL_SPRITE:
	.asciiz "🧱"

PLAYER_RUNNING_SPRITE:
	.asciiz "🏃"
PLAYER_CROUCHING_SPRITE:
	.asciiz "🧎"
PLAYER_JUMPING_SPRITE:
	.asciiz "🤸"

# ------------------------------- Chunk Layouts --------------------------------

SAFE_CHUNK: # char[]
	.byte EMPTY_CHAR, EMPTY_CHAR, EMPTY_CHAR, EMPTY_CHAR, EMPTY_CHAR, EMPTY_CHAR, EMPTY_CHAR, EMPTY_CHAR, EMPTY_CHAR, EMPTY_CHAR, '\0',
CHUNK_1: # char[]
	.byte EMPTY_CHAR, CASH_CHAR, EMPTY_CHAR, WALL_CHAR, CASH_CHAR, CASH_CHAR, CASH_CHAR, BARRIER_CHAR, '\0',
CHUNK_2: # char[]
	.byte CASH_CHAR, EMPTY_CHAR, EMPTY_CHAR, EMPTY_CHAR, BARRIER_CHAR, EMPTY_CHAR, EMPTY_CHAR, EMPTY_CHAR, CASH_CHAR, '\0',
CHUNK_3: # char[]
	.byte EMPTY_CHAR, EMPTY_CHAR, EMPTY_CHAR, TRAIN_CHAR, TRAIN_CHAR, TRAIN_CHAR, TRAIN_CHAR, TRAIN_CHAR, TRAIN_CHAR, TRAIN_CHAR, '\0',
CHUNK_4: # char[]
	.byte EMPTY_CHAR, EMPTY_CHAR, EMPTY_CHAR, TRAIN_CHAR, TRAIN_CHAR, TRAIN_CHAR, TRAIN_CHAR, EMPTY_CHAR, CASH_CHAR, '\0',
CHUNK_5: # char[]
	.byte EMPTY_CHAR, EMPTY_CHAR, CASH_CHAR, TRAIN_CHAR, TRAIN_CHAR, TRAIN_CHAR, EMPTY_CHAR, TRAIN_CHAR, EMPTY_CHAR, EMPTY_CHAR, '\0',
CHUNK_6: # char[]
	.byte EMPTY_CHAR, EMPTY_CHAR, CASH_CHAR, BARRIER_CHAR, EMPTY_CHAR, EMPTY_CHAR, CASH_CHAR, CASH_CHAR, EMPTY_CHAR, BARRIER_CHAR, '\0'
CHUNK_7: # char[]
	.byte EMPTY_CHAR, EMPTY_CHAR, EMPTY_CHAR, WALL_CHAR, WALL_CHAR, WALL_CHAR, WALL_CHAR, WALL_CHAR, WALL_CHAR, WALL_CHAR, '\0',
CHUNK_8: # char[]
	.byte CASH_CHAR, EMPTY_CHAR, CASH_CHAR, EMPTY_CHAR, CASH_CHAR, EMPTY_CHAR, CASH_CHAR, EMPTY_CHAR, CASH_CHAR, EMPTY_CHAR, '\0',
CHUNK_9: # char[]
	.byte CASH_CHAR, EMPTY_CHAR, EMPTY_CHAR, WALL_CHAR, TRAIN_CHAR, TRAIN_CHAR, TRAIN_CHAR, TRAIN_CHAR, TRAIN_CHAR, '\0',
CHUNK_10: # char[]
	.byte CASH_CHAR, CASH_CHAR, CASH_CHAR, CASH_CHAR, CASH_CHAR, CASH_CHAR, CASH_CHAR, CASH_CHAR, CASH_CHAR, CASH_CHAR, '\0',
CHUNK_11: # char[]
	.byte EMPTY_CHAR, EMPTY_CHAR, CASH_CHAR, WALL_CHAR, TRAIN_CHAR, TRAIN_CHAR, TRAIN_CHAR, TRAIN_CHAR, '\0',
CHUNK_12: # char[]
	.byte EMPTY_CHAR, EMPTY_CHAR, CASH_CHAR, '\0',
CHUNK_13: # char[]
	.byte EMPTY_CHAR, EMPTY_CHAR, EMPTY_CHAR, WALL_CHAR, WALL_CHAR, '\0',

CHUNKS:	# char*[]
	.word SAFE_CHUNK, CHUNK_1, CHUNK_2, CHUNK_3, CHUNK_4, CHUNK_5, CHUNK_6, CHUNK_7, CHUNK_8, CHUNK_9, CHUNK_10, CHUNK_11, CHUNK_12, CHUNK_13

# ----------------------------- Global Variables -------------------------------

g_block_spawner: # struct BlockSpawner
	# char *next_block[MAP_WIDTH], offset 0
	.word 0, 0, 0, 0, 0
	# int safe_column, offset 20
	.word STARTING_COLUMN

g_map: # char[MAP_HEIGHT][MAP_WIDTH]
	.space MAP_HEIGHT * MAP_WIDTH

g_player: # struct Player
	# int column, offset 0
	.word STARTING_COLUMN
	# int state, offset 4
	.word PLAYER_RUNNING
	# int action_ticks_left, offset 8
	.word 0
	# int on_train, offset 12
	.word FALSE
	# int score, offset 16
	.word 0

g_rng_state: # unsigned
	.word 1

# !!! Reminder to not not add to or modify any of the above !!!
# !!! strings or any other part of the data segment.        !!!

# ------------------------------------------------------------------------------
#                                 Text Segment
# ------------------------------------------------------------------------------
	.text

############################################################
####                                                    ####
####   Your journey begins here, intrepid adventurer!   ####
####                                                    ####
############################################################

################################################################################
#
# Implement the following functions,
# and check these boxes as you finish implementing each function.
#
#  SUBSET 0
#  - [X] print_welcome
#  SUBSET 1
#  - [X] get_command
#  - [X] main
#  - [X] init_map
#  SUBSET 2
#  - [X] run_game
#  - [X] display_game
#  - [X] maybe_print_player
#  - [X] handle_command
#  SUBSET 3
#  - [X] handle_collision
#  - [X] maybe_pick_new_chunk
#  - [X] do_tick
#  PROVIDED
#  - [X] get_seed
#  - [X] rng
#  - [X] read_char
################################################################################

################################################################################
# .TEXT <print_welcome>
print_welcome:
	# Subset:   0
	#
	# Args:     None
	#
	# Returns:  None
	#
	# Frame:    []
	# Uses:     [$v0, $a0]
	# Clobbers: [$v0, $a0]
	#
	# Locals:   None
	#
	# Structure:
	#   print_welcome
	#   -> [prologue]
	#     -> body
	#   -> [epilogue]

print_welcome__prologue:
	begin
	push	$ra
print_welcome__body:
	li	$v0, 4				# syscall 4: print_string		
	la	$a0, print_welcome__msg_1			
	syscall					# printf("Welcome to MIPS Metro!\n");

	li	$v0, 4				# syscall 4: print_string		
	la	$a0, print_welcome__msg_2_1			
	syscall					# printf("Use the following keys to control your character: (")

	li	$v0, 4				# syscall 4: print_string	
	la	$a0, PLAYER_RUNNING_SPRITE			
	syscall					# printf("%s", PLAYER_RUNNING_SPRITE);

	li      $v0, 4                          # syscall 4: print_string
	la      $a0, print_welcome__msg_2_2
	syscall                                 # printf("):\n");

	li	$v0, 11				# syscall 11: print_char		
	la	$a0, LEFT_KEY			
	syscall					# printf("%c", LEFT_KEY);

	li	$v0, 4				# syscall 4: print_string
	la	$a0, print_welcome__msg_3		
	syscall					# printf(": Move left\n");

	li	$v0, 11				# syscall 11: print_char		
	la	$a0, RIGHT_KEY			
	syscall					# printf("%c", RIGHT_KEY);

	li	$v0, 4				# syscall 4: print_string		
	la	$a0, print_welcome__msg_4		
	syscall					# printf(": Move right\n");
	
	li	$v0, 11				# syscall 11: print_char		
	la	$a0, CROUCH_KEY			
	syscall					# printf("%c", CROUCH_KEY);

	li	$v0, 4				# syscall 4: print_string		
	la	$a0, print_welcome__msg_5_1		
	syscall					# printf(": Crouch (");		
	
	li	$v0, 4				# syscall 4: print_string		
	la	$a0, PLAYER_CROUCHING_SPRITE		
	syscall					# printf("%s", PLAYER_CROUCHING_SPRITE);

	li	$v0, 4				# syscall 4: print_string		
	la	$a0, print_welcome__msg_5_2		
	syscall					# printf(")\n");

	li      $v0, 11                         # syscall 11: print_char
	li      $a0, JUMP_KEY
	syscall                                 # printf("%c", JUMP_KEY);

	li      $v0, 4                          # syscall 4: print_string
	la      $a0, print_welcome__msg_6_1
	syscall                                 # printf(": Jump (");

	li      $v0, 4                          # syscall 4: print_string
	la      $a0, PLAYER_JUMPING_SPRITE
	syscall                                 # printf("%s", PLAYER_JUMPING_SPRITE);

	li      $v0, 4                          # syscall 4: print_string
	la      $a0, print_welcome__msg_6_2
	syscall                                 # printf(")\n");

	li      $v0, 4                          # syscall 4: print_string
	la      $a0, print_welcome__msg_7_1
	syscall                                 # printf("or press ");

	li      $v0, 11                         # syscall 11: print_char
	li      $a0, TICK_KEY
	syscall                                 # printf("%c", TICK_KEY);

	li      $v0, 4                          # syscall 4: print_string
	la      $a0, print_welcome__msg_7_2
	syscall                                 # printf(" to continue moving forward.\n");

	li      $v0, 4                          # syscall 4: print_string
	la      $a0, print_welcome__msg_8_1
	syscall                                 # printf("You must crouch under barriers (");

	li      $v0, 4                          # syscall 4: print_string
	la      $a0, BARRIER_SPRITE
	syscall                                 # printf("%s", BARRIER_SPRITE);

	li      $v0, 4                          # syscall 4: print_string
	la      $a0, print_welcome__msg_8_2
	syscall                                 # printf(")\n");

	li      $v0, 4                          # syscall 4: print_string
	la      $a0, print_welcome__msg_9_1
	syscall                                 # printf("and jump over trains (");

	li      $v0, 4                          # syscall 4: print_string
	la      $a0, TRAIN_SPRITE
	syscall                                 # printf("%s", TRAIN_SPRITE);

	li      $v0, 4                          # syscall 4: print_string
	la      $a0, print_welcome__msg_9_2
	syscall                                 # printf(").\n");

	li      $v0, 4                          # syscall 4: print_string
	la      $a0, print_welcome__msg_10_1
	syscall                                 # printf("You should avoid walls (");

	li      $v0, 4                          # syscall 4: print_string
	la      $a0, WALL_SPRITE
	syscall                                 # printf("%s", WALL_SPRITE);

	li      $v0, 4                          # syscall 4: print_string
	la      $a0, print_welcome__msg_10_2
	syscall                                 # printf(") and collect cash (");

	li      $v0, 4                          # syscall 4: print_string
	la      $a0, CASH_SPRITE
	syscall                                 # printf("%s", CASH_SPRITE);

	li      $v0, 4                          # syscall 4: print_string
	la      $a0, print_welcome__msg_10_3
	syscall                                 # printf(").\n");

	li      $v0, 4                          # syscall 4: print_string
	la      $a0, print_welcome__msg_11
	syscall                                 # printf("On top of collecting..extra points.\n");

	li      $v0, 4                          # syscall 4: print_string
	la      $a0, print_welcome__msg_12_1
	syscall                                 # printf("When you've had enough, press ");

	li      $v0, 11                         # syscall 11: print_char
	li      $a0, QUIT_KEY
	syscall                                 # printf("%c", QUIT_KEY);

	li      $v0, 4                          # syscall 4: print_string
	la      $a0, print_welcome__msg_12_2
	syscall                                 # printf(" to quit. Have fun!\n");

print_welcome__epilogue:
	pop	$ra
	end
	jr	$ra				# return;


################################################################################
# .TEXT <get_command>
	.text
get_command:
	# Subset:   1
	#
	# Args:     None
	#
	# Returns:  $v0: char
	#
	# Frame:    []
	# Uses:     [$v0, $a0, $ra, $t0, $t1]
	# Clobbers: [$v0, $a0, $t0, $t1]
	#
	# Locals:
	#   - $t0: char input
	#   - $t0: temp
	#
	# Structure:
	#   get_command
	#   -> [prologue]
	#     -> body
	#       -> loop
	#       -> invalid_input
	#       -> return
	#   -> [epilogue]

get_command__prologue:
	begin
	push	$ra
get_command__body:
get_command__loop:
	jal     read_char			# read_char()
   	move    $t0, $v0			# char input = read_char();

	li      $t1, QUIT_KEY
	beq     $t0, $t1, get_command__return	# if (input == QUIT_KEY)

	li      $t1, JUMP_KEY
	beq     $t0, $t1, get_command__return	# if (input == JUMP_KEY)

	li      $t1, LEFT_KEY
	beq     $t0, $t1, get_command__return	# if (input == LEFT_KEY)

	li      $t1, CROUCH_KEY
	beq     $t0, $t1, get_command__return	# if (input == CROUCH_KEY)

	li      $t1, RIGHT_KEY
	beq     $t0, $t1, get_command__return	# if (input == RIGHT_KEY)

	li      $t1, TICK_KEY
	beq     $t0, $t1, get_command__return	# if (input == TICK_KEY)

get_command__invalid_input:
	li      $v0, 4                        	# syscall 4: print_string
	la      $a0, get_command__invalid_input_msg 	
	syscall					# printf("Invalid input!\n");

	j       get_command__loop     		# };

get_command__return:
	move    $v0, $t0                     	 # return input char in $v0

get_command__epilogue:
	pop     $ra
	end
	jr      $ra				# return;


################################################################################
# .TEXT <main>
	.text
main:
	# Subset:   1
	#
	# Args:     None
	#
	# Returns:  $v0: int
	#
	# Frame:    []
	# Uses:     [$a0, $a1, $a2, $v0, $ra, $t0]
	# Clobbers: [$a0, $a1, $a2, $v0, $t0]
	#
	# Locals:
	#   - $t0: temp
	#
	# Structure:
	#   main
	#   -> [prologue]
	#     -> body
	#	-> loop
	#   -> [epilogue]

main__prologue:
	begin
    	push    $ra

main__body:
	jal     print_welcome	# print_welcome();
	jal     get_seed	# get_seed();
	la	$a0, g_map
	jal	init_map	# init_map(g_map);

main__loop:
	la	$a0, g_map
	la	$a1, g_player
	jal	display_game	# display_game(g_map, &g_player);

	jal	get_command
	move	$t0, $v0 	# get_command()

	la      $a0, g_map
	la      $a1, g_player
	la      $a2, g_block_spawner
	move    $a3, $t0
	jal     run_game	# run_game(g_map, &g_player, &g_block_spawner, char)

	# if (run_game != 0) goto main__loop
	bne	$v0, 0, main__loop 

	# printf("Game over, thanks for playing 😊!\n");
	li      $v0, 4
	la      $a0, main__game_over_msg
	syscall

	li      $v0, 0                  # return 0;

main__epilogue:
	pop     $ra
	end
	jr      $ra                     # return;



################################################################################
# .TEXT <init_map>
	.text
init_map:
	# Subset:   1
	#
	# Args:
	#   - $a0: char map[MAP_HEIGHT][MAP_WIDTH]
	#
	# Returns:  None
	#
	# Frame:    []
	# Uses:     [$a0, $v0, $t0, $t1, $t2, $ra]
	# Clobbers: [$v0, $t0, $t1, $t2]
	#
	# Locals:
	#   - $t0: i 
	#   - $t1: j 
	#   - $t2: map[i][j] address
	#
	# Structure:
	#   init_map
	#   -> [prologue]
	#     -> body
	#       -> outer loop
    	#       -> inner loop
    	#       -> hardcoded values
	#   -> [epilogue]

init_map__prologue:
	begin
	push	$ra
init_map__body:
	li	$t0, 0			# int i = 0;

init_map_outer__loop:
	# if (i >= MAP_HEIGHT) goto init_map__hardcoded
	bge	$t0, MAP_HEIGHT, init_map__hardcoded
	li	$t1, 0			# int j = 0;

init_map_inner__loop:
	# if (j >= MAP_WIDTH) goto init_map_outer__step
	bge	$t1, MAP_WIDTH, init_map_outer__step

	# map[i][j] address
	# offset = i * MAP_WIDTH + j
	mul	$t2, $t0, MAP_WIDTH
	add	$t2, $t2, $t1
	add	$t2, $a0, $t2		# address = base + offset

	# map[i][j] = EMPTY_CHAR;
	li	$v0, EMPTY_CHAR
	sb	$v0, 0($t2)		# store the byte in $t2

	addi	$t1, $t1, 1		# ++j;
	j	init_map_inner__loop	# };

init_map_outer__step:
	addi	$t0, $t0, 1		# ++i;
	j	init_map_outer__loop    # };

init_map__hardcoded:
	# map[6][0] address
	li      $t0, 6			# map height
	li      $t1, 0			# map width
	# offset = map height * MAP_WIDTH + map width
	mul	$t2, $t0, MAP_WIDTH
	add	$t2, $t2, $t1
	add	$t2, $a0, $t2

	# map[6][0] = WALL_CHAR
	li	$v0, WALL_CHAR
	sb	$v0, 0($t2)

	# map[6][1] address
	li      $t0, 6			# map height
	li      $t1, 1			# map width
	# offset = map height * MAP_WIDTH + map width
	mul	$t2, $t0, MAP_WIDTH
	add	$t2, $t2, $t1
	add	$t2, $a0, $t2

	# map[6][1] = TRAIN_CHAR;
	li	$v0, TRAIN_CHAR
	sb	$v0, 0($t2)

	# map[6][2] address
	li      $t0, 6			# map height
	li      $t1, 2			# map width
	# offset = map height * MAP_WIDTH + map width
	mul	$t2, $t0, MAP_WIDTH
	add	$t2, $t2, $t1
	add	$t2, $a0, $t2

	# map[6][2] = CASH_CHAR;
	li	$v0, CASH_CHAR
	sb	$v0, 0($t2)

	# map[8][2]address
	li      $t0, 8			# map height
	li      $t1, 2			# map width
	# offset = map height * MAP_WIDTH + map width
	mul	$t2, $t0, MAP_WIDTH
	add	$t2, $t2, $t1
	add	$t2, $a0, $t2

	# map[8][2] = BARRIER_CHAR;
	li	$v0, BARRIER_CHAR
	sb	$v0, 0($t2)

init_map__epilogue:
	pop     $ra
	end
	jr      $ra                     # return;


################################################################################
# .TEXT <run_game>
	.text
run_game:
	# Subset:   2
	#
	# Args:
	#   - $a0: char map[MAP_HEIGHT][MAP_WIDTH]
	#   - $a1: struct Player *player
	#   - $a2: struct BlockSpawner *block_spawner
	#   - $a3: char input
	#
	# Returns:  $v0: int
	#
	# Frame:    [$s0, $s1]
	# Uses:     [$a0, $a1, $a2, $a3, $v0, $t0, $s0, $s1, $ra]
	# Clobbers: [$v0, $t0]
	#
	# Locals:
	#   - $t0: temp
	#   - $s0: saved map pointer
	#   - $s1: saved player pointer
	#
	# Structure:
	#   run_game
	#   -> [prologue]
	#     -> body
	#       -> return_false
	#   -> [epilogue]

run_game__prologue:
	begin
	push	$ra
	push	$s0			# save map pointer
	push	$s1			# save player pointer
	move	$s0, $a0		# map
	move	$s1, $a1		# player
run_game__body:
	# if (input == QUIT_KEY) goto return_false
	li	$t0, QUIT_KEY
	beq	$a3, $t0, run_game__return_false

	# handle_command(map, player, block_spawner, input);
	jal	handle_command

	# return handle_collision(map, player);
	move	$a0, $s0		# map
	move	$a1, $s1		# player
	jal	handle_collision

	j	run_game__epilogue

run_game__return_false:
	li	$v0, FALSE
run_game__epilogue:
	pop	$s1
	pop	$s0
	pop     $ra
	end
	jr      $ra                     # return;


################################################################################
# .TEXT <display_game>
	.text
display_game:
	# Subset:   2
	#
	# Args:
	#   - $a0: char map[MAP_HEIGHT][MAP_WIDTH]
	#   - $a1: struct Player *player
	#
	# Returns:  None
	#
	# Frame:    [$s0, $s1, $s2, $s3]
	# Uses:     [$a0, $a1, $a2, $v0, $t2, $t3, $s0, $s1, $s2, $s3, $ra]
	# Clobbers: [$a0, $a1, $a2, $v0, $t2, $t3]
	#
	# Locals:
	#   - $s0: i
	#   - $s1: j
	#   - $s2: map pointer
	#   - $s3: player pointer
	#   - $t2: address of map[i][j]
	#   - $t3: map_char
	#
	# Structure:
	#   display_game
	#   -> [prologue]
	#     -> body
	#       -> outer loop
	#       -> inner loop
	#         -> print sprites
	#         -> inner_step
	#       -> print_score
	#   -> [epilogue]

display_game__prologue:
	begin
	push	$ra
	push	$s0			
	push	$s1	
	push	$s2			# map pointer
	push	$s3			# player pointer		
	move    $s2, $a0 
	move    $s3, $a1
display_game__body:
	li	$s0, MAP_HEIGHT
	addi	$s0, $s0, -1		# int i = MAP_HEIGHT - 1;

display_game__outer_loop:
	# if (i < 0) goto print_score
	bltz	$s0, display_game__print_score
	li	$s1, 0			# int j = 0;

display_game__inner_loop:
	# if (j >= MAP_WIDTH) goto display_game__outer_step
	bge     $s1, MAP_WIDTH, display_game__outer_step

	li	$v0, 11			# syscall 11: print_char
	li	$a0, RAIL_EDGE		
	syscall				# putchar(RAIL_EDGE);

	move	$a0, $s3		# player
	move	$a1, $s0		# i
	move	$a2, $s1		# j
	jal     maybe_print_player 	# maybe_print_player(player, i, j)
	
	# if (maybe_print_player(player, i, j) != 0) goto inner_loop_end
	bne	$v0, 0, display_game__inner_loop_end

	# map[i][j] address
	# offset = i * MAP_WIDTH + j
	mul	$t2, $s0, MAP_WIDTH
	add	$t2, $t2, $s1
	add	$t2, $s2, $t2		# address = base + offset

	# char map_char = map[i][j];
   	lb      $t3, 0($t2)		

	# if (map_char == EMPTY_CHAR) goto print_empty
	beq     $t3, EMPTY_CHAR, display_game__print_empty

	# if (map_char == BARRIER_CHAR) goto print_barrier
	beq     $t3, BARRIER_CHAR, display_game__print_barrier

	# if (map_char == TRAIN_CHAR) goto print_train
	beq     $t3, TRAIN_CHAR, display_game__print_train

	# if (map_char == CASH_CHAR) goto print_cash
	beq     $t3, CASH_CHAR, display_game__print_cash

	# if (map_char == WALL_CHAR) goto print_wall
	beq     $t3, WALL_CHAR, display_game__print_wall

	j	display_game__inner_loop_end

display_game__print_empty:
	li      $v0, 4
	la      $a0, EMPTY_SPRITE
	syscall
	j       display_game__inner_loop_end

display_game__print_barrier:
	li      $v0, 4
	la      $a0, BARRIER_SPRITE
	syscall
	j       display_game__inner_loop_end

display_game__print_train:
	li      $v0, 4
	la      $a0, TRAIN_SPRITE
	syscall
	j       display_game__inner_loop_end

display_game__print_cash:
	li      $v0, 4
	la      $a0, CASH_SPRITE
	syscall
	j       display_game__inner_loop_end

display_game__print_wall:
	li      $v0, 4
	la      $a0, WALL_SPRITE
	syscall
	j       display_game__inner_loop_end

display_game__inner_loop_end:
	li	$v0, 11				# syscall 11: print_char
	li	$a0, RAIL_EDGE			
	syscall					# putchar(RAIL_EDGE);

	addi	$s1, $s1, 1			# ++j;
	j	display_game__inner_loop	# };

display_game__outer_step:
	li      $v0, 11				# syscall 11: print_char
	li      $a0, '\n'			
	syscall					# putchar('\n');

	addi	$s0, $s0, -1			# --i;
	j	display_game__outer_loop	# };

display_game__print_score:
	li      $v0, 4				# syscall 4: print_string
	la      $a0, display_game__score_msg
	syscall					# printf("Score: ");

	lw	$a0, PLAYER_SCORE_OFFSET($s3)
	li	$v0, 1
	syscall					# printf("%d", player->score);

	li      $v0, 11				# syscall 11: print_char
	li      $a0, '\n'			
	syscall					# printf("\n");

display_game__epilogue:
	pop	$s3			
	pop	$s2
	pop	$s1			
	pop	$s0
	pop     $ra
	end
	jr      $ra                    		# return;


################################################################################
# .TEXT <maybe_print_player>
	.text
maybe_print_player:
	# Subset:   2
	#
	# Args:
	#   - $a0: struct Player *player
	#   - $a1: int row
	#   - $a2: int column
	#
	# Returns:  $v0: int
	#
	# Frame:    []
	# Uses:     [$a0, $a1, $a2, $v0, $t0, $ra]
	# Clobbers: [$v0, $t0]
	#
	# Locals:
	#   - $t0: temp
	#
	# Structure:
	#   maybe_print_player
	#   -> [prologue]
	#     -> body
	#       -> sprite printing
	#	-> return true
	#	-> return false	
	#   -> [epilogue]

maybe_print_player__prologue:
	begin
	push	$ra
maybe_print_player__body:
	# if (row != PLAYER_ROW) goto return_false
	bne	$a1, PLAYER_ROW, maybe_print_player__return_false 

	# player->column
	lw	$t0, PLAYER_COLUMN_OFFSET($a0)
	# if (column != player->column) goto return_false
	bne	$a2, $t0, maybe_print_player__return_false 

	# player->state
	lw	$t0, PLAYER_STATE_OFFSET($a0)

	# if (player->state == PLAYER_RUNNING) goto print_run
	beq	$t0, PLAYER_RUNNING, maybe_print_player__print_run
	# if (player->state == PLAYER_CROUCHING) goto print_crouch
	beq	$t0, PLAYER_CROUCHING, maybe_print_player__print_crouch
	# if (player->state == PLAYER_JUMPING) goto print_jump
	beq	$t0, PLAYER_JUMPING, maybe_print_player__print_jump

	j       maybe_print_player__return_true

maybe_print_player__print_run:
	li      $v0, 4				# syscall 4: print_string
	la      $a0, PLAYER_RUNNING_SPRITE
	syscall					# printf(PLAYER_RUNNING_SPRITE);

	j       maybe_print_player__return_true
	
maybe_print_player__print_crouch:
	li      $v0, 4				# syscall 4: print_string
	la      $a0, PLAYER_CROUCHING_SPRITE
	syscall					# printf(PLAYER_CROUCHING_SPRITE);

	j       maybe_print_player__return_true

maybe_print_player__print_jump:
	li      $v0, 4				# syscall 4: print_string
	la      $a0, PLAYER_JUMPING_SPRITE
	syscall					# printf(PLAYER_JUMPING_SPRITE);

	j       maybe_print_player__return_true

maybe_print_player__return_true:
	li	$v0, TRUE			# return TRUE;
	j       maybe_print_player__epilogue

maybe_print_player__return_false:
	li	$v0, FALSE			# return FALSE;

maybe_print_player__epilogue:
	pop     $ra
	end
	jr      $ra                    		# return;


################################################################################
# .TEXT <handle_command>
	.text
handle_command:
	# Subset:   2
	#
	# Args:
	#   - $a0: char map[MAP_HEIGHT][MAP_WIDTH]
	#   - $a1: struct Player *player
	#   - $a2: struct BlockSpawner *block_spawner
	#   - $a3: char input
	#
	# Returns:  None
	#
	# Frame:    []
	# Uses:     [$a0, $a1, $a2, $a3, $v0, $t0, $ra]
	# Clobbers: [$v0, $t0]
	#
	# Locals:
	#   - $t0: temp
	#
	# Structure:
	#   handle_command
	#   -> [prologue]
	#     -> body
	#       -> left
	#       -> right
	#       -> jump
	#       -> crouch
	#       -> tick
	#   -> [epilogue]

handle_command__prologue:
	begin
	push	$ra
handle_command__body:
	# if (input == LEFT_KEY) goto left_key
	beq     $a3, LEFT_KEY, handle_command__left

	# if (input == RIGHT_KEY) goto right_key
	beq     $a3, RIGHT_KEY, handle_command__right

	# if (input == JUMP_KEY) goto jump_key
	beq     $a3, JUMP_KEY, handle_command__jump

	# if (input == CROUCH_KEY) goto crouch_key
	beq     $a3, CROUCH_KEY, handle_command__crouch

	# if (input == TICK_KEY) goto tick_key
	beq     $a3, TICK_KEY, handle_command__tick

	j       handle_command__epilogue

handle_command__left:
	# player->column
	lw      $t0, PLAYER_COLUMN_OFFSET($a1)
	# if (player->column <= 0) goto end
	blez    $t0, handle_command__epilogue

	# --player->column;
	addi    $t0, $t0, -1
  	sw      $t0, PLAYER_COLUMN_OFFSET($a1)

	j       handle_command__epilogue

handle_command__right:
	# player->column
	lw      $t0, PLAYER_COLUMN_OFFSET($a1)
	# if (player->column >= MAP_WIDTH - 1) goto end
	li      $v0, MAP_WIDTH - 1
	bge     $t0, $v0, handle_command__epilogue

	# ++player->column;
	addi    $t0, $t0, 1
   	sw      $t0, PLAYER_COLUMN_OFFSET($a1)

	j       handle_command__epilogue

handle_command__jump:
	# player->state
	lw      $t0, PLAYER_STATE_OFFSET($a1)
	# if (player->state != PLAYER_RUNNING) goto end
	bne	$t0, PLAYER_RUNNING, handle_command__epilogue

	# player->state = PLAYER_JUMPING;
	li      $t0, PLAYER_JUMPING
    	sw      $t0, PLAYER_STATE_OFFSET($a1)

	# player->action_ticks_left
	li      $t0, ACTION_DURATION
        # player->action_ticks_left = ACTION_DURATION;
	sw      $t0, PLAYER_ACTION_TICKS_LEFT_OFFSET($a1)

	j       handle_command__epilogue

handle_command__crouch:
	# player->state
	lw      $t0, PLAYER_STATE_OFFSET($a1)
	# if (player->state != PLAYER_RUNNING) goto end
	bne	$t0, PLAYER_RUNNING, handle_command__epilogue

	# player->state = PLAYER_CROUCHING;
	li      $t0, PLAYER_CROUCHING
    	sw      $t0, PLAYER_STATE_OFFSET($a1)

        # player->action_ticks_left = ACTION_DURATION;
	li      $t0, ACTION_DURATION
   	sw      $t0, PLAYER_ACTION_TICKS_LEFT_OFFSET($a1)

	j       handle_command__epilogue

handle_command__tick:
	# do_tick(map, player, block_spawner);
	jal	do_tick

	j       handle_command__epilogue

handle_command__epilogue:
	pop     $ra
	end
	jr      $ra                    		# return;


################################################################################
# .TEXT <handle_collision>
	.text
handle_collision:
	# Subset:   3
	#
	# Args:
	#   - $a0: char map[MAP_HEIGHT][MAP_WIDTH]
	#   - $a1: struct Player *player
	#
	# Returns:  $v0: int
	#
	# Frame:    []
	# Uses:     [$a0, $a1, $v0, $t0, $t1, $t2, $t3, $ra]
	# Clobbers: [$v0, $t0, $t1, $t2, $t3]
	#
	# Locals:
	#   - $t0: temp
	#   - $t1: temp
	#   - $t2: address of map[PLAYER_ROW][player->column]
	#   - $t3: *map_char
	#
	# Structure:
	#   handle_collision
	#   -> [prologue]
	#     -> body
	#       -> compute map_char
	#       -> barrier logic
	#       -> train logic
	#       -> wall logic
	#       -> cash logic
	#       -> return TRUE
	#   -> [epilogue]

handle_collision__prologue:
	begin
	push	$ra
handle_collision__body:
	lw	$t0, PLAYER_COLUMN_OFFSET($a1)	# player->column

	# offset = PLAYER_ROW * MAP_WIDTH + column
	li      $t1, PLAYER_ROW
	mul     $t1, $t1, MAP_WIDTH
	add     $t1, $t1, $t0
	add     $t2, $a0, $t1 			# address = map + offset
	# char *map_char = &map[PLAYER_ROW][player->column];
	lb	$t3, 0($t2)

	# if (*map_char != BARRIER_CHAR) goto train
	li      $t0, BARRIER_CHAR
   	bne     $t3, $t0, handle_collision__train_start

	lw      $t1, PLAYER_STATE_OFFSET($a1)	# player->state
	li      $t0, PLAYER_CROUCHING
	# if (player->state == PLAYER_CROUCHING) goto 
	beq     $t1, $t0, handle_collision__barrier_end

	li      $v0, 4				# syscall 4: print_string
	la      $a0, handle_collision__barrier_msg
	syscall					# printf("💥 You ran into a barrier! 😵\n");

	li      $v0, FALSE
	j       handle_collision__epilogue	# return FALSE;

handle_collision__barrier_end:
	lw      $t1, PLAYER_SCORE_OFFSET($a1) 	# player->score
	# player->score += BARRIER_SCORE_BONUS;
	addi    $t1, $t1, BARRIER_SCORE_BONUS
	sw      $t1, PLAYER_SCORE_OFFSET($a1)

handle_collision__train_start:
	li      $t0, TRAIN_CHAR
	# if (*map_char != TRAIN_CHAR) goto false_state
	bne     $t3, $t0, handle_collision__train_false_state

	# if (player->state == PLAYER_JUMPING) goto true_state
	lw      $t1, PLAYER_STATE_OFFSET($a1)
	li      $t0, PLAYER_JUMPING
	beq     $t1, $t0, handle_collision__train_true_state

	# if (player->on_train != 0) goto true_state
	lw      $t1, PLAYER_ON_TRAIN_OFFSET($a1)
	bne     $t1, 0, handle_collision__train_true_state

	li      $v0, 4				# syscall 4: print_string
	la      $a0, handle_collision__train_msg	
	syscall					# printf("💥 You ran into a train! 😵\n");

	li      $v0, FALSE			# return FALSE;
	j       handle_collision__epilogue	

handle_collision__train_true_state:
	# player->on_train = TRUE
	li      $t0, TRUE
	# storing from $t0 into memory
	sw      $t0, PLAYER_ON_TRAIN_OFFSET($a1)

	# if (player->state == PLAYER_JUMPING) goto after_bonus
	lw      $t1, PLAYER_STATE_OFFSET($a1)
	li      $t0, PLAYER_JUMPING
	beq     $t1, $t0, handle_collision__after_train_bonus

	# player->score += TRAIN_SCORE_BONUS;
	lw      $t1, PLAYER_SCORE_OFFSET($a1)
	addi    $t1, $t1, TRAIN_SCORE_BONUS
	sw      $t1, PLAYER_SCORE_OFFSET($a1)

handle_collision__after_train_bonus:
    	j       handle_collision__wall_start

handle_collision__train_false_state:
	# player->on_train = FALSE
	li      $t0, FALSE
	sw      $t0, PLAYER_ON_TRAIN_OFFSET($a1)

handle_collision__wall_start:
	# if (*map_char != WALL_CHAR) goto collect_cash
	li      $t0, WALL_CHAR
	bne     $t3, $t0, handle_collision__collect_cash

	li      $v0, 4				# syscall 4: print_string
	la      $a0, handle_collision__wall_msg
	syscall					# printf("💥 You ran into a wall! 😵\n");

	li      $v0, FALSE			# return FALSE;
	j       handle_collision__epilogue


handle_collision__collect_cash:
	# if (*map_char != CASH_CHAR) goto return_true
	li      $t0, CASH_CHAR
    	bne     $t3, $t0, handle_collision__return_true

	# player->score += CASH_SCORE_BONUS
	lw      $t1, PLAYER_SCORE_OFFSET($a1)
	addi    $t1, $t1, CASH_SCORE_BONUS
	sw      $t1, PLAYER_SCORE_OFFSET($a1)

	# *map_char = EMPTY_CHAR
	li      $t0, EMPTY_CHAR
	sb      $t0, 0($t2)

handle_collision__return_true:
	li      $v0, TRUE

handle_collision__epilogue:
	pop     $ra
	end
	jr      $ra                    		# return;


################################################################################
# .TEXT <maybe_pick_new_chunk>
	.text
maybe_pick_new_chunk:
	# Subset:   3
	#
	# Args:
	#   - $a0: struct BlockSpawner *block_spawner
	#
	# Returns:  None
	#
	# Frame:    [$ra, $s0, $s1, $s2, $s3, $s4]
	# Uses:     [$v0, $a0, $a1, $t0, $t1, $t2, $s0, $s1, $s2, $s3, $s4]
	# Clobbers: [$v0, $a0, $a1, $t0, $t1, $t2]
	#
	# Locals:
	#   - $s0: struct BlockSpawner *block_spawner
	#   - $s1: int column 
	#   - $s2: char **next_block_ptr
	#   - $s3: int new_safe_column_required
	#   - $s4: int chunk
	#   - $t2: char *next_block 
	#   - $t1: char **next_block_ptr (temp), char first_char (**next_block_ptr)
	#   - $t0: temp for CHUNKS indexing
	#
	# Structure:
	#   maybe_pick_new_chunk
	#   -> [prologue]
	#     -> body
	#       -> loop_cond
	#       -> pick
	#       -> loop_continue
	#       -> safe_column
	#   -> [epilogue]

maybe_pick_new_chunk__prologue:
	begin
	push	$ra
	push	$s0			# block_spawner
	push	$s1			# column
	push	$s2			# next_block_ptr address
	push	$s3			# new_safe_column_required
	push	$s4			# chunk

	move	$s0, $a0	# $s0 = block_spawner
maybe_pick_new_chunk__body:
	# int new_safe_column_required = FALSE;
	li	$s3, FALSE	
	li	$s1, 0		# int column = 0;

maybe_pick_new_chunk__loop_cond:
	# if (column >= MAP_WIDTH) goto safe_column
	bge     $s1, MAP_WIDTH, maybe_pick_new_chunk__safe_column
	# &block_spawner->next_block[column];
	mul     $s2, $s1, SIZEOF_PTR	# (column * 4)
	add     $s2, $s2, $s0		# $t1 = block_spawner + offset
	# load *next_block_ptr
	lw      $t2, BLOCK_SPAWNER_NEXT_BLOCK_OFFSET($s2)

	# if (*next_block_ptr == 0) goto pick
	beq     $t2, $zero, maybe_pick_new_chunk__pick
	# if (**next_block_ptr == 0) goto continue
	lb      $t1, 0($t2)                 # **next_block_ptr
	bne     $t1, $zero, maybe_pick_new_chunk__loop_continue

maybe_pick_new_chunk__pick:
	# int chunk = rng() % NUM_CHUNKS;
	jal     rng
 	remu    $s4, $v0, NUM_CHUNKS	# unsigned remainder

	li      $v0, 4			# syscall 4: print_string
	la      $a0, maybe_pick_new_chunk__column_msg_1
	syscall				# printf("Column ");

	li      $v0, 1			# syscall 1: print_int
	move    $a0, $s1
	syscall				# printf("%d:, column);

	li      $v0, 4			# syscall 4: print_string
	la      $a0, maybe_pick_new_chunk__column_msg_2
	syscall				# printf(": ");

	li      $v0, 1			# syscall 1: print_int
	move    $a0, $s4
	syscall				# printf("%d, chunk);

	li      $v0, 11			# syscall 11: print_char
	li      $a0, '\n'			
	syscall				# putchar('\n');

	# *next_block_ptr = CHUNKS[chunk];
	la      $t0, CHUNKS
	mul     $t1, $s4, SIZEOF_PTR
	add     $t0, $t0, $t1
	lw      $t0, 0($t0)
	sw      $t0, BLOCK_SPAWNER_NEXT_BLOCK_OFFSET($s2)

	# block_spawner->safe_column
	lw      $t1, BLOCK_SPAWNER_SAFE_COLUMN_OFFSET($s0)
	# if (column != block_spawner->safe_column) goto continue
	bne     $s1, $t1, maybe_pick_new_chunk__loop_continue
	# new_safe_column_required = TRUE;
	li      $s3, TRUE

maybe_pick_new_chunk__loop_continue:
	addi    $s1, $s1, 1
	j       maybe_pick_new_chunk__loop_cond

maybe_pick_new_chunk__safe_column:
	# if (new_safe_column_required == 0) goto epilogue
	beq     $s3, $zero, maybe_pick_new_chunk__epilogue
	# int safe_column = rng() % MAP_WIDTH;
	jal     rng
	remu    $s1, $v0, MAP_WIDTH

	li      $v0, 4			# syscall 4: print_string
	la      $a0, maybe_pick_new_chunk__safe_msg
	syscall				# printf("New safe column:);

	li      $v0, 1			# syscall 1: print_int
	move    $a0, $s1
	syscall				# printf("%d, safe_column);

	li      $v0, 11			# syscall 11: print_char
	li      $a0, '\n'			
	syscall				# putchar('\n');

	#  block_spawner->safe_column = safe_column;
	sw      $s1, BLOCK_SPAWNER_SAFE_COLUMN_OFFSET($s0)

	# block_spawner->next_block[safe_column] = CHUNKS[SAFE_CHUNK_INDEX];
	mul     $t0, $s1, SIZEOF_PTR	# $t2 = safe_column * SIZEOF_PTR
	# &block_spawner->next_block[safe_column]
	add     $t0, $t0, $s0
	# CHUNKS[SAFE_CHUNK_INDEX];
	la      $t1, CHUNKS
	lw      $t1, 0($t1)

	sw      $t1, BLOCK_SPAWNER_NEXT_BLOCK_OFFSET($t0)

maybe_pick_new_chunk__epilogue:
	pop	$s4
	pop	$s3
	pop	$s2
	pop	$s1
	pop	$s0
	pop	$ra
	end
	jr	$ra			# return;	


################################################################################
# .TEXT <do_tick>
	.text
do_tick:
	# Subset:   3
	#
	# Args:
	#   - $a0: char map[MAP_HEIGHT][MAP_WIDTH]
	#   - $a1: struct Player *player
	#   - $a2: struct BlockSpawner *block_spawner
	#
	# Returns:  None
	#
	# Frame:    [$ra, $s0, $s1, $s2, $s3]
	# Uses:     [$v0, $a0, $t0, $t1, $t2, $s0, $s1, $s2, $s3]
	# Clobbers: [$v0, $a0, $t0, $t1, $t2]
	#
	# Locals:
	#   - $s0: char map[MAP_HEIGHT][MAP_WIDTH]
	#   - $s1: struct Player *player
	#   - $s2: struct BlockSpawner *block_spawner
	#   - $s3: int i (outer move loop) / int column (spawner loop)
	#   - $t0: int j 
	#   - $t1: address 
	#   - $t2: char value 
	#
	# Structure:
	#   do_tick
	#   -> [prologue]
	#     -> body
	#       -> action_ticks
	#       -> move_outer_loop
	#       -> move_inner_loop
	#       -> spawn_loop
	#   -> [epilogue]

do_tick__prologue:
	begin
	push	$ra
	push	$s0
	push	$s1
	push	$s2
	push	$s3

	move	$s0, $a0		# $s0 = map
	move	$s1, $a1		# $s1 = player
	move	$s2, $a2		# $s2 = block_spawner
do_tick__body:
	# player->action_ticks_left
	lw	$t0, PLAYER_ACTION_TICKS_LEFT_OFFSET($s1)
	# if (player->action_ticks_left <= 0) goto else
	blez	$t0, do_tick__else
	# --player->action_ticks_left;
	addi	$t0, $t0, -1
	sw	$t0, PLAYER_ACTION_TICKS_LEFT_OFFSET($s1)
	j	do_tick__done

do_tick__else:
	li	$t0, PLAYER_RUNNING
	sw	$t0, PLAYER_STATE_OFFSET($s1)

do_tick__done:
	# player->score += SCROLL_SCORE_BONUS
	lw	$t0, PLAYER_SCORE_OFFSET($s1)
	addi	$t0, $t0, SCROLL_SCORE_BONUS
	sw	$t0, PLAYER_SCORE_OFFSET($s1)

	# maybe_pick_new_chunk(block_spawner)
	move	$a0, $s2
	jal	maybe_pick_new_chunk

	# int i = 0;
	li	$s3, 0	

do_tick__move_outer_loop:
	# if (i >= MAP_HEIGHT - 1) goto move_done
	li	$t0, MAP_HEIGHT - 1
	bge	$s3, $t0, do_tick__move_done

	li	$t0, 0			# int j = 0

do_tick__move_inner_loop:
	# if (j >= MAP_WIDTH) goto outer_step
	bge	$t0, MAP_WIDTH, do_tick__move_outer_step

	# map[i][j] = map[i+1][j]
	# address of map[i][j]   = map + i * MAP_WIDTH + j
	mul	$t1, $s3, MAP_WIDTH
	add	$t1, $t1, $t0
	add	$t1, $s0, $t1		# &map[i][j]

	# address of map[i+1][j] = map + (i+1) * MAP_WIDTH + j
	addi	$t2, $s3, 1		# i + 1
	mul	$t2, $t2, MAP_WIDTH
	add	$t2, $t2, $t0
	add	$t2, $s0, $t2		# &map[i+1][j]

	lb	$t2, 0($t2)		# map[i+1][j]
	sb	$t2, 0($t1)		# map[i][j] = map[i+1][j]

	addi	$t0, $t0, 1		# ++j
	j	do_tick__move_inner_loop

do_tick__move_outer_step:
	addi	$s3, $s3, 1		# ++i
	j	do_tick__move_outer_loop

do_tick__move_done:
	li	$s3, 0			# int column = 0;

do_tick__spawn_loop:
	# if (column >= MAP_WIDTH) goto epilogue
	bge	$s3, MAP_WIDTH, do_tick__epilogue

	# next_block = &block_spawner->next_block[column]
	mul	$t0, $s3, SIZEOF_PTR
	add	$t0, $t0, $s2		# &block_spawner->next_block[column]

	lw	$t1, BLOCK_SPAWNER_NEXT_BLOCK_OFFSET($t0)	# *next_block

	lb	$t2, 0($t1)		# **next_block

	# map[MAP_HEIGHT - 1][column] = **next_block
	li	$t1, MAP_HEIGHT - 1
	mul	$t1, $t1, MAP_WIDTH
	add	$t1, $t1, $s3
	add	$t1, $s0, $t1		# &map[MAP_HEIGHT-1][column]
	sb	$t2, 0($t1)

	# ++(*next_block) 
	mul	$t0, $s3, SIZEOF_PTR
	add	$t0, $t0, $s2		# &block_spawner->next_block[column]
	lw	$t1, BLOCK_SPAWNER_NEXT_BLOCK_OFFSET($t0)	# *next_block
	addi	$t1, $t1, 1		# ++(*next_block)
	sw	$t1, BLOCK_SPAWNER_NEXT_BLOCK_OFFSET($t0)	# store back

	addi	$s3, $s3, 1		# ++column
	j	do_tick__spawn_loop

do_tick__epilogue:
	pop	$s3
	pop	$s2
	pop	$s1
	pop	$s0
	pop	$ra
	end
	jr	$ra			# return;


################################################################################
################################################################################
###                   PROVIDED FUNCTIONS — DO NOT CHANGE                     ###
################################################################################
################################################################################

################################################################################
# .TEXT <get_seed>
get_seed:
	# Args:     None
	#
	# Returns:  None
	#
	# Frame:    []
	# Uses:     [$v0, $a0]
	# Clobbers: [$v0, $a0]
	#
	# Locals:
	#   - $v0: seed
	#
	# Structure:
	#   get_seed
	#   -> [prologue]
	#     -> body
	#       -> invalid_seed
	#       -> seed_ok
	#   -> [epilogue]

get_seed__prologue:
get_seed__body:
	li	$v0, 4				# syscall 4: print_string
	la	$a0, get_seed__prompt_msg
	syscall					# printf("Enter a non-zero number for the seed: ")

	li	$v0, 5				# syscall 5: read_int
	syscall					# scanf("%d", &seed);
	sw	$v0, g_rng_state		# g_rng_state = seed;

	bnez	$v0, get_seed__seed_ok		# if (seed == 0) {
get_seed__invalid_seed:
	li	$v0, 4				#   syscall 4: print_string
	la	$a0, get_seed__prompt_invalid_msg
	syscall					#   printf("Invalid seed!\n");

	li	$v0, 10				#   syscall 10: exit
	li	$a0, 1
	syscall					#   exit(1);

get_seed__seed_ok:				# }
	li	$v0, 4				# sycall 4: print_string
	la	$a0, get_seed__set_msg
	syscall					# printf("Seed set to ");

	li	$v0, 1				# syscall 1: print_int
	lw	$a0, g_rng_state
	syscall					# printf("%d", g_rng_state);

	li	$v0, 11				# syscall 11: print_char
	la	$a0, '\n'
	syscall					# putchar('\n');

get_seed__epilogue:
	jr	$ra				# return;


################################################################################
# .TEXT <rng>
rng:
	# Args:     None
	#
	# Returns:  $v0: unsigned
	#
	# Frame:    []
	# Uses:     [$v0, $a0, $t0, $t1, $t2]
	# Clobbers: [$v0, $a0, $t0, $t1, $t2]
	#
	# Locals:
	#   - $t0 = copy of g_rng_state
	#   - $t1 = bit
	#   - $t2 = temporary register for bit operations
	#
	# Structure:
	#   rng
	#   -> [prologue]
	#     -> body
	#   -> [epilogue]

rng__prologue:
rng__body:
	lw	$t0, g_rng_state

	srl	$t1, $t0, 31		# g_rng_state >> 31
	srl	$t2, $t0, 30		# g_rng_state >> 30
	xor	$t1, $t2		# bit = (g_rng_state >> 31) ^ (g_rng_state >> 30)

	srl	$t2, $t0, 28		# g_rng_state >> 28
	xor	$t1, $t2		# bit ^= (g_rng_state >> 28)

	srl	$t2, $t0, 0		# g_rng_state >> 0
	xor	$t1, $t2		# bit ^= (g_rng_state >> 0)

	sll	$t1, 31			# bit << 31
	srl	$t0, 1			# g_rng_state >> 1
	or	$t0, $t1		# g_rng_state = (g_rng_state >> 1) | (bit << 31)

	sw	$t0, g_rng_state	# store g_rng_state

	move	$v0, $t0		# return g_rng_state

rng__epilogue:
	jr	$ra


################################################################################
# .TEXT <read_char>
read_char:
	# Args:     None
	#
	# Returns:  $v0: unsigned
	#
	# Frame:    []
	# Uses:     [$v0]
	# Clobbers: [$v0]
	#
	# Locals:   None
	#
	# Structure:
	#   read_char
	#   -> [prologue]
	#     -> body
	#   -> [epilogue]

read_char__prologue:
read_char__body:
	li	$v0, 12			# syscall 12: read_char
	syscall				# return getchar();

read_char__epilogue:
	jr	$ra
