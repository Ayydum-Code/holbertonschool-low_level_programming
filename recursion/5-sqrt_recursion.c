#include "main.h"

/**
 * sqrt_helper - finds the natural square root by testing each guess
 * @n: the number
 * @guess: the current guess
 *
 * Return: square root of n, or -1 if n has no natural square root
 */
int sqrt_helper(int n, int guess)
{
	if (guess * guess == n)
	{
		return (guess);
	}
	if (guess * guess > n)
	{
		return (-1);
	}
	else
	{
		return (sqrt_helper(n, guess + 1));
	}
}

/**
 * _sqrt_recursion - returns the natural square root of a number.
 * @n: the number
 *
 * Return: square root of n
 */
int _sqrt_recursion(int n)
{
	return (sqrt_helper(n, 0));
}
