#ifndef PATTERN_INTERNAL_H
# define PATTERN_INTERNAL_H

/*
** Header PRIVE du parseur de regex : seul src/parser/pattern*.c l'inclut.
** L'API publique reste pattern.h (pattern_parse).
**
** Grammaire (du moins prioritaire au plus prioritaire) :
**   alt  := cat ('|' cat)*            pattern.c
**   cat  := star star*                pattern.c
**   star := atom ('*' | '+' | '?')*   pattern.c
**   atom := '.' | '(' alt ')' | '"'...'"' | '[' class ']'
**         | char ('{' n [',' [m]] '}')?
**                                     pattern_atom.c / pattern_class.c
**                                     pattern_repeat.c
*/

# include "pattern.h"
# include <stdbool.h>
# include <stdint.h>

/* pattern.c : les 3 niveaux "binaires/postfixes" */
t_node			*parse_alt(t_pcur *p);
t_node			*parse_cat(t_pcur *p);
t_node			*parse_star(t_pcur *p);

/* pattern_atom.c : les feuilles */
t_node			*parse_atom(t_pcur *p);

/* pattern_class.c : [ ... ] (le '[' est deja consomme) */
t_node			*parse_class(t_pcur *p);

/* pattern_repeat.c : c{n}, c{n,}, c{n,m} (WIP) */
t_node			*parse_interval(t_pcur *p, t_node *node);

/* pattern_escape.c : lit la sequence apres '\' ; le curseur reste SUR
** le dernier caractere de la sequence (l'appelant fait l'advance). */
unsigned char	parse_escape(t_pcur *p);

/* charset.c : remplissage de bitsets de 256 bits */
void			set_lower(uint64_t set[]);
void			set_upper(uint64_t set[]);
void			set_alpha(uint64_t set[]);
void			set_digit(uint64_t set[]);
void			set_alnum(uint64_t set[]);
void			set_punctuation(uint64_t set[]);
void			set_space(uint64_t set[]);
void			set_blank(uint64_t set[]);
void			set_cntrl(uint64_t set[]);
void			set_graph(uint64_t set[]);
void			set_print(uint64_t set[]);
void			set_xdigit(uint64_t set[]);
void			set_range(uint64_t set[], unsigned char lo, unsigned char hi);

#endif
