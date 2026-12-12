#include <stdio.h>
#include <stdlib.h>

int main(int argc, char **argv)
{
	if (argc == 1)
	{
		printf("\n");
		return (0);
	}

	int number = atoi(argv[1]);

	if (number == 1)
	{
		printf("%d\n", number);
		return 1;
	}

	int *factors;
	int j = 0;
	int i = 2;
	while (i <= number)
	{
		if (number % i == 0)
		{
			factors[j] = i;
			number = number / i;
			if (number == 1)
				break;
			j++;
		}
		else if (number % (i - 1) == 0)
		{
			factors[j] = i - 1;
			number = number / (i - 1);
			j++;
		}
		i++;
	}
	factors[j + 1] = 0;

	int count = 0;
	while (factors[count])
		count++;
	j = 0;
	while (j < count)
	{
		if (factors[j] == 1)
		{
			j++;
			continue;
		}
		printf("%d", factors[j]);
		if (j != count - 1)
			printf("*");
		j++;
	}
	printf("\n");
}
