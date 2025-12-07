#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdbool.h>
#include <string.h>

void merge(int16_t *arr, int16_t lb_1, int16_t ub_1, int16_t lb_2, int16_t ub_2) {
	int16_t leftptr = lb_1;
	int16_t rightptr = lb_2;
	int16_t temptr = 0;
	int16_t templen = (ub_2 - lb_1) + 1;
	int16_t temparr[templen];
	memset(temparr, -1, (templen));



	while(leftptr <= ub_1 && rightptr <= ub_2) {
		if(arr[leftptr] < arr[rightptr]) {
			temparr[temptr++] = arr[leftptr++];
		} else {
			temparr[temptr++] = arr[rightptr++];
		}
	}

	while(leftptr <= ub_1) {
		temparr[temptr++] = arr[leftptr++];
	}
	while(rightptr <= ub_2) {
		temparr[temptr++] = arr[rightptr++];
	}
	
	for(int16_t it = lb_1, tmptr = 0; it <= ub_2; it++,tmptr++) {
		arr[it] = temparr[tmptr];
	}
}

void merge_sort(int16_t *arr, int16_t lb, int16_t ub) {
	if(lb == ub) {
		return;
	}
	
	
	
	int16_t mid = (lb+ub) / 2;

	merge_sort(arr, lb, mid);

	merge_sort(arr, mid+1, ub);

	merge(arr, lb, mid, mid+1, ub);

	return;
}



int main() {

	FILE *inp = fopen("inp_set_three.txt", "r");
	
	if(!inp) {
		printf("Failed to open Input File!\n");
		return 1;
	}
	
	char buff[102] = {0};
	uint64_t sum = 0;

	while(fgets(buff, 102, inp) != NULL) {
		uint64_t value = 0;
		int16_t numlength = strlen(buff) - 1;
		int16_t dig_count = 0;
		int16_t index_stack[12] = {-1};
		int16_t max = 0;
		int16_t max_i = 0;

		int16_t start = 0;

		for(int16_t si = 0; si < 12; si++) {
			int16_t max = 0;
			int16_t max_i = 0;
			for(int16_t it = start; it <= (numlength - (12 - si)); it++) {
				if((int16_t)(buff[it] - '0') > max) {
					max = (int16_t)(buff[it] - '0');
					max_i = it;
					index_stack[si] = it;
				}
			}

			start = index_stack[si]+1;
		}

		merge_sort(index_stack, 0, 11);
		for(int16_t it = 0; it < 12; it++) {
			value *= 10;
			value += (uint64_t)(buff[index_stack[it]] - '0');
		}
		//
		sum += value;

	}

	printf("%lu\n", sum);
	return 0;

}

