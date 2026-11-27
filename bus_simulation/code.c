#include "code.h"
#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <unistd.h>

sem_t buSpace;
sem_t deptSem[8];   /*0 1 2 3 are meant for A->B, 4 5 6 7 are meant for B->A*/
pthread_mutex_t stop_mu = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t count_mu = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t busPosCond = PTHREAD_COND_INITIALIZER;
pthread_mutex_t busPosMutex = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t print_mu = PTHREAD_MUTEX_INITIALIZER;
info* status;
int remaining_students = 0;
int busPos = -1;

void init() {
    srand(time(NULL));
    status = (info*)malloc(sizeof(info));
    sem_init(&buSpace, 0, N);

    for (int i = 0; i < 8; i++) {
        sem_init(&deptSem[i], 0, N / 4);
    }
    for (int i = 0; i < 200; i++) { 
        for (int j = 0; j < 2; j++) { 
            status->studenToA[i][j] = -1;
            status->studenTBus[i][j] = -1;
            status->studenToUni[i][j] = -1;
            status->studenToB[i][j] = -1;
        }
    }
}

const char* translateDept(int department) {
    switch (department) {
        case 0: return "Math";
        case 1: return "Physics";            
        case 2: return "Chemistry";
        case 3: return "CSD";
    }
    return "Unknown";
}

void print_status(){
    printf("\nStop A:");
    for(int i = 0; i < 200; i++){
        if(status->studenToA[i][0]!=-1){
            printf(" [%d, %s]",status->studenToA[i][0],translateDept(status->studenToA[i][1]));
        }
    }
    printf("\nBus:");
    for(int i = 0; i < 200; i++){
        if(status->studenTBus[i][0]!=-1){
            printf(" [%d, %s]",status->studenTBus[i][0],translateDept(status->studenTBus[i][1]));
        }
    }
    printf("\nUniversity:");
    for(int i = 0; i < 200; i++){
        if(status->studenToUni[i][0]!=-1){
            printf(" [%d, %s]",status->studenToUni[i][0],translateDept(status->studenToUni[i][1]));
        }
    }
    printf("\nStop B:");
    for(int i = 0; i < 200; i++){
        if(status->studenToB[i][0]!=-1){
            printf(" [%d, %s]",status->studenToB[i][0],translateDept(status->studenToB[i][1]));
        }
    }
    printf("\n\n");
}

Stdnt* createStudent(int id) {
    Stdnt* student = (Stdnt*)malloc(sizeof(Stdnt));
    student->id = id;
    student->dept = rand() % 4; 
    student->study = STUDY_MIN_TIME + rand() % (STUDY_MAX_TIME - STUDY_MIN_TIME + 1); 
    printf("Student %d (%s) created.\n", student->id, translateDept(student->dept));
    status->studenToA[student->id][0] = student->id;
    status->studenToA[student->id][1] = student->dept;
    print_status();
    return student; 
}

void end() {
    sem_destroy(&buSpace);
    for (int i = 0; i < 8; i++) {
        sem_destroy(&deptSem[i]);
    }
    pthread_mutex_destroy(&stop_mu);
    pthread_mutex_destroy(&count_mu);
    pthread_cond_destroy(&busPosCond);
    pthread_mutex_destroy(&busPosMutex);
    pthread_mutex_destroy(&print_mu);
    free(status);
}

void* studentMove(void* arg) {
    Stdnt* student = (Stdnt*)arg;

    pthread_mutex_lock(&stop_mu);
    sem_wait(&buSpace);
    sem_wait(&deptSem[student->dept]);
    pthread_mutex_unlock(&stop_mu);
    
    pthread_mutex_lock(&busPosMutex);
    while (busPos != 0) {
        pthread_cond_wait(&busPosCond, &busPosMutex);
    }
    pthread_mutex_unlock(&busPosMutex);

    pthread_mutex_lock(&print_mu);
    printf("Student %d (%s) boarded the bus at Stop A.\n", student->id, translateDept(student->dept));
    status->studenToA[student->id][0] = -1;
    status->studenToA[student->id][1] = -1;
    status->studenTBus[student->id][0] = student->id;
    status->studenTBus[student->id][1] = student->dept;
    print_status();
    pthread_mutex_unlock(&print_mu);
    
    pthread_mutex_lock(&busPosMutex);
    while (busPos != 2) {
        pthread_cond_wait(&busPosCond, &busPosMutex);
    }
    pthread_mutex_unlock(&busPosMutex);
    
    pthread_mutex_lock(&print_mu);
    printf("Student %d (%s) got off the bus.\n", student->id, translateDept(student->dept));
    status->studenTBus[student->id][0] = -1;
    status->studenTBus[student->id][1] = -1;
    status->studenToB[student->id][0] = student->id;
    status->studenToB[student->id][1] = student->dept;
    print_status();
    pthread_mutex_unlock(&print_mu);

    sem_post(&deptSem[student->dept]);
    sem_post(&buSpace);

    sleep(0.5);  /*esto o xronos pou xreiazete gia na paei apo B sto panephsthmio*/
    pthread_mutex_lock(&print_mu);
    printf("Student %d (%s) went to University.\n", student->id, translateDept(student->dept));
    status->studenToB[student->id][0] = -1;
    status->studenToB[student->id][1] = -1;
    status->studenToUni[student->id][0] = student->id;
    status->studenToUni[student->id][1] = student->dept;
    print_status();
    pthread_mutex_unlock(&print_mu);
    
    sleep(student->study);
    sleep(0.5);  /*esto o xronos pou xreiazete gia na paei apo to panephsthmio sth stash B*/
    status->studenToUni[student->id][0] = -1;
    status->studenToUni[student->id][1] = -1;
    status->studenToB[student->id][0] = student->id;
    status->studenToB[student->id][1] = student->dept;

    pthread_mutex_lock(&stop_mu);
    sem_wait(&buSpace);
    sem_wait(&deptSem[student->dept+4]);
    pthread_mutex_unlock(&stop_mu);

    pthread_mutex_lock(&busPosMutex);
    while (busPos != 2) {
        pthread_cond_wait(&busPosCond, &busPosMutex);
    }
    pthread_mutex_unlock(&busPosMutex);

    pthread_mutex_lock(&print_mu);
    printf("Student %d (%s) boarded the bus at Stop B.\n", student->id, translateDept(student->dept));
    status->studenToB[student->id][0] = -1;
    status->studenToB[student->id][1] = -1;
    status->studenTBus[student->id][0] = student->id;
    status->studenTBus[student->id][1] = student->dept;
    print_status();
    pthread_mutex_unlock(&print_mu);

    pthread_mutex_lock(&busPosMutex);
    while (busPos != 0) {
        pthread_cond_wait(&busPosCond, &busPosMutex);
    }
    pthread_mutex_unlock(&busPosMutex);

    pthread_mutex_lock(&print_mu);
    printf("Student %d (%s) went home.\n", student->id, translateDept(student->dept));
    status->studenTBus[student->id][0] = -1;
    status->studenTBus[student->id][1] = -1;
    print_status();
    pthread_mutex_unlock(&print_mu);

    pthread_mutex_lock(&count_mu);
    remaining_students--;
    pthread_mutex_unlock(&count_mu);

    sem_post(&deptSem[student->dept+4]);
    sem_post(&buSpace);
    free(student);
    pthread_exit(NULL);
}

void* busMove(void* arg) {
    while (1) {
        pthread_mutex_lock(&count_mu);
        if (remaining_students <= 0) {
            break;
        }
        pthread_mutex_unlock(&count_mu);

        pthread_mutex_lock(&busPosMutex);
        busPos = 0;
        printf("Bus arrived at stop A!\n\n");
        pthread_cond_broadcast(&busPosCond);
        pthread_mutex_unlock(&busPosMutex);
        sleep(BW);

        pthread_mutex_lock(&busPosMutex);
        busPos = 1;
        printf("Bus is on the way to University...!\n");
        pthread_cond_broadcast(&busPosCond);
        pthread_mutex_unlock(&busPosMutex);
        sleep(T);

        pthread_mutex_lock(&busPosMutex);
        busPos = 2;
        printf("Bus arrived at University!\n\n");
        pthread_cond_broadcast(&busPosCond);
        pthread_mutex_unlock(&busPosMutex);
        sleep(BW);

        pthread_mutex_lock(&busPosMutex);
        busPos = 3;
        printf("Bus is heading to stop A...!\n");
        pthread_cond_broadcast(&busPosCond);
        pthread_mutex_unlock(&busPosMutex);
        sleep(T);
    }
    pthread_exit(NULL);
}

int main() {
    int stdntNUM;
    printf("Output:\n\nEnter the number of students:\n");
    scanf("%d", &stdntNUM);
    printf("\n");
    init();
    remaining_students = stdntNUM;
    pthread_t student_threads[stdntNUM];
    Stdnt* stnt[stdntNUM];
    for (int i = 0; i < stdntNUM; i++) {
        stnt[i] = createStudent(i);
    }
    pthread_t bus_thread;
    pthread_create(&bus_thread, NULL, busMove, NULL);
    for (int i = 0; i < stdntNUM; i++) {
        pthread_create(&student_threads[i], NULL, studentMove, stnt[i]);
    }
    for (int i = 0; i < stdntNUM; i++) {
        pthread_join(student_threads[i], NULL);
    }
    pthread_join(bus_thread, NULL);
    end();
    printf("\nAll students from stop A went to University and came back!\n");
    return 0;
}