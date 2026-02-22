#include <stdio.h>

void print_stream(FILE *stream)
{
	int c;
	while((c = fgetc(stream)) != EOF)
	{
		printf("%c", c);
	}
}

int main(int argc, char* argv[])
{
	if (argc == 1)
	{
		print_stream(stdin);
	}

	FILE *input;
	for (int i = 1; i < argc; i++)
	{
		input = fopen(argv[i], "rb");
		if (input == NULL)
		{
			printf("Could not open file %s\n", argv[i]);
			break;
		}
		print_stream(input);
	}
}
