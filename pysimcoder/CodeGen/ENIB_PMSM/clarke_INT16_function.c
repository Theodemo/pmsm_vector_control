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
  /* double *y = block->y[0]; */
  /* double *u = block->u[0]; */
   double *y1 = block->y[0]; 
   double *y2 = block->y[1]; 
   
   double *u1 = block->u[0]; 
   double *u2 = block->u[1]; 
   

  
  int16_t A = (int16_t) (  u1[0] ) ;
  int16_t B = (int16_t) (  u2[0] ) ;
  
  
  	int32_t temp;
	temp = B;
	temp <<= 1;   // B * 2
	temp += A; // A + 2*B
	temp = temp * 18907;
	temp >>= 15; // (A+2*B) * 0.577
	if (temp > 32767)
	{
		temp = 32767;
	}
	else
	{
		if (temp < -32768)
		{
			temp = -32768;
		}
	}
	//BETA = (int16)temp;
	//ALPHA = A;
  
	y1[0] = (double) A;
  	y2[0] = (double) temp;
  
}

static void update(python_block *block)
{
  /* double * realPar = block->realPar; */
  /* int * intPar    = block->intPar; */
   double *y1 = block->y[0]; 
   double *y2 = block->y[1]; 
   
   double *u1 = block->u[0]; 
   double *u2 = block->u[1]; 
   

  
  int16_t A = (int16_t) (  u1[0] ) ;
  int16_t B = (int16_t) (  u2[0] ) ;
  
  
  	int32_t temp;
	temp = B;
	temp <<= 1;   // B * 2
	temp += A; // A + 2*B
	temp = temp * 18907;
	temp >>= 15; // (A+2*B) * 0.577
	if (temp > 32767)
	{
		temp = 32767;
	}
	else
	{
		if (temp < -32768)
		{
			temp = -32768;
		}
	}
	//BETA = (int16)temp;
	//ALPHA = A;
  
	y1[0] = (double) A;
  	y2[0] = (double) temp;
  
  
  
  
}

static void end(python_block *block)
{
  /* double * realPar = block->realPar; */
  /* int * intPar    = block->intPar; */
  /* double *y = block->y[0]; */
  /* double *u = block->u[0]; */

}

void clarke_INT16_function(int flag, python_block *block)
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


