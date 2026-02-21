#include <stdio.h>

void print_tracker(char arr[], int len)
{
	if (len < 16)
	{
		printf("%*s", (16-len)*3+1, "");	
	}
	if (len <= 8)
	{
		printf(" ");
	}
	printf("|");
	for(int i = 0; i < len; i++)
	{
		if (arr[i] >= 0x20 && arr[i] <= 0x7E)
		{
			printf("%c", arr[i]);
		} else {
			printf(".");
		}
	}
	printf("|");
}

void hexdump(FILE *phex)
{
	int s;
	char tracker[16];

	size_t s_index = 0;

	while ((s = fgetc(phex)) != EOF)
	{
		if (s_index % 8 == 0 && s_index != 0)
		{
			printf(" ");
		}

		if (s_index % 16 == 0)
		{
			if (s_index != 0)
			{
				print_tracker(tracker, 16);
				printf("\n");
			}
			printf("%08x  ", (unsigned int)s_index);
		}
		printf("%02x ", s);
		tracker[s_index % 16] = s;
		s_index++;
	}

	if (s_index % 16 != 0) 
	{
		print_tracker(tracker, s_index % 16);
	} else if (s_index != 0)
	{
		print_tracker(tracker, 16);
	}
}

int main(int argc, char *argv[])
{
	if (argc == 0)
	{
		return 1;
	}

	FILE *input;
	if (argv[1] == NULL)
	{
		input = stdin;
	} else if ((input = fopen(argv[1], "rb")) == NULL)
	{
		return 1;
	}
	hexdump(input);
	fclose(input);
	return 0;
}
