/*
COPYRIGHT (C) 2009  Roberto Bucher (roberto.bucher@supsi.ch)

This library is free software; you can redistribute it and/or
modify it under the terms of the GNU Lesser General Public
License as published by the Free Software Foundation; either
version 2 of the License, or (at your option) any later version.

This library is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
Lesser General Public License for more details.

You should have received a copy of the GNU Lesser General Public
License along with this library; if not, write to the Free Software
Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA 02111-1307 USA.
*/

#include <pyblock.h>
#include <stdint.h>

#include "lookup_table.h"


#ifdef __STM32__
	#include "arm_common_tables.h"
	#include "arm_math.h"
#endif

/*
 * Sine data in 16 bit format.
 * -128..0..127 ~ -Pi..0..Pi/256*255
 */
#ifndef __NO_SIN_TABLE16__
        const int16_t Sin2_Table16[257]  = {
                     0,    804,   1608,   2410,   3212,   4011,   4808,   5602,
                  6393,   7179,   7962,   8739,   9512,  10278,  11039,  11793,
                 12539,  13279,  14010,  14732,  15446,  16151,  16846,  17530,
                 18204,  18868,  19519,  20159,  20787,  21403,  22005,  22594,
                 23170,  23731,  24279,  24811,  25329,  25832,  26319,  26790,
                 27245,  27683,  28105,  28510,  28898,  29268,  29621,  29956,
                 30273,  30571,  30852,  31113,  31356,  31580,  31785,  31971,
                 32137,  32285,  32412,  32521,  32609,  32678,  32728,  32757,
                 32767,  32757,  32728,  32678,  32609,  32521,  32412,  32285,
                 32137,  31971,  31785,  31580,  31356,  31113,  30852,  30571,
                 30273,  29956,  29621,  29268,  28898,  28510,  28105,  27683,
                 27245,  26790,  26319,  25832,  25329,  24811,  24279,  23731,
                 23170,  22594,  22005,  21403,  20787,  20159,  19519,  18868,
                 18204,  17530,  16846,  16151,  15446,  14732,  14010,  13279,
                 12539,  11793,  11039,  10278,   9512,   8739,   7962,   7179,
                  6393,   5602,   4808,  4011,    3212,   2410,   1608,    804,
                     0,   -804,  -1608,  -2410,  -3212,  -4011,  -4808,  -5602,
                 -6393,  -7179,  -7962, -8739,   -9512, -10278, -11039, -11793,
                -12539, -13279, -14010, -14732, -15446, -16151, -16846, -17530,
                -18204, -18868, -19519, -20159, -20787, -21403, -22005, -22594,
                -23170, -23731, -24279, -24811, -25329, -25832, -26319, -26790,
                -27245, -27683, -28105, -28510, -28898, -29268, -29621, -29956,
                -30273, -30571, -30852, -31113, -31356, -31580, -31785, -31971,
                -32137, -32285, -32412, -32521, -32609, -32678, -32728, -32757,
                -32767, -32757, -32728, -32678, -32609, -32521, -32412, -32285,
                -32137, -31971, -31785, -31580, -31356, -31113, -30852, -30571,
                -30273, -29956, -29621, -29268, -28898, -28510, -28105, -27683,
                -27245, -26790, -26319, -25832, -25329, -24811, -24279, -23731,
                -23170, -22594, -22005, -21403, -20787, -20159, -19519, -18868,
                -18204, -17530, -16846, -16151, -15446, -14732, -14010, -13279,
                -12539, -11793, -11039, -10278, -9512,   -8739,  -7962,  -7179,
                 -6393,  -5602,  -4808,  -4011, -3212,   -2410,  -1608,   -804, 0}; 
#endif



#define HALFPIINT16 0x4000			/* Pi/2	[Q15] */

static void init(python_block *block)
{
  /* double * realPar = block->realPar; */
  /* int * intPar    = block->intPar; */
  /* double *y = block->y[0]; */
  /* double *u = block->u[0]; */

}

static void inout(python_block *block)
{
  /* double * realPar = block->realPar; */
  /* int * intPar    = block->intPar; */
   double *y = block->y[0]; 
   double *u = block->u[0]; 
   
#ifdef __STM32__
// TARGET CODE HERE	
	y[0]=(double)(arm_cos_q15(u[0]));   
#else
//  PC SIM CODE HERE
	int16_t out;
	LOOKUP16(Sin2_Table16, HALFPIINT16-(int16_t)u[0], out);
	y[0] = (double)out;
#endif 
  
}

static void update(python_block *block)
{
  /* double * realPar = block->realPar; */
  /* int * intPar    = block->intPar; */
  /* double *y = block->y[0]; */
  /* double *u = block->u[0]; */
  
}

static void end(python_block *block)
{
  /* double * realPar = block->realPar; */
  /* int * intPar    = block->intPar; */
  /* double *y = block->y[0]; */
  /* double *u = block->u[0]; */

}

void cos_INT16_function(int flag, python_block *block)
{
  if (flag==CG_OUT){          /* get input */
    inout(block);
  }
  else if (flag == CG_STUPD){
    update(block);
  }
  else if (flag==CG_END){     /* termination */ 
    end(block);
  }
  else if (flag ==CG_INIT){    /* initialisation */
    init(block);
  }
}


