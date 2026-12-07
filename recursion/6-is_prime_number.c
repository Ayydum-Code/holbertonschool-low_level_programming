#include "main.h"

/**
 * prime_helper - finds the prime number by testing each guess
 * @n: the number
 * @divisor: the current guess
 *
 * Return: prime number of n, or 0
 */
int prime_helper(int n, int divisor)
{
	if (divisor == n)
	{
		return (1);
	}
	if (n % divisor == 0)
	{
		return (0);
	}
	else
	{
		return (prime_helper(n, divisor + 1));
	}
}

/**
 * is_prime_number - returns 1 if the input integer is a prime number,
 * otherwise return 0.
 * @n: the imput integer
 *
 * Return: the prime number of n
 */
int is_prime_number(int n)
{
	if (n < 2)
		return (0);

	return (prime_helper(n, 2));
}
