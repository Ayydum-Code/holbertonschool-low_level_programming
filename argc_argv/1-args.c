#include <stdarg.h>
#include <stdio.h>

/**
* main - a function prints the number of arguments
* @argc: the arg counter
* @argv: the array of strings
*
* Return: 0
*/

int main(int argc, char *argv[])
{
	(void)argv;
	printf("%u\n", argc - 1);

	return (0);
}
