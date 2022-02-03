#include <stdio.h>
#include <pthread.h>
#include <stdlib.h>
#include <semaphore.h>
#include <unistd.h>

//global vars
int entrees;
int num;
sem_t *chopsticks;
sem_t mutex1;//limits 1 philosopher from eating at a given time
//function initializers
void eat(int philo_num){

        sem_wait(&mutex1);
        //odd philosophers
        if(philo_num % 2 == 1){
                sem_wait(&chopsticks[philo_num]);
                sem_wait(&chopsticks[(philo_num+1)%5]);
                printf("Philosopher %d is eating...\n", philo_num);
                sleep(1);
                sem_post(&chopsticks[philo_num]);
                sem_post(&chopsticks[(philo_num+1)%5]);
        }
        //even philosophers
        if(philo_num % 2 == 0){
                sem_wait(&chopsticks[(philo_num+1)%5]);
                sem_wait(&chopsticks[philo_num]);
                printf("Philosopher %d is eating...\n", philo_num);
                sleep(1);
                sem_post(&chopsticks[(philo_num+1)%5]);
                sem_post(&chopsticks[philo_num]);
        }
        sem_post(&mutex1);
        //pthread_mutex_unlock(&mutex1);
}

void *philosopher(void *number){
        //stores philo number so helper functions know which chopsticks to use
        int *philo_num = number;
        int counter = 0;
        //thread loop until times eaten
        while(counter<entrees){
                printf("Philosopher %d is thinking...\n", *philo_num);
                sleep(1);
                eat(*philo_num);
                counter++;
                sleep(1);
        }
        //print statement for when thread is done
        printf("Philosopher %d is full...\n", *philo_num);
}
//main function
int main(int argc, char *argv[]){
        //checks if input is correct
        if(argc != 3){
                printf("Input Error!\nNow exiting...\n");
                return 1;
        }
        entrees = atoi(argv[1]); //num of times to eat
        num = atoi(argv[2]); //number of philosophers
        pthread_t philos[num]; //stores threads for each philosopher
        //sem_t chopsticks[num]; //semaphore array for each chopstick
        chopsticks = malloc(num * sizeof(chopsticks[0]));
        int philo_nums[num]; // num of each philosopher to pass to philosopher()
        sem_init(&mutex1, 0, num-1);
        //creates each thread
        for(int i = 0; i < num; i++){
                sem_init(&chopsticks[i], 0, 1);
                philo_nums[i] = i;
                pthread_create(&philos[i], NULL, philosopher, &philo_nums[i]);
        }
        //waits for each thread to be finished
        for(int i = 0; i < num; i++){
                pthread_join(philos[i], NULL);
        }

}
