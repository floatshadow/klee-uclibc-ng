/* Copyright (C) 2004       Manuel Novoa III    <mjn3@codepoet.org>
 *
 * GNU Library General Public License (LGPL) version 2 or later.
 *
 * Dedicated to Toni.  See uClibc/DEDICATION.mjn3 for details.
 */

/* KLEE-uClibc 4144c28f1: wrap vprintf in KLEE_SYM_PRINTF so it can be left as an external
   when symbolic printf handling is not needed (for faster native printing). */
#ifdef KLEE_SYM_PRINTF

#include "_stdio.h"
#include <stdarg.h>

libc_hidden_proto(vfprintf)

int vprintf(const char * __restrict format, va_list arg)
{
	return vfprintf(stdout, format, arg);
}

#endif /* KLEE_SYM_PRINTF */
