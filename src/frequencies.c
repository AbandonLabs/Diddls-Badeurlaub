#include <stdlib.h>

int random_number_of_elements(double frequency, bool allow_zero) {

	if (frequency < 0.1 && allow_zero) {
		return 0;
	}
	if (frequency < 0.4) {
		return 2 + ((rand()%4+1)%3);
	}
	if (frequency < 0.7) {
		return 5 + ((rand()%4+1)%3) - (rand()%10==0?1:0);
	}
	return 8 + rand()%3;

}

