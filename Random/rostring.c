#include <unistd.h>

int isWhiteSpace(char c);

int main(int argc, char **argv)
{
	if (argc < 2)
	{
		write(1, "\n", 1);
		return 0;
	}

	char *str = argv[1];
	int i = 0;

	// Check if the argument is a single word
	while (str[i])
	{
		if (str[i + 1] == '\0')
		{
			i = 0;
			while (str[i])
			{
				write(1, &str[i], 1);
				i++;
			}
			return 0;
		}
		if (!isWhiteSpace(str[i]))
		{
			i++;
			continue;
		}
		else
			break;
	}

	i = 0;

	// Skip the initial whitespaces if there are any
	while (isWhiteSpace(str[i]))
		i++;
	int j = 0;
	j = i;
	// Determine the length of the first word
	int word_start = i;
	while (!isWhiteSpace(str[i]))
		i++;
	j = i - j;
	char store[j];

	// Fill store
	int k = 0;
	while (k < j)
	{
		store[k] = str[word_start + k];
		k++;
	}
	store[k] = '\0';

	// Write the rest

	int isSpaceWritten = 0;
	int canWriteSpace = 0;

	while (str[i])
	{
		// Skip whitespaces after the first word
		if (isWhiteSpace(str[i]) && !canWriteSpace)
			i++;
		// Write if not whitespace
		if (!isWhiteSpace(str[i]) && str[i])
		{
			write(1, &str[i], 1);
			isSpaceWritten = 0;
			canWriteSpace = 1;
			i++;
		}
		// If first whitespace write it, and set the bool to false
		else if (isWhiteSpace(str[i]) && !isSpaceWritten && canWriteSpace)
		{
			write(1, &str[i], 1);
			isSpaceWritten = 1;
			i++;
		}
		// If not first whitespace, skip it
		else if (isWhiteSpace(str[i]) && isSpaceWritten)
			i++;
	}

	// Write the first word preceeding a space
	if (str[i - 1] != 32)
		write(1, " ", 1);
	i = 0;
	while (store[i] && i < j)
	{
		write(1, &store[i], 1);
		i++;
	}
}

int isWhiteSpace(char c)
{
	if (c == 32 || c == '\t')
		return 1;
	return 0;
}
