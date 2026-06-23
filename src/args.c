#include "ft_malcolm.h"

static int	err_ip(const char *v)
{
	fprintf(stderr, "%s: unknown host or invalid IP address: (%s).\n", PROG, v);
	return (1);
}

static int	err_mac(const char *v)
{
	fprintf(stderr, "%s: invalid mac address: (%s)\n", PROG, v);
	return (1);
}

static int	usage(void)
{
	fprintf(stderr, "%s: usage: %s [-v] <source ip> <source mac>"
		" <target ip> <target mac>\n", PROG, PROG);
	return (1);
}

/* In order: source ip, source mac, target ip, target mac. -v is a bonus flag. */
int	parse_args(int ac, char **av, t_cfg *cfg)
{
	int	i;

	i = 1;
	if (i < ac && ft_strncmp(av[i], "-v", 3) == 0)
	{
		cfg->verbose = 1;
		i++;
	}
	if (ac - i != 4)
		return (usage());
	if (parse_ipv4(av[i], cfg->src_ip) != 0)
		return (err_ip(av[i]));
	if (parse_mac(av[i + 1], cfg->src_mac) != 0)
		return (err_mac(av[i + 1]));
	if (parse_ipv4(av[i + 2], cfg->tgt_ip) != 0)
		return (err_ip(av[i + 2]));
	if (parse_mac(av[i + 3], cfg->tgt_mac) != 0)
		return (err_mac(av[i + 3]));
	return (0);
}
