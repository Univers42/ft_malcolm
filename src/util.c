#include "ft_malcolm.h"

/* Errors go to stderr; returns 1 so callers can `return (fail(...));`. */
int	fail(const char *msg, const char *detail)
{
	if (detail)
		fprintf(stderr, "%s: %s: %s\n", PROG, msg, detail);
	else
		fprintf(stderr, "%s: %s\n", PROG, msg);
	return (1);
}

void	print_mac(const char *pre, const uint8_t *mac)
{
	printf("%s%02x:%02x:%02x:%02x:%02x:%02x\n",
		pre, mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
}

void	print_ip(const char *pre, const uint8_t *ip)
{
	printf("%s%u.%u.%u.%u\n", pre, ip[0], ip[1], ip[2], ip[3]);
}

void	hexdump(const char *title, const uint8_t *p, int len)
{
	int	i;

	printf("%s (%d bytes):\n", title, len);
	i = 0;
	while (i < len)
	{
		printf("%02x ", p[i]);
		if ((i % 16) == 15 || i == len - 1)
			printf("\n");
		i++;
	}
}

int	mem_eq(const void *a, const void *b, int n)
{
	const uint8_t	*x;
	const uint8_t	*y;

	x = a;
	y = b;
	while (n-- > 0)
		if (*x++ != *y++)
			return (0);
	return (1);
}
