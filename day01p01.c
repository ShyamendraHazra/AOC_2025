#include <stdio.h>
#include <math.h>
#include <stdint.h>

int main() {
	FILE *inp = fopen("inp_set_one.txt", "r");
	
	if(!inp) {
		printf("Failed to open Input File!\n");
		return 1;
	}
	
	int16_t val = 0;
	char dir = 0;
	int8_t pos = 50;
	int32_t pass = 0;

	while(!feof(inp)) {
		fscanf(inp, "%c%hd\n", &dir, &val);
		if (dir == 'L') {
			pos = ((pos - val) % 100);
		} else {
			pos = ((pos + val) % 100);
		}

		pos = pos >= 0 ? pos : pos + 100;
			
		if(pos == 0) {
			pass++;
		}

	}

	printf("Password :: %d\n", pass);

	return 0;
}
