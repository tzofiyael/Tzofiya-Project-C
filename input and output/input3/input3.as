; file ps.as 
.entry LENGTH
.extern W
MAIN: mov r39 ,LENGTH
LOOP: jmp L1(#-1,,r6) 
prn #-5
bne W(r4,r5))
inc r1,
bne #1, L3
L1: ijnc K
.entry LOOP
bne LOOP(K,W)  jk
END: stop r5
STR: .string "abcdef
LENGTH: .data 6,-9,1 5
K: .data 22
.extern L3
.entry L3
lea L1, #6
