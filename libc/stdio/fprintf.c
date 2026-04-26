/* Copyright (C) 2004       Manuel Novoa III    <mjn3@codepoet.org>
 *
 * GNU Library General Public License (LGPL) version 2 or later.
 *
 * Dedicated to Toni.  See uClibc/DEDICATION.mjn3 for details.
 */

#include "_stdio.h"
#include <stdarg.h>

libc_hidden_proto(memcpy)
libc_hidden_proto(isatty)

libc_hidden_proto(fprintf)
int fprintf(FILE * __restrict stream, const char * __restrict format, ...)
{
	va_list arg;
	int rv;

	va_start(arg, format);

	/* KLEE-uClibc 4144c28f1: symbolic printf switch.
	   When KLEE_SYM_PRINTF is defined, always call vfprintf (instrumented).
	   Otherwise, for stdout/stderr, route through vprintf to escape to native
       printing for speed. */
#ifdef KLEE_SYM_PRINTF
	if (0) {
#else
	if (stream==stdout || stream==stderr) {
#endif
	  rv = vprintf(format, arg);
	} else {
	  rv = vfprintf(stream, format, arg);
	}
	va_end(arg);

	return rv;
}
libc_hidden_def(fprintf)
