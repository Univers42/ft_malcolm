#include "ft_malcolm.h"

/* bonus: a bare decimal number as the whole 32-bit address (e.g. 168430102). */
static int	from_decimal(const char *s, uint8_t out[4])
{
	unsigned long	v;
	int				i;

	if (!s[0])
		return (1);
	v = 0;
	i = 0;
	while (s[i])
	{
		if (!ft_isdigit((unsigned char)s[i]))
			return (1);
		v = v * 10 + (unsigned long)(s[i] - '0');
		if (v > 0xffffffffUL)
			return (1);
		i++;
	}
	out[0] = (uint8_t)(v >> 24);
	out[1] = (uint8_t)(v >> 16);
	out[2] = (uint8_t)(v >> 8);
	out[3] = (uint8_t)v;
	return (0);
}

static int	has_alpha(const char *s)
{
	while (*s)
	{
		if ((*s >= 'a' && *s <= 'z') || (*s >= 'A' && *s <= 'Z'))
			return (1);
		s++;
	}
	return (0);
}

/* bonus: resolve a hostname to its first IPv4. */
static int	from_hostname(const char *s, uint8_t out[4])
{
	struct addrinfo	hints;
	struct addrinfo	*res;

	ft_bzero(&hints, sizeof hints);
	hints.ai_family = AF_INET;
	if (getaddrinfo(s, NULL, &hints, &res) != 0 || res == NULL)
		return (1);
	ft_memcpy(out, &((struct sockaddr_in *)res->ai_addr)->sin_addr, 4);
	freeaddrinfo(res);
	return (0);
}

/* Mandatory: a simple IPv4 via inet_pton. Bonus: decimal / hostname. */
int	parse_ipv4(const char *s, uint8_t out[4])
{
	struct in_addr	a;

	if (inet_pton(AF_INET, s, &a) == 1)
		return (ft_memcpy(out, &a, 4), 0);
	if (from_decimal(s, out) == 0)
		return (0);
	if (has_alpha(s) && from_hostname(s, out) == 0)
		return (0);
	return (1);
}
