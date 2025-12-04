#include <stdio.h>
#include <math.h>
#include <stdint.h>
#include <stdbool.h>

void print_stack(int64_t *stack, int8_t sp, int64_t low, int64_t high, int8_t f) {
	printf("\t\t%ld <==> %ld || f(%d) ", low, high, f);
	for(int8_t it = sp; it < 10; it++) {
		printf("%ld ", stack[it]);
	}
	printf("\n");
}

bool search_seq(int64_t *arr, int8_t sp, int8_t seql) {
	int8_t seq_count = (10 - sp) / seql;
	bool match = false;

	for(int8_t si = 1; si < seq_count; si++, sp+=seql) {
		for(int8_t fi = 0; fi < seql; fi++) {
			if(arr[sp+fi] != arr[sp+fi+seql]) {
				return match;
			}
		}

	}
	match = true;
	return  match;
}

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
				dig_count++;

			}
			
			if(dig_count < 2) {
				seq++;
				continue;
			}

			bool invalid_id = true;

			invalid_id = search_seq(stack, sp, 1);

			if (invalid_id) {
				id_sum += seq;
				print_stack(stack, sp, low, high, dig_count/1);
				seq++;
				continue;
			}

			for(int8_t fi = 2; fi <= (dig_count /2); fi++) {
				if((dig_count % fi) != 0) {
					continue;
				}

				invalid_id = search_seq(stack, sp, fi);
				if (invalid_id) {
					id_sum += seq;
					print_stack(stack, sp, low, high, dig_count/fi);
					break;
				}
			}

			seq++;
		}

	}

	printf("id sum :: %ld\n",id_sum);
	return 0;
}
