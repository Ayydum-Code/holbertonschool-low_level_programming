#include <stdarg.h>
#include <stdio.h>

/**
* main - a function prints all arguments it receives
* @argc: the arg counter
* @argv: the array of strings
*
* Return: 0
*/

int main(int argc, char *argv[])
{
	int x = 0;

	while (x < argc)
	{
	printf("%s\n", argv[x]);
	x++;
	}


	return (0);
}
