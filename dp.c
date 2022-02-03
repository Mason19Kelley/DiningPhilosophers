#include <stdio.h>
#include <pthread.h>
#include <stdlib.h>
#include <semaphore.h>
#include <unistd.h>

int entrees;
int num;
sem_t *chopsticks;
pthread_mutex_t mutex1 = PTHREAD_MUTEX_INITIALIZER;

//function initializers
void eat(int philo_num){

	//pthread_mutex_lock(&mutex1);
	if(philo_num % 2 == 1){	
		sem_wait(&chopsticks[philo_num]);
		sem_wait(&chopsticks[(philo_num+1)%5]);
		printf("Philosopher %d is eating...\n", philo_num);
		sleep(1);
		sem_post(&chopsticks[philo_num]);
		sem_post(&chopsticks[(philo_num+1)%5]);
	}

	if(philo_num % 2 == 0){
		sem_wait(&chopsticks[(philo_num+1)%5]);
		sem_wait(&chopsticks[philo_num]);
		printf("Philosopher %d is eating...\n", philo_num);
		sleep(1);
		sem_post(&chopsticks[(philo_num+1)%5]);
		sem_post(&chopsticks[philo_num]);
	}
	//pthread_mutex_unlock(&mutex1);
}

void *philosopher(void *number){
	//stores philo number so helper functions know which chopsticks to use
	int *philo_num = number;
	int counter = 0;
	printf("Philosopher %d is thinking...\n", *philo_num);
	sleep(1);
	while(counter<entrees){
		eat(*philo_num);
		counter++;
		printf("Philosopher %d is thinking...\n", *philo_num);
		sleep(1);
	}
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
