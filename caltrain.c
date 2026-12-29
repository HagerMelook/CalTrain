#include "caltrain.h"
#include <pthread.h>



void station_init(struct station *station)
{
    station->numberOfEmptySeats=0;
	station->numberOfWaitingPassengers=0;
    station->numberOfWalkingPeopleInTrain=0;
	station->mutex=(pthread_mutex_t)PTHREAD_MUTEX_INITIALIZER;
    station->train_ready_to_move=(pthread_cond_t)PTHREAD_COND_INITIALIZER;
    station->train_is_moved=(pthread_cond_t)PTHREAD_COND_INITIALIZER;
}

void
station_load_train(struct station *station, int count)
{
	pthread_mutex_lock(&station->mutex);
	station->numberOfEmptySeats=count;
	pthread_cond_broadcast(&station->train_is_moved);
	//while(!(station->numberOfEmptySeats==0||(station->numberOfWaitingPassengers==0 && station->numberOfWalkingPeopleInTrain==0)))
	//while(!(station->numberOfEmptySeats==0||station->numberOfWaitingPassengers==0))
	while(!((station->numberOfEmptySeats==0||station->numberOfWaitingPassengers==0)&& station->numberOfWalkingPeopleInTrain==0)){
        pthread_cond_wait(&station->train_ready_to_move,&station->mutex);
    }
	station->numberOfEmptySeats=0;
	pthread_mutex_unlock(&station->mutex);
}

void
station_wait_for_train(struct station *station)
{
	pthread_mutex_lock(&station->mutex);
	station->numberOfWaitingPassengers++;

	while(station->numberOfEmptySeats==0){
        pthread_cond_wait(&station->train_is_moved,&station->mutex);
	}
	station->numberOfEmptySeats--;
	station->numberOfWaitingPassengers--;
	station->numberOfWalkingPeopleInTrain++;
	pthread_mutex_unlock(&station->mutex);
}

void
station_on_board(struct station *station)
{
	pthread_mutex_lock(&station->mutex);
	station->numberOfWalkingPeopleInTrain--;
	if((station->numberOfEmptySeats==0 || station->numberOfWaitingPassengers==0)&&station->numberOfWalkingPeopleInTrain==0){
	pthread_cond_signal(&station->train_ready_to_move);
	}
	pthread_mutex_unlock(&station->mutex);
}
