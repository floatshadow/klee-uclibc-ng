/* Copyright (C) 2004       Manuel Novoa III    <mjn3@codepoet.org>
 *
 * GNU Library General Public License (LGPL) version 2 or later.
 *
 * Dedicated to Toni.  See uClibc/DEDICATION.mjn3 for details.
 */

/* KLEE-uClibc 4144c28f1: wrap printf in KLEE_SYM_PRINTF so it can be left as an external
   when symbolic printf handling is not needed (for faster native printing). */
#ifdef KLEE_SYM_PRINTF

#include "_stdio.h"
#include <stdarg.h>

libc_hidden_proto(vfprintf)

libc_hidden_proto(printf)
int printf(const char * __restrict format, ...)
{
	va_list arg;
	int rv;

	va_start(arg, format);
	rv = vfprintf(stdout, format, arg);
	va_end(arg);

	return rv;
}
libc_hidden_def(printf)

#endif /* KLEE_SYM_PRINTF */
