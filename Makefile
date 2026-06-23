# ft_malcolm — ARP spoofing / MITM
NAME     := ft_malcolm
CC       := cc
CFLAGS   := -Wall -Wextra -Werror
CPPFLAGS := -Iinclude -D_GNU_SOURCE

LIBFT    := vendor/libft
LIBFT_A  := $(LIBFT)/build/lib/libft.a

SRCDIR   := src
OBJDIR   := obj
SRCS     := main.c args.c ip.c mac.c net.c arp.c util.c
OBJS     := $(SRCS:%.c=$(OBJDIR)/%.o)

all: $(NAME)

$(NAME): $(LIBFT_A) $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) $(LIBFT_A) -o $(NAME)

$(LIBFT_A):
	$(MAKE) -C $(LIBFT)

$(OBJDIR)/%.o: $(SRCDIR)/%.c include/ft_malcolm.h | $(OBJDIR)
	$(CC) $(CFLAGS) $(CPPFLAGS) -c $< -o $@

$(OBJDIR):
	mkdir -p $(OBJDIR)

clean:
	rm -rf $(OBJDIR)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
