#include <pthread.h>

struct station {
	int numberOfEmptySeats;
	int numberOfWaitingPassengers;
    int numberOfWalkingPeopleInTrain;

	pthread_mutex_t mutex;

	pthread_cond_t train_ready_to_move;
	pthread_cond_t train_is_moved;
};

void station_init(struct station *station);

void station_load_train(struct station *station, int count);

void station_wait_for_train(struct station *station);

void station_on_board(struct station *station);
