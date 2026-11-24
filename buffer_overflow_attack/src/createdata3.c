#include <stdio.h>
#include <stdlib.h>
/* to crush to hello prokaleitai epeidh to BUFSIZE einai 48 kai o kodikas */
/* ftiaxnei ena arxeio me 100 xarakthres opote aftoi pane na graftoune se */
/* mh dhlomenh mnhmh (mnhmh pou de tous anhkei) kai exoume segmentation.(kernel)*/
int main(){   
	int i;
	FILE *f;
        f=fopen("data3","w");
	for(i=0;i<100;i++)
		fputc('A',f);
	fclose(f);
	return 0;
}
