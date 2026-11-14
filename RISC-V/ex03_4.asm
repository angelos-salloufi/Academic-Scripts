.data 
a: .space 32 # krata xoro gia enan pinaka array[8] opou 4 bytes o kathe akaireos
mesg:  .asciz "Δωσε 8 ακαιρεους\n" # input message
sep: .asciz "==============================================="
space: .asciz " "
str_nl: .asciz "\n" # gia na allaxo grammi

.text
main: 
	add x20, x0, x0 # arxikopoiese x20=0
	addi x21, x0, 8 # arxikopoiese x21=8
	la x5, a # pointer sti proti thesi tou pinaka
	addi x17,x0,4 # vazo 4 stin add17 gia na printaroume string
	la x10,mesg #  load sto x10 to minima
	ecall # xrisimopoioume ecall gia na printaroume to minima

loop:  
	addi x17, x0, 5 # vazo 5 >> gia na diavasoume akairoeo
	ecall # xrisimopoioume ecall auti ti fora gia na diavasoume to int
	sw x10,0(x5) # vazei to noumero ston array
	addi x20, x20, 1 # x20++
	addi x5,x5,4 # auxano kata tessera kathe fora (arxizontas apo to 0) giati to int=4bytes
	bne  x20, x21, loop # xanakanto osou x20==x21==8
	
	add x20, x0, x0 # arxikopoiese x20=0
	addi x21, x0, 8 # arxikopoiese x21=8
	la x5, a # pointer sti proti thesi tou pinaka
	
	addi x17,x0,4 # vazo 4 >> gia na printaroume string
	la x10,sep # load tis grammes
	ecall # print tis grammes gia na min einai kollita
	
	addi x17,x0,4 # vazo 4 >> gia na printaroume string
	la x10, str_nl # load to \n
	ecall # pame se alli grammi
	

loop2:
	addi x17,x0,1 # vazo 1 >> gia na printaroume int
	lw x10,28(x5) # load apo to telos tou pinaka	
	add x28,x10,x10 # pollaplasiazoume to noumero epi 2 ara: x28=(x10+x10=2(x10))
	add x30,x28,x28 # to apotelesma epi 2 ara: x30=2(2(x10))=4(x10)
	add x10,x30,x28 # kai telos: 4(x10)+2(x10)=6(x10)
	ecall # print ta x6 noumera
	addi x20, x20, 1 # x20++
	addi x5,x5,-4 # kano to antistrofo tis grammis 22
	addi x17,x0,4 # vazo 4 >> gia na printaroume string
	la x10,space # load to keno
	ecall # print to keno epises gia na min einai kollita
	bne x20, x21, loop2 # xanakanto osou x20==x21==8
	
	addi x17,x0,4 # vazo 4 >> gia na printaroume string
	la x10, str_nl # load to \n
	ecall # pane se alli grammi
	
	j main # xanakanto apo tin arxi                      
	# to kana se greeklish giati ta ellinika stous ypologistes ths sxolhs fenontai symvola 
	# to prohgoymeno suubmition itan sta ellinika

