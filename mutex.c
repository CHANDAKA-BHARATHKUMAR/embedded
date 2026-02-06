#include<pthread.h>
#include<stdio.h>
#include<unistd.h>
int counter=0;
pthread_mutex_t m;
pthread_t t1,t2;
void* fun1(void* arg){
    while(1){
        pthread_mutex_lock(&m);
        if(counter>=100){
            pthread_mutex_unlock(&m);
            break;
        }
        if(counter%2==0){
        counter++;
        printf("Counter by t1: %d\n",counter);
        }
 
        pthread_mutex_unlock(&m);
    }
}
void* fun2(void* arg){
    while(1){
        pthread_mutex_lock(&m);
        if(counter>=100){
            pthread_mutex_unlock(&m);
            break;
        }
        if(counter%2==1){
        counter++;
        printf("Counter by t2: %d\n",counter);
        }
 
        pthread_mutex_unlock(&m);
    }
}
int main(){
    pthread_mutex_init(&m,NULL);
    pthread_create(&t1,NULL,fun1,NULL);
    pthread_create(&t2,NULL,fun2,NULL);
    pthread_join(t1,NULL);
    pthread_join(t2,NULL);
}
 