#include <stdio.h>
#include <math.h>
#include <stdint.h>
#include <stdbool.h>



int main() {
	FILE *inp = fopen("inp_set_two.txt", "r");
	
	if(!inp) {
		printf("Failed to open Input File!\n");
		return 1;
	}

	int64_t low = 0;
	int64_t high = 0;
	int8_t line = 0;
	int64_t id_sum = 0;

	while(fscanf(inp, "%ld-%ld,", &low, &high) == 2) {
		
		printf("%3d|\tLow :: %ld || High :: %ld\n", ++line, low, high);

		int64_t seq = low;

		while(seq <= high) {
			int64_t num = seq;
			int64_t dig_count = 0;
			int8_t sp = 10;
			int64_t stack[10] = {-1};
			while(num > 0) {

				stack[--sp] = num % 10;
				num /= 10;

			}
				
			if((dig_count = (10 - sp)) % 2 == 0) {

				bool invalid_id = true;

				for(int8_t it = sp; it < (sp + (dig_count / 2)); it++) {
					if(stack[it] != stack[it+(dig_count/2)]) {
						invalid_id = false;
						break;
					}
				}

				if (invalid_id) {
					id_sum += seq;
					printf("\t\t%ld <==> %ld || ", low, high);
					for(int8_t it = sp; it < 10; it++) {
						printf("%ld ", stack[it]);
					}
					printf("\n");
				}

			}

			seq++;
		}

	}

	printf("id sum :: %ld\n",id_sum);
	return 0;
}
