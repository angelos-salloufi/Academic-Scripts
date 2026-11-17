.data 
a: .space 32 # κρατα χωρο για εναν πινακα array[8] οπου 4 bytes ο καθε ακαιρεος
mesg:  .asciz "Δωσε 8 ακαιρεους\n" # input message
sep: .asciz "==============================================="
space: .asciz " "
str_nl: .asciz "\n" # για να αλλαξω γραμμη

.text
main: 
	add x20, x0, x0 # αρχικοποιησε χ20=0
	addi x21, x0, 8 # αρχικοποιησε χ21=8
	la x5, a # pointer στη πρωτη θεση του πινακα
	addi x17,x0,4 # βαζω 4 στην add17 για να πρινταρουμε string
	la x10,mesg # load στο χ10 το μυνημα
	ecall # χρησιμοποιουμε ecall για να printaroume το μυνημα

loop:  
	addi x17, x0, 5 # βαζω 5 >> για να διαβασουμε ακαιρεο
	ecall # χρησιμοποιουμε ecall αυτη τη φωρα για να διαβασουμε τον int
	sw x10,0(x5) # βαζει το νουμερο στον array
	addi x20, x20, 1 # χ20++
	addi x5,x5,4 # αυξανω κατα τεσσερα καθε φωρα (αρχιζοντας απο το 0) γιατι το int=4bytes
	bne  x20, x21, loop # ξανακαντo ως που x20==x21==8
	
	add x20, x0, x0 # αρχικοποιησε χ20=0
	addi x21, x0, 8 # αρχικοποιησε χ21=8
	la x5, a # pointer στη πρωτη θεση του πινακα
	
	addi x17,x0,4 # βαζω 4 >> για να printaroume string
	la x10,sep # load τις γραμμες 
	ecall # print τις γραμμες για να μην ειναι κολλητα 
	
	addi x17,x0,4 # βαζω 4 >> για να printaroume string
	la x10, str_nl # load to \n
	ecall # πανε σε αλλη γραμμη
	

loop2:
	addi x17,x0,1 # βαζω 1 >> για να printaroume int
	lw x10,28(x5) # load απο το τελος του array	
	add x28,x10,x10 # πολλαπλασιαζουμε το νουμερο επι2 αρα: x28=(x10+x10=2(x10))
	add x30,x28,x28 # το αποτελεσμα επι2 αρα: x30=2(2(x10))=4(x10)
	add x10,x30,x28 # και τελος: 4(x10)+2(x10)=6(x10)
	ecall # print τα x6 νουμερα
	addi x20, x20, 1 # χ20++
	addi x5,x5,-4 # κανω το αντιστροφο της γραμμης 22
	addi x17,x0,4 # βαζω 4 >> για να printaroume string
	la x10,space # load το κενο
	ecall # print το κενο επισεις για να μην ειναι κολλητα
	bne x20, x21, loop2 # ξανακαντo ως που x20==x21==8
	
	addi x17,x0,4 # βαζω 4 >> για να printaroume string
	la x10, str_nl # load to \n
	ecall # πανε σε αλλη γραμμη
	
	j main # ξανακαντο απ την αρχη

