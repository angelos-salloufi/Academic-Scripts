#ifndef ASTIKO_SIMULATION
#define ASTIKO_SIMULATION

#include <pthread.h>
#include <semaphore.h>

#define T 10 /*travel time*/
#define N 12 /*bus capacity*/
#define BW 3 /*bus wait time at each station*/
#define STUDY_MIN_TIME 5
#define STUDY_MAX_TIME 15


typedef struct {
    int id;
    int dept; /*0=Math 1=Physics 2=chemistry 3=csd*/
    int study;
} Stdnt;

typedef struct { 
    int studenToA[200][2];  /*0 for id, 1 for department*/
    int studenTBus[200][2];
    int studenToUni[200][2];
    int studenToB[200][2]; 
} info;

extern sem_t buSpace;
extern sem_t deptSem[8];
extern pthread_mutex_t stop_mu;
extern pthread_mutex_t count_mu;
extern pthread_cond_t busPosCond;
extern pthread_mutex_t busPosMutex;
extern pthread_mutex_t print_mu;

void init();
const char* translateDept(int department);
void print_status();
Stdnt* createStudent(int id);
void end();
void* studentMove(void* arg);
void* busMove(void* arg);

#endif