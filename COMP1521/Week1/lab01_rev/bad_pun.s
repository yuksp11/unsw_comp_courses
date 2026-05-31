main:
        la      $a0, str
        li      $v0, 4
        syscall

        jr      $ra
        .data
str:
        .asciiz "Well, this was a MIPStake!\n"