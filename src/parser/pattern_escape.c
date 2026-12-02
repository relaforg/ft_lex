#include "pattern_internal.h"
#include "utils.h"
#include <ctype.h>

/*
** Appele avec le curseur SUR le caractere qui suit le '\'.
** Convention : en sortie, le curseur est SUR le dernier caractere de la
** sequence (ex. sur le '1' de "\x41"), pas apres. C'est l'appelant qui
** fait le pcur_advance final — d'ou les "pos--" ci-dessous.
*/

static unsigned char	escape_hex(t_pcur *p)
{
	char	buf[3];
	int		i;

	pcur_advance(p);
	i = 0;
	while (i < 2 && isxdigit(pcur_peek(p)))
	{
		buf[i++] = toupper(pcur_peek(p));
		pcur_advance(p);
	}
	buf[i] = 0;
	p->pos--;
	if (i == 0)
		return ('x');
	return (ft_atoi_base(buf, "0123456789ABCDEF"));
}

static unsigned char	escape_octal(t_pcur *p)
{
	char	buf[4];
	int		i;

	i = 0;
	while (i < 3 && pcur_peek(p) >= '0' && pcur_peek(p) <= '7')
	{
		buf[i++] = pcur_peek(p);
		pcur_advance(p);
	}
	buf[i] = 0;
	p->pos--;
	return (ft_atoi_base(buf, "01234567"));
}

unsigned char	parse_escape(t_pcur *p)
{
	unsigned char	c;

	c = pcur_peek(p);
	if (c == 'n')
		return ('\n');
	if (c == 't')
		return ('\t');
	if (c == 'f')
		return ('\f');
	if (c == 'v')
		return ('\v');
	if (c == 'r')
		return ('\r');
	if (c == 'x')
		return (escape_hex(p));
	if (c >= '0' && c <= '7')
		return (escape_octal(p));
	return (c);
}
