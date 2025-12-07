#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include <string.h>

int main() {

	FILE *inp = fopen("inp_set_three.txt", "r");
	
	if(!inp) {
		printf("Failed to open Input File!\n");
		return 1;
	}
	
	char buff[102] = {0};
	uint64_t sum = 0;
	while(fgets(buff, 102, inp) != NULL) {
		int8_t numlength = strlen(buff) - 1;
		int8_t max = 0;
		int8_t second_max = 0;
		int8_t max_i = 0;
		int8_t second_max_i = 0;
		int8_t dig_1 = 0;
		int8_t dig_2 = 0;
		int8_t second_max_start_i = 0;
		int8_t second_max_end_i = 0;


		for (int8_t it = 0; it < numlength; it++) {
			int8_t dig = (int8_t)(buff[it] - '0');
			if(dig > max) {
				max = dig;
				max_i = it;
			}
		}

		if(max_i == numlength - 1) {
			second_max_start_i = 0;
			second_max_end_i = numlength - 1;
		} else {
			second_max_start_i = max_i + 1;
			second_max_end_i = numlength;
		}

		for(; second_max_start_i < second_max_end_i; second_max_start_i++) {
			int8_t dig = (int8_t)(buff[second_max_start_i] - '0');
			if(dig > second_max) {
				second_max = dig;
				second_max_i = second_max_start_i;
			}
		}


		if(max_i < second_max_i) {
			dig_1 = max;
			dig_2 = second_max;
		} else {
			dig_1 = second_max;
			dig_2 = max;
		}

		int8_t value = (dig_1 * 10) + dig_2;

		sum += value;

	}

	printf("%lu\n", sum);
	return 0;

}

