#ifndef FT_MALCOLM_H
# define FT_MALCOLM_H

# include <stdint.h>
# include <stdio.h>
# include <string.h>
# include <unistd.h>
# include <errno.h>
# include <signal.h>
# include <sys/socket.h>
# include <net/if.h>
# include <netinet/in.h>
# include <arpa/inet.h>
# include <ifaddrs.h>
# include <netdb.h>
# include <linux/if_packet.h>
# include <linux/if_ether.h>

# define PROG        "ft_malcolm"
# define ARP_REQUEST 1
# define ARP_REPLY   2

/* Ethernet-over-IPv4 ARP payload (28 bytes), right after the 14-byte ethhdr. */
struct s_arp
{
	uint16_t	htype;
	uint16_t	ptype;
	uint8_t		hlen;
	uint8_t		plen;
	uint16_t	opcode;
	uint8_t		sha[6];
	uint8_t		spa[4];
	uint8_t		tha[6];
	uint8_t		tpa[4];
}	__attribute__((packed));

typedef struct s_cfg
{
	uint8_t	src_ip[4];
	uint8_t	src_mac[6];
	uint8_t	tgt_ip[4];
	uint8_t	tgt_mac[6];
	int		verbose;
}	t_cfg;

typedef struct s_net
{
	int		fd;
	int		ifindex;
	char	ifname[IF_NAMESIZE];
}	t_net;

extern volatile sig_atomic_t	g_stop;

/* args.c */
int		parse_args(int ac, char **av, t_cfg *cfg);
/* ip.c */
int		parse_ipv4(const char *s, uint8_t out[4]);
/* mac.c */
int		parse_mac(const char *s, uint8_t out[6]);
/* net.c */
int		find_interface(t_net *net);
int		open_socket(t_net *net);
/* arp.c */
int		run(t_net *net, t_cfg *cfg);
/* util.c */
int		fail(const char *msg, const char *detail);
void	print_mac(const char *pre, const uint8_t *mac);
void	print_ip(const char *pre, const uint8_t *ip);
void	hexdump(const char *title, const uint8_t *p, int len);
int		mem_eq(const void *a, const void *b, int n);

/* libft (linked from vendor/libft/build/lib/libft.a) */
size_t	ft_strlen(const char *s);
void	*ft_memcpy(void *dst, const void *src, size_t n);
void	ft_bzero(void *s, size_t n);
int		ft_strncmp(const char *a, const char *b, size_t n);
size_t	ft_strlcpy(char *dst, const char *src, size_t size);
int		ft_isdigit(int c);

#endif
