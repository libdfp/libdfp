/* Floating point multiply and add (x * y + z)

   Copyright (C) 2026 Free Software Foundation, Inc.

   This file is part of the Decimal Floating Point C Library.

   The Decimal Floating Point C Library is free software; you can
   redistribute it and/or modify it under the terms of the GNU Lesser
   General Public License version 2.1.

   The Decimal Floating Point C Library is distributed in the hope that
   it will be useful, but WITHOUT ANY WARRANTY; without even the implied
   warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See
   the GNU Lesser General Public License version 2.1 for more details.

   You should have received a copy of the GNU Lesser General Public
   License version 2.1 along with the Decimal Floating Point C Library;
   if not, write to the Free Software Foundation, Inc., 51 Franklin
   Street, Fifth Floor, Boston, MA 02110-1301 USA.

   Please see libdfp/COPYING.txt for more information.  */

#ifndef _DECIMAL_SIZE
#  define _DECIMAL_SIZE 64
#endif

#if _DECIMAL_SIZE == 64
#  define decimalu decimal64
#  define __bid_fma __bid64_fma
#elif _DECIMAL_SIZE == 128
#  define decimalu decimal128
#  define __bid_fma __bid128_fma
#endif

#include <math.h>

#define FUNCTION_NAME fma
#include <dfpmacro.h>

/* bid_functions.h redefines these (wrongly). */
#undef isnan
#undef isinf
#undef signbit

#include "bid_conf.h"
#include "bid_functions.h"
#include "bid_gcc_intrinsics.h"

DEC_TYPE
INTERNAL_FUNCTION_NAME (DEC_TYPE x, DEC_TYPE y, DEC_TYPE z)
{
  union decimalu ux, uy, uz, res;
  ux.d = x;
  uy.d = y;
  uz.d = z;

  res.i = __bid_fma (ux.i, uy.i, uz.i);
  return res.d;
}

weak_alias (INTERNAL_FUNCTION_NAME, EXTERNAL_FUNCTION_NAME)
