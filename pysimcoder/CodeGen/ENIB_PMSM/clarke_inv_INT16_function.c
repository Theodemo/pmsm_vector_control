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

//#define INT16_MAX 32767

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
   double *a = block->y[0]; 
   double *b = block->y[1]; 
   double *c = block->y[2]; 
   
   double *beta = block->u[0]; 
   double *alpha = block->u[1];
  
  	//A = ALPHA;
  	
  	a[0] = alpha[0];
  	
	int32_t temp1;
	int32_t temp2;
	int32_t temp3;
	
	temp1 = alpha[0];
	temp1 >>= 1; 					// alpha / 2
	
	temp2 = (int16_t)(((int32_t)beta[0] * 28377)>>15); // beta * 0.866	
	
	temp3 = (temp2 - temp1);
	if (temp3 > INT16_MAX)
	{
		temp3 = INT16_MAX;
	}
	else
	{
		if (temp3 < -INT16_MAX)
		{
			temp3 = -INT16_MAX;
		}
	}
	//B = (int16)temp3;
	b[0]=(double)temp3;
	
	temp3 = (-temp1 - temp2);
	if (temp3 > INT16_MAX)
	{
		temp3 = INT16_MAX;
	}
	else
	{
		if (temp3 < -INT16_MAX)
		{
			temp3 = -INT16_MAX;
		}
	}
	//C = (int16)temp3;
	c[0]=(double)temp3;
  
  
}

static void update(python_block *block)
{
    /* double * realPar = block->realPar; */
  /* int * intPar    = block->intPar; */
   double *a = block->y[0]; 
   double *b = block->y[1]; 
   double *c = block->y[2]; 
   
   double *beta = block->u[0]; 
   double *alpha = block->u[1];
  
  	//A = ALPHA;
  	
  	a[0] = alpha[0];
  	
	int32_t temp1;
	int32_t temp2;
	int32_t temp3;
	
	temp1 = alpha[0];
	temp1 >>= 1; 					// alpha / 2
	
	temp2 = (int16_t)(((int32_t)beta[0] * 28377)>>15); // beta * 0.866	
	
	temp3 = (temp2 - temp1);
	if (temp3 > INT16_MAX)
	{
		temp3 = INT16_MAX;
	}
	else
	{
		if (temp3 < -INT16_MAX)
		{
			temp3 = -INT16_MAX;
		}
	}
	//B = (int16)temp3;
	b[0]=(double)temp3;
	
	temp3 = (-temp1 - temp2);
	if (temp3 > INT16_MAX)
	{
		temp3 = INT16_MAX;
	}
	else
	{
		if (temp3 < -INT16_MAX)
		{
			temp3 = -INT16_MAX;
		}
	}
	//C = (int16)temp3;
	c[0]=(double)temp3;
}

static void end(python_block *block)
{
  /* double * realPar = block->realPar; */
  /* int * intPar    = block->intPar; */
  /* double *y = block->y[0]; */
  /* double *u = block->u[0]; */

}

void clarke_inv_INT16_function(int flag, python_block *block)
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


