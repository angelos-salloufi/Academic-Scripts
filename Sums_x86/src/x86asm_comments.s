# -----------------------------------
# Program x86asm.s
# Compute and print the sum 0+...+N
# -----------------------------------


	.section .data	# Dhlonoume oti apo kato einai ta dedomena tou programmatos
	.equ N, 1000	# N=1000
S:	.long 0		# long int S=0
Msg:	.ascii "The sum from 11 to %d is %d\n\0"


	.section .text	# Dhlonoume oti apo kato einai o kodikas
.globl main
main:	
	pushl %ebp	# kanoume push ton base pointer tou stack gia na valoume pramata
	movl %esp, %ebp	# bazoume ton top pointer tou stack ston base pointer tou stack

 	# initialize
        movl $N, %ebx	# ebx=N

 	# compute sum
L1:
	addl %ebx, S	# vazoume to ebx sto S 
	decl %ebx       # ebx--
	cmpl $10, %ebx  # sygrinoume to ebx me to 10,  krata sto %eflags to apotelesma
	jle  L2		# if ebx<=10 goto L2
        movl $L1, %eax	# ekxwroume sto eax th dieuthinsh L1
        jmp *%eax	# pame sth dieuthinsh pou dixnei o eax

L2:
	# print result
	pushl S		# bazoume to S sth sthva (push)
	pushl $N	# bazoume to N sth sthva
	pushl $Msg	# bazoume ton pointer sto mhnhma sth sthva
	call printf	# kaloume tin printf gia na printaroume to mhnhma,N kai S
	popl %eax	# bgazoume to pano pano stoixeio apo th sthva (pop) pop $Msg
	popl %eax	# omoios pop $N
	popl %eax	# omoios pop S

	# exit
	movl $0, %eax  	# eax=0
        leave		# eleftheronoume to stack frame
 	ret		# return eax (eax einai 0)
