#include "ft_malcolm.h"

static int	hexval(char c)
{
	if (c >= '0' && c <= '9')
		return (c - '0');
	if (c >= 'a' && c <= 'f')
		return (c - 'a' + 10);
	if (c >= 'A' && c <= 'F')
		return (c - 'A' + 10);
	return (-1);
}

/* Strictly "xx:xx:xx:xx:xx:xx" (6 hex octets). Returns 0 on success. */
int	parse_mac(const char *s, uint8_t out[6])
{
	int	i;
	int	hi;
	int	lo;

	i = 0;
	while (i < 6)
	{
		hi = hexval(s[0]);
		lo = hexval(s[1]);
		if (hi < 0 || lo < 0)
			return (1);
		out[i] = (uint8_t)((hi << 4) | lo);
		s += 2;
		if (i < 5 && *s++ != ':')
			return (1);
		i++;
	}
	if (*s != '\0')
		return (1);
	return (0);
}
