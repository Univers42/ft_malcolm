#include "ft_malcolm.h"

/* Pick the first UP, non-loopback interface that carries an IPv4 address. */
int	find_interface(t_net *net)
{
	struct ifaddrs	*list;
	struct ifaddrs	*p;

	if (getifaddrs(&list) != 0)
		return (fail("getifaddrs", strerror(errno)));
	p = list;
	while (p)
	{
		if (p->ifa_addr && p->ifa_addr->sa_family == AF_INET
			&& !(p->ifa_flags & IFF_LOOPBACK) && (p->ifa_flags & IFF_UP))
		{
			ft_strlcpy(net->ifname, p->ifa_name, IF_NAMESIZE);
			net->ifindex = (int)if_nametoindex(p->ifa_name);
			freeifaddrs(list);
			if (net->ifindex == 0)
				return (fail("if_nametoindex", strerror(errno)));
			printf("Found available interface: %s\n", net->ifname);
			return (0);
		}
		p = p->ifa_next;
	}
	freeifaddrs(list);
	return (fail("no available network interface found", NULL));
}

/* Raw ARP packet socket. Unbound: we receive all ARP and filter by content,
   and send with sendto(ifindex) — so no bind() is needed (it is not allowed). */
int	open_socket(t_net *net)
{
	net->fd = socket(AF_PACKET, SOCK_RAW, htons(ETH_P_ARP));
	if (net->fd < 0)
		return (fail("socket", strerror(errno)));
	return (0);
}
