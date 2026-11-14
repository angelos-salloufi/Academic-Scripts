.data

input:  .asciz "Give positive nubers for the list \n" 
comparator: .asciz "\n Give a number greater than or equal to 0 \n"
komma: .asciz "," 

.text

main:
     jal ra, node_alloc # get space 
     add s0, zero, a0 # s0=head
     add s1, zero, a0 # s1=tail
     sw zero, 0(s0) # data=0
     sw zero, 4(s0) # nxtptr=0
     addi a7, zero, 4 # code 4 is for string printing
     la a0, input     # print to give input
     ecall            
     j loop   # go to loop
     

loop:
     jal ra, read_int # read int
     addi t6, zero,1 # temp=1
     blt a0, t6, break # if a0<1 break loop
     sw a0, 0(sp)  # save the value to call malloc
     jal ra, node_alloc # get space
     lw t0, 0(sp)  # load value 
     sw t0, 0(a0)  # save the value to the list this time
     sw zero, 4(a0) # nextptr=0
     sw a0, 4(s1) # node->next
     add s1, zero, a0   # save the address of node->next
     j loop


node_alloc:
     addi a7, zero, 9 # code 9 is using ecall like malloc
     addi a0, zero, 8 # number of bytes needed=4+4=8 (int+nextptr)
     ecall            
     jr ra
     
     
read_int:
     addi a7, zero, 5 # code 5 for int reading
     ecall
     jr ra 
     
     
break:
     addi a7, zero, 4 # code 4 is for string printing
     la a0, comparator # ask to get the minimum number to compare(>=) with the integers
     ecall 
     jal ra, read_int # read int
     blt a0, zero, exit # if a0<0 exit
     add s1, a0, zero # s1=a0
     add s2, s0, zero # s2=s0
     add a0, zero, s2 # a0=s2
     add a1, zero, s1 # a1=s1
     jal ra, search_list # search the list and print the required node values
     j break  
     
     
search_list:
     beq zero, s2, rt # if s2(head)==0 return
     sw ra, 0(sp)  # save our registers to the stack
     sw a0, -4(sp)
     sw a1, -8(sp)
     addi sp, sp, -12
     jal ra, print_node # call print node to check s2>s1 and peint if true
     addi sp, sp, 12 # load our registers from the stack:
     lw ra, 0(sp) 
     lw a0, -4(sp)
     lw a1, -8(sp)
     lw s2, 4(s2) # head=head->next
     add a0, zero, s2 # a0=head
     j search_list
     
     
print_node:
     lw a0, 0(a0)
     bge a1, a0, rt # if a1(comparator number)>=a0(list number) return 
     addi a7, zero, 1 # code 1 for int printing
     add a0, zero, a0 # print a0(list number)
     ecall
     addi a7, zero, 4  # code 4 is for string printing
     la a0, komma      
     ecall
     jr ra


rt:
     jr ra # return
     
     
exit:
     addi a7, zero, 10 # code 10 for exiting program 
     ecall






