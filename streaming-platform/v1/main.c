
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>

#include "streaming_service.h"

/* Maximum input line size */
#define MAX_LINE 1024

/* 
 * Uncomment the following line to
 * enable debugging prints
 * or comment to disable it
 */
/* #define DEBUG */
#ifdef DEBUG
#define DPRINT(...) fprintf(stderr, __VA_ARGS__);
#else
#define DPRINT(...)
#endif /* DEBUG */
const char *enumCategoryaccess[] = {
    "HORROR",
    "SCIFI",
    "DRAMA",
    "ROMANCE",
    "DOCUMENTARY",
    "COMEDY"
};
user_t *sentinel;
user_t *head;
nm_t *head2; 
m_t *headh=NULL;m_t *heads=NULL;m_t *headd=NULL;m_t *headr=NULL;m_t *headd2=NULL;m_t *headc=NULL;
m_t *carray[6];
sm_t *midnode;
sm_t *head4;
sm_t *currend;
void init_structures(void)
{
	head=malloc(sizeof(user_t));
	sentinel=malloc(sizeof(user_t));
	head->next = sentinel;
	sentinel->uid=-1;
	head2=NULL;
	carray[0]=headh;carray[1]=heads;carray[2]=headd;carray[3]=headr;carray[4]=headd2;carray[5]=headc;
	midnode=malloc(sizeof(sm_t));
	midnode->next=NULL;
	midnode->next=NULL;
	head4=NULL;
	currend=malloc(sizeof(sm_t));
	currend->next=NULL;
	/*
	 * TODO: Initialize your
	 * global structures here,
	 * i.e., the user list (and sentinel
	 * node), new releases list, category
	 * table
	 */
}

void destroy_structures(void)
{
	/*new movie list already free*/
    if(head!=NULL){
	user_t *currentu = head;
    while (currentu->uid != -1) {
		if(currentu->watchHistory!=NULL&&currentu!=head){
		m_t *currentw=currentu->watchHistory;
		while(currentw!=NULL){
			m_t *temp=currentw;
			currentw=currentw->next;
			free(temp);
		}
		}
		if(currentu->suggestedHead!=NULL&&currentu!=head){
		sm_t *currentsg=currentu->suggestedHead;
		while(currentsg!=NULL){
			sm_t *next=currentsg->next;
			free(currentsg);
			currentsg=currentsg->next;
		}
		}
		free(currentu->watchHistory);
		free(currentu->suggestedHead);
        user_t* next = currentu->next;
        free(currentu);
        currentu = next;
    }
	}
	free(sentinel);
	if(headh!=NULL){
	m_t *currenth = headh;
    while (currenth!=NULL) {
        m_t* next = currenth->next;
        free(currenth);
        currenth = next;
    }
	}
	if(heads!=NULL){
	m_t *currents = heads;
    while (currents!=NULL) {
        m_t* next = currents->next;
        free(currents);
        currents = next;
    }
	}
	if(headd!=NULL){
	m_t *currentd = headd;
    while (currentd!=NULL) {
        m_t* next = currentd->next;
        free(currentd);
        currentd = next;
    }
	}
	if(headr!=NULL){
	m_t *currentr = headr;
    while (currentr!=NULL) {
        m_t* next = currentr->next;
        free(currentr);
        currentr = next;
    }
	}
	if(headd2!=NULL){
	m_t *currentd2 = headd2;
    while (currentd2!=NULL) {
        m_t* next = currentd2->next;
        free(currentd2);
        currentd2 = next;
    }
	}
	if(headc!=NULL){
	m_t *currentc = headc;
    while (currentc!=NULL) {
        m_t* next = currentc->next;
        free(currentc);
        currentc = next;
    }
	}
	if(head4!=NULL){
		sm_t *curr=head4;
		while (curr!=NULL) {
            sm_t* next = curr->next;
            free(curr);
            curr = next;
        }
	}
	free(midnode);
	/*
	 * TODO: For a bonus
	 * empty all lists and stacks
	 * and free all memory associated
	 * with list/stack nodes here
	 */
}

int main(int argc, char *argv[])
{
	FILE *event_file;
	char line_buffer[MAX_LINE];

	if (argc != 2) {
		fprintf(stderr, "Usage: %s <input_file>\n",
				argv[0]);
		exit(EXIT_FAILURE);
	}

	event_file = fopen(argv[1], "r");
	if (!event_file) {
		perror("fopen error for event file open");
		exit(EXIT_FAILURE);
	}

	init_structures();
	while (fgets(line_buffer, MAX_LINE, event_file)) {
		char *trimmed_line;
		char event;
		int uid;
		unsigned mid, year;
		movieCategory_t category1, category2;
		/*
		 * First trim any whitespace
		 * leading the line.
		 */
		trimmed_line = line_buffer;
		while (trimmed_line && isspace(*trimmed_line))
			trimmed_line++;
		if (!trimmed_line)
			continue;
		/* 
		 * Find the event,
		 * or comment starting with #
		 */
		if (sscanf(trimmed_line, "%c", &event) != 1) {
			fprintf(stderr, "Could not parse event type out of input line:\n\t%s",
					trimmed_line);
			fclose(event_file);
			exit(EXIT_FAILURE);
		}

		switch (event) {
			/* Comment, ignore this line */
			case '#':
				break;
			case 'R':
				if (sscanf(trimmed_line, "R %d", &uid) != 1) {
					fprintf(stderr, "Event R parsing error\n");
					break;
				}
				register_user(uid);
				break;
			case 'U':
				if (sscanf(trimmed_line, "U %d", &uid) != 1) {
					fprintf(stderr, "Event U parsing error\n");
					break;
				}
				unregister_user(uid);
				break;
			case 'A':
				if (sscanf(trimmed_line, "A %u %d %u", &mid, &category1,
							&year) != 3) {
					fprintf(stderr, "Event A parsing error\n");
					break;
				}
				add_new_movie(mid, category1, year);
				break;
			case 'D':
				distribute_new_movies();
				break;
			case 'W':
				if (sscanf(trimmed_line, "W %d %u", &uid, &mid) != 2) {
					fprintf(stderr, "Event W parsing error\n");
					break;
				}
				watch_movie(uid, mid);
				break;
			case 'S':
				if (sscanf(trimmed_line, "S %d", &uid) != 1) {
					fprintf(stderr, "Event S parsing error\n");
					break;
				}
				suggest_movies(uid);
				break;
			case 'F':
				if (sscanf(trimmed_line, "F %d %d %d %u", &uid, &category1,
							&category2, &year) != 4) {
					fprintf(stderr, "Event F parsing error\n");
					break;
				}
				filtered_movie_search(uid, category1, category2, year);
				break;
			case 'T':
				if (sscanf(trimmed_line, "T %u", &mid) != 1) {
					fprintf(stderr, "Event T parsing error\n");
					break;
				}
				take_off_movie(mid);
				break;
			case 'M':
				print_movies();
				break;
			case 'P':
				print_users();
				break;
			default:
				fprintf(stderr, "WARNING: Unrecognized event %c. Continuing...\n",
						event);
				break;
		}
	}
	fclose(event_file);
	destroy_structures();
	return 0;
}

int register_user(int uid){
	int givenuid=uid;
	int exist=0;
	printf(" \nR <%d>\n  Users=",givenuid);
	user_t *current = head;
    while (current->next->uid!=-1) {
        if(current->next->uid==givenuid){
			exist=1;
		}
		printf("<%d>",current->next->uid);
		current = current->next;
    }
	if(exist==1){
		printf("\n(user already exists)\nDONE");
		return -1;
	}
	user_t *n = malloc(sizeof(user_t));
	n->suggestedHead=NULL;
	n->suggestedTail=NULL;
	n->watchHistory=NULL;
	n->uid=givenuid;
	n->next=sentinel;
    current->next=n;
	printf("<%d>",givenuid);
	printf("\nDONE");
	return 0;
}

void unregister_user(int uid) {
    printf("\nU <%d>\n  Users=", uid);
    user_t *current = head;
    user_t *prev = NULL;
    while (current->uid != -1) {
        if (current->uid == uid) {
            if (prev == NULL) {
                head = current->next;
            } else {
                prev->next = current->next;
            }
            free(current);
            current = head;
            while (current != NULL&&current->uid!=-1) {
                if(current!=head)printf("<%d>", current->uid);
                current = current->next;
            }
            printf("\nDONE");
            return;
        }
        prev = current;
        current = current->next;
    }
	current = head;
    while (current != NULL&&current->uid!=-1) {
        if(current!=head)printf("<%d>", current->uid);
        current = current->next;
    }
	printf("\n(user doesnt exist)\nDONE");
}

int add_new_movie(unsigned mid, movieCategory_t category, unsigned year) {
    unsigned mid2 = mid, year2 = year;
    int res = 0;
    printf(" \nA <%u> <%s> <%u>\n  New movies =", mid2,enumCategoryaccess[category],year2);
    nm_t *temp = NULL;
    nm_t *current = head2;
    if (head2 == NULL) {
        head2 = malloc(sizeof(nm_t));
        head2->info.mid = mid2;
        head2->category = category;
        head2->info.year = year2;
        head2->next = NULL;
        printf("<%u> <%s> <%u> ", mid2, enumCategoryaccess[(int)category], year2);
        printf("\nDONE");
        return 0;
    }
    while (current->next != NULL) {
        if(current->next->info.mid>mid2){
            res = 1;
            temp = current->next;
            current->next = (nm_t *)malloc(sizeof(nm_t));
            current->next->info.mid = mid2;
            current->next->category = category;
            current->next->info.year = year2;
            current->next->next = temp;
            break;
        }
        current = current->next;
    }
    if (res == 0) {
        current->next = (nm_t *)malloc(sizeof(nm_t));
        current->next->info.mid = mid2;
        current->next->category = category;
        current->next->info.year = year2;
        current->next->next = NULL;
    }
    current = head2;
	while (current != NULL) {
        printf("<%u> <%s> <%u> ", current->info.mid,enumCategoryaccess[(int)current->category], current->info.year);
        current = current->next;
    }
    printf("\nDONE");
    return 0;
}

void distribute_new_movies(void){
	nm_t *current=head2;
	nm_t *temp=NULL;
	m_t *currenth=carray[0];
	m_t *currents=carray[1];
	m_t *currentd=carray[2];
	m_t *currentr=carray[3];
	m_t *currentd2=carray[4];
	m_t *currentc=carray[5];
	printf(" \nD\nCategorized Movies:");
	while(current!=NULL){
		if(current->category==HORROR){
			if(headh==NULL){
				headh=(m_t *)malloc(sizeof(m_t));
				headh->next=(m_t *)malloc(sizeof(m_t));
				headh->next->info.mid=current->info.mid;
				headh->next->info.year=current->info.year;
				headh->next->next=NULL;
				currenth=headh->next;
			}else{
				currenth->next=(m_t *)malloc(sizeof(m_t));
				currenth->next->info.mid=current->info.mid;
				currenth->next->info.year=current->info.year;
				currenth->next->next=NULL;
				currenth=currenth->next;
			}
		}else if(current->category==SCIFI){
			if(heads==NULL){
				heads=(m_t *)malloc(sizeof(m_t));
				heads->next=(m_t *)malloc(sizeof(m_t));
				heads->next->info.mid=current->info.mid;
				heads->next->info.year=current->info.year;
				heads->next->next=NULL;
				currents=heads->next;
			}else{
				currents->next=(m_t *)malloc(sizeof(m_t));
				currents->next->info.mid=current->info.mid;
				currents->next->info.year=current->info.year;
				currents->next->next=NULL;
				currents=currents->next;
			}
		}else if(current->category==DRAMA){
			if(headd==NULL){
				headd=(m_t *)malloc(sizeof(m_t));
				headd->next=(m_t *)malloc(sizeof(m_t));
				headd->next->info.mid=current->info.mid;
				headd->next->info.year=current->info.year;
				headd->next->next=NULL;
				currentd=headd->next;
			}else{
				currentd->next=(m_t *)malloc(sizeof(m_t));
				currentd->next->info.mid=current->info.mid;
				currentd->next->info.year=current->info.year;
				currentd->next->next=NULL;
				currentd=currentd->next;
			}
		}else if(current->category==ROMANCE){
			if(headr==NULL){
				headr=(m_t *)malloc(sizeof(m_t));
				headr->next=(m_t *)malloc(sizeof(m_t));
				headr->next->info.mid=current->info.mid;
				headr->next->info.year=current->info.year;
				headr->next->next=NULL;
				currentr=headr->next;
			}else{
				currentr->next=(m_t *)malloc(sizeof(m_t));
				currentr->next->info.mid=current->info.mid;
				currentr->next->info.year=current->info.year;
				currentr->next->next=NULL;
				currentr=currentr->next;
			}
		}else if(current->category==DOCUMENTARY){
			if(headd2==NULL){
				headd2=(m_t *)malloc(sizeof(m_t));
				headd2->next=(m_t *)malloc(sizeof(m_t));
				headd2->next->info.mid=current->info.mid;
				headd2->next->info.year=current->info.year;
				headd2->next->next=NULL;
				currentd2=headd2->next;
			}else{
				currentd2->next=(m_t *)malloc(sizeof(m_t));
				currentd2->next->info.mid=current->info.mid;
				currentd2->next->info.year=current->info.year;
				currentd2->next->next=NULL;
				currentd2=currentd2->next;
			}
		}else if(current->category==COMEDY){
			if(headc==NULL){
				headc=(m_t *)malloc(sizeof(m_t));
				headc->next=(m_t *)malloc(sizeof(m_t));
				headc->next->info.mid=current->info.mid;
				headc->next->info.year=current->info.year;
				headc->next->next=NULL;
				currentc=headc->next;
			}else{
				currentc->next=(m_t *)malloc(sizeof(m_t));
				currentc->next->info.mid=current->info.mid;
				currentc->next->info.year=current->info.year;
				currentc->next->next=NULL;
				currentc=currentc->next;
			}
		}
		temp=current;
		current=current->next;
		free(temp);
	}
	head2=NULL;
	/*ta print:*/
	carray[0]=headh;carray[1]=heads;carray[2]=headd;carray[3]=headr;carray[4]=headd2;carray[5]=headc;
	currenth=carray[0];
	currents=carray[1];
	currentd=carray[2];
	currentr=carray[3];
	currentd2=carray[4];
	currentc=carray[5];
	printf("\n  Horror:");                 
	while(currenth!=NULL){
		if(currenth!=carray[0])printf("<mid%u,%u> ",currenth->info.mid,currenth->info.year);
		currenth=currenth->next;
	}
	printf("\n  Sci-fi:");
	while(currents!=NULL){
		if(currents!=carray[1])printf("<mid%u,%u> ",currents->info.mid,currents->info.year);
		currents=currents->next;
	}
	printf("\n  Drama:");
	while(currentd!=NULL){
		if(currentd!=carray[2])printf("<mid%u,%u> ",currentd->info.mid,currentd->info.year);
		currentd=currentd->next;
	}
	printf("\n  Romance:");
	while(currentr!=NULL){
		if(currentr!=carray[3])printf("<mid%u,%u> ",currentr->info.mid,currentr->info.year);
		currentr=currentr->next;
	}
	printf("\n  Documentary:");
	while(currentd2!=NULL){
		if(currentd2!=carray[4])printf("<mid%u,%u> ",currentd2->info.mid,currentd2->info.year);
		currentd2=currentd2->next;
	}
	printf("\n  Comedy:");
	while(currentc!=NULL){
		if(currentc!=carray[5])printf("<mid%u,%u> ",currentc->info.mid,currentc->info.year);
		currentc=currentc->next;
	}
	printf("\nDONE");
}

int watch_movie(int uid, unsigned mid) {
    int uid2 = uid,i;
    unsigned mid2 = mid, cm, cy;
    printf("\nW <%u> <%u>\nUser <%d> Watch History =", uid2, mid2, uid2);
    user_t *currentu = head;
    while (currentu != NULL && currentu->uid != uid2) {
        currentu = currentu->next;
    }
    if (currentu == NULL)return -1;
    for (i = 0; i < 6; i++) {
        m_t *currentm = carray[i];
        while (currentm != NULL && currentm->info.mid != mid2) {
            currentm = currentm->next;
        }
        if (currentm != NULL) {
            cm = currentm->info.mid;
            cy = currentm->info.year;
            break;
        }
    }
    m_t *n = (m_t *)malloc(sizeof(m_t));
    n->info.mid = cm;
    n->info.year = cy;
    n->next = currentu->watchHistory;
    currentu->watchHistory = n;
    m_t *current = currentu->watchHistory;
    while (current != NULL) {
        printf("<%u>", current->info.mid);
        current = current->next;
    }
    printf("\nDONE");
    return 0;
}

int suggest_movies(int uid){
	int uid2=uid,counter=1;
	printf("\nS <%d>",uid2);
	user_t *guid=head;
	while(guid->uid!=-1){
		if(guid->uid==uid2)break;
		guid=guid->next;
	}
	if(guid->uid==-1)return -1;
	printf("\n  User <%d> Suggested Movies =",guid->uid);
	user_t *currentu=head;
	currentu=currentu->next;
	while(currentu->uid!=-1){
		if(currentu->uid!=uid2){
			sm_t *n = (sm_t *)malloc(sizeof(sm_t));
			n->info=currentu->watchHistory->info;
			if(counter%2!=0){
				if(guid->suggestedHead==NULL){
			    	guid->suggestedHead=(sm_t *)malloc(sizeof(sm_t));
					guid->suggestedHead->prev=NULL;
			    	guid->suggestedHead->next=(sm_t *)malloc(sizeof(sm_t));
			    	guid->suggestedHead->next->info=n->info;
				    guid->suggestedHead->next->next=midnode;
			    	midnode->prev=guid->suggestedHead->next;
				    /*free(n);*/
			    }else{
                    n->prev=midnode->prev;
			    	n->next=midnode->prev->next;
			    	midnode->prev->next=n;
			    	midnode->prev=n;
		    	}
			}else{
				if(guid->suggestedTail==NULL){
			    	guid->suggestedTail=(sm_t *)malloc(sizeof(sm_t));
					guid->suggestedTail->next=NULL;
			    	guid->suggestedTail->prev=(sm_t *)malloc(sizeof(sm_t));
			    	guid->suggestedTail->prev->info=n->info;
				    guid->suggestedTail->prev->prev=midnode;
			    	midnode->next=guid->suggestedTail->prev;
				    /*free(n);*/
			    }else{
                    n->next=midnode->next;
					n->prev=midnode;
					midnode->next->prev=n;
					midnode->next=n;
		    	}
			}
		}
		counter++;
		currentu=currentu->next;
	}
	sm_t *curr=guid->suggestedHead;
	while(curr!=NULL){
		if(curr!=midnode&&curr!=guid->suggestedHead)printf("<%u>",curr->info.mid);
		curr=curr->next;
	}
	printf("\nDONE");
	return 0;
}

int filtered_movie_search(int uid, movieCategory_t category1,movieCategory_t category2, unsigned year){
	int uid2=uid;
	unsigned year2=year;
	printf("\nF <%d> <%s> <%s> <%u>\n  ",uid2,enumCategoryaccess[category1],enumCategoryaccess[category2],year2);
	user_t *currentu=head;
	while(currentu->uid!=-1){
		if(currentu->uid==uid2)break;
	    currentu=currentu->next;
	}
	if(currentu->uid==-1)return -1;
	sm_t *temp=NULL;
	head4=NULL;
	temp=(sm_t *)malloc(sizeof(sm_t));
	m_t *current1=carray[category1];
	while(current1!=NULL){
		if(current1!=carray[category1]){
			if(current1->info.year>=year2){
			    if(head4==NULL){
			    	head4=(sm_t *)malloc(sizeof(sm_t));
			    	head4->prev=NULL;
			    	head4->next=(sm_t *)malloc(sizeof(sm_t));
			    	head4->next->info=current1->info;
			    	head4->next->next=NULL;
					head4->next->prev=head4;
			    	temp->prev=head4->next;
			    }else{
			    	sm_t *n=(sm_t *)malloc(sizeof(sm_t));
			    	n->info=current1->info;
			    	n->prev=temp->prev;
			    	temp->prev->next=n;
			    	n->next=NULL;
			    	temp->prev=n;
			    }
		    }
		}
		current1=current1->next;
	}
	m_t *current2=carray[category2];
	while(current2!=NULL){
		if(current2!=carray[category2]){
			if(current2->info.year>=year2){
				sm_t *n=(sm_t *)malloc(sizeof(sm_t));
				n->info=current2->info;
		    	n->prev=temp->prev;
		    	if(temp->prev!=NULL)temp->prev->next=n;
		    	n->next=NULL;
		    	temp->prev=n;
		    }
		}
		current2=current2->next;
	}
	sm_t *current=head4;
	printf("User <%d> Suggested Movies =",uid2);
	if(currentu->suggestedHead!=NULL){
	    sm_t*curr=currentu->suggestedHead;
    	while(curr!=NULL){
    		if(curr!=currentu->suggestedHead&&curr!=midnode)printf("<mid_%u>",curr->info.mid);
			curr=curr->next;
	    }
		current=head4;
		while(current!=NULL){
			if(current!=head4)printf("<mid_%u>",current->info.mid);
			current=current->next;
		}
	}else{
		while(current!=NULL){
			if(current!=head4)printf("<mid_%u>",current->info.mid);
			current=current->next;
		}
		currentu->suggestedHead=head4;
	}
	printf("\nDONE");
	return 0;
}

void take_off_movie(unsigned mid){
	unsigned mid2=mid;
	int i,unl=0;
	printf("\nT <%u>",mid2);
	if(head2==NULL){
		for(i=0;i<6;i++){
	    	m_t *currentm=carray[i];
	    	m_t *prevm=malloc(sizeof(m_t));
	    	while(currentm!=NULL){
	    		if(currentm->info.mid==mid2){
	    			prevm->next->next=currentm->next;
		    		free(currentm);
					printf("\n  <mid_%u> removed from <%s> category list.",mid2,enumCategoryaccess[i]);
					unl=1;
		    		break;
		    	}
		     	prevm->next=currentm;
		    	currentm=currentm->next;
	    	}
			if(unl==1){
				currentm=carray[i];
		    	printf("\n  Category list=");
		    	while(currentm!=NULL){
			    	if(currentm!=carray[i])printf("<mid_%d>",currentm->info.mid);
			    	currentm=currentm->next;
			    }
				unl=0;
			}
		/*free(prevm);*/
	    }
	}else{
		nm_t *currentn=head2;
		if(currentn->info.mid==mid2){
			if(head2->next!=NULL){
				head2->category=head2->next->category;
			    head2->info=head2->next->info;
				head2->next=head2->next->next;
				printf("\n  <mid_%u> removed from new movies list.",mid2);
			}else{
				head2=NULL;
			}
		}
		nm_t *prevn=malloc(sizeof(nm_t));
		while(currentn!=NULL){
			if(currentn->info.mid==mid2){
				prevn->next->next=currentn->next;
				free(currentn);
				break;
			}
			prevn->next=currentn;
			currentn=currentn->next;
		}
		printf("\n  New movies list=");
		currentn=head2;
		while(currentn!=NULL){
			printf("<mid_%d>",currentn->info.mid);
			currentn=currentn->next;
		}
	}
	user_t *currentu=head;
	if(currentu->next!=NULL)currentu=currentu->next;
	while(currentu->uid!=-1){
		m_t *currentw=currentu->watchHistory;
		m_t *prevw=malloc(sizeof(m_t));
		while(currentw!=NULL){
			if(currentw->info.mid==mid2){
				if(prevw->next!=NULL)prevw->next->next=currentw->next;
				printf("\n  <mid_%u> removed from <uid_%d> watched list.",mid2,currentu->uid);
				free(currentw);
				break;
			}
			prevw->next=currentw;
			currentw=currentw->next;
		}
		sm_t *currents=currentu->suggestedHead;
		while(currents!=NULL){
			if(currents->info.mid==mid2){
				printf("\n  <mid_%u> removed from <uid_%d> suggested list.",mid2,currentu->uid);
				if(currents->prev!=NULL)currents->prev->next=currents->next;
				currents->next->prev=currents->prev;
				free(currents);
				break;
			}
			currents=currents->next;
		}
		currentu=currentu->next;
	}
	printf("\nDONE");
}

void print_movies(void){
	printf("\nM\nCategorized Movies:");
	carray[0]=headh;carray[1]=heads;carray[2]=headd;carray[3]=headr;carray[4]=headd2;carray[5]=headc;
	m_t *currenth=carray[0];
	m_t *currents=carray[1];
	m_t *currentd=carray[2];
	m_t *currentr=carray[3];
	m_t *currentd2=carray[4];
	m_t *currentc=carray[5];
	printf("\n  Horror:");                 
	while(currenth!=NULL){
		if(currenth!=carray[0])printf("<mid%u,%u> ",currenth->info.mid,currenth->info.year);
		currenth=currenth->next;
	}
	printf("\n  Sci-fi:");
	while(currents!=NULL){
		if(currents!=carray[1])printf("<mid%u,%u> ",currents->info.mid,currents->info.year);
		currents=currents->next;
	}
	printf("\n  Drama:");
	while(currentd!=NULL){
		if(currentd!=carray[2])printf("<mid%u,%u> ",currentd->info.mid,currentd->info.year);
		currentd=currentd->next;
	}
	printf("\n  Romance:");
	while(currentr!=NULL){
		if(currentr!=carray[3])printf("<mid%u,%u> ",currentr->info.mid,currentr->info.year);
		currentr=currentr->next;
	}
	printf("\n  Documentary:");
	while(currentd2!=NULL){
		if(currentd2!=carray[4])printf("<mid%u,%u> ",currentd2->info.mid,currentd2->info.year);
		currentd2=currentd2->next;
	}
	printf("\n  Comedy:");
	while(currentc!=NULL){
		if(currentc!=carray[5])printf("<mid%u,%u> ",currentc->info.mid,currentc->info.year);
		currentc=currentc->next;
	}
	printf("\nDONE");
}

void print_users(void){
	printf("\nP\nUsers:");
	user_t *current=head;
	while(current->uid!=-1){
		if(current!=head){
			int c=0;
		    printf("\n  <uid_%d>:\n    Suggested:",current->uid);
		    sm_t *curr=current->suggestedHead;
	        while(curr!=NULL){
		        if(curr!=midnode&&c!=0){
		    	    if(curr->info.mid!=current->watchHistory->info.mid){
		    		    printf("<mid %u>",curr->info.mid);
		    	    }    
		    	}
    		    curr=curr->next;
    			c=c+1;
    	    }
    		printf("\n    Watch History:");
	    	m_t *currentm = current->watchHistory;
            while (currentm != NULL) {
                printf("<mid' %u>", currentm->info.mid);
                currentm = currentm->next;
            }
		}
		current=current->next;
	}
	printf("\nDONE");
}

