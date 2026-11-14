.data

letters: .ascii "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ"
numbers:  .ascii "0123456789"

.align 2
str_xyz:      .asciz "xyz"

.text


main:
	la x5, str_xyz
	lw x10, 0(x5)
	addi x17, x0, 1
	ecall


#3.5i) Paratiro oti o tropos arithmisis ton bytes einai apo ta dexia pros ta aristera,
# ara exoume little-endian machine. Epipleon, kathos kefalaios charaktiras prin to z dinetai sto
# dekadiko apo ton typo 65+(*-A) opou to asteraki antiprosopeuei opoiodipote kefalaios latiniko charaktira.
# To idio ischyei kai gia tous mikrous apo to a=97 me typo 97+(*-a), 
# opou to asteraki antiprosopeuei opoiodipote mikro latiniko charaktira.

# 3.5ii) Se kwdika ASCII to x=120, y=121, z=122 sto dekadiko sustima kai x=78, y=79, z=7A sto dekadesexadiko.
# Opote se big-endian exoume: 78797A alla se little-endian einai anapoda diladi: 7A7978

# 3.5iii) An treksoume to programma tha paroume ton arithmo 8026488 pou den einai lathos giati to
# 8026488 einai to 7A7978 sto dekadiko, opote o,ti eipame parapano epalithetei.
