#include "ft_malcolm.h"

/* the one allowed global: SIGINT flag so recvfrom unblocks and we exit clean */
volatile sig_atomic_t	g_stop = 0;

static void	on_sigint(int sig)
{
	(void)sig;
	g_stop = 1;
}

int	main(int ac, char **av)
{
	t_cfg				cfg;
	t_net				net;
	struct sigaction	sa;
	int					rc;

	ft_bzero(&cfg, sizeof cfg);
	ft_bzero(&net, sizeof net);
	net.fd = -1;
	if (parse_args(ac, av, &cfg) != 0)
		return (1);
	if (getuid() != 0)
		return (fail("this program needs root privileges (raw socket)", NULL));
	ft_bzero(&sa, sizeof sa);
	sa.sa_handler = on_sigint;
	sigaction(SIGINT, &sa, NULL);
	if (find_interface(&net) != 0)
		return (1);
	if (open_socket(&net) != 0)
		return (1);
	rc = run(&net, &cfg);
	if (net.fd >= 0)
		close(net.fd);
	return (rc);
}
