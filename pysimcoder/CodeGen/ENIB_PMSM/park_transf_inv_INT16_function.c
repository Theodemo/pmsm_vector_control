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
    /* double * realPar = block->realPar; */
  /* int * intPar    = block->intPar; */
   double *alpha = block->y[0];
   double *beta = block->y[1];
    
   double *d = block->u[0]; 
   double *q = block->u[1]; 
   double *sin_thet = block->u[2]; 
   double *cos_thet = block->u[3]; 
  
	int16_t D = d[0];
	int16_t Q = q[0];  
 	int16_t SIN_THETA = sin_thet[0];
 	int16_t COS_THETA = cos_thet[0];
 		 
  	int32_t temp1;
	int32_t temp2;
	
	temp1 = (int16_t)(((int32_t)D * (int32_t)COS_THETA)>>15) - (int16_t)(((int32_t)Q * (int32_t)SIN_THETA)>>15);
	temp2 = (int16_t)(((int32_t)D * (int32_t)SIN_THETA)>>15) + (int16_t)(((int32_t)Q * (int32_t)COS_THETA)>>15);
	
	/* output limitation */
	if (temp1 > 32767)
	{
		temp1 = 32767;
	}
	else
	{
		if (temp1 < -32768)
		{
			temp1 = -32768;
		}
	}
	
	if (temp2 > 32767)
	{
		temp2 = 32767;
	}
	else
	{
		if (temp2 < -32768)
		{
			temp2 = -32768;
		}
	}
	

	
	//ALPHA = (int16)(temp1);
	//BETA  = (int16)(temp2);
	alpha[0] = (double) temp1;
  	beta[0] = (double) temp2;
}

static void update(python_block *block)
{

   double *alpha = block->y[0];
   double *beta = block->y[1];
    
   double *d = block->u[0]; 
   double *q = block->u[1]; 
   double *sin_thet = block->u[2]; 
   double *cos_thet = block->u[3]; 
  
	int16_t D = d[0];
	int16_t Q = q[0];  
 	int16_t SIN_THETA = sin_thet[0];
 	int16_t COS_THETA = cos_thet[0];
 		 
  	int32_t temp1;
	int32_t temp2;
	
	temp1 = (int16_t)(((int32_t)D * (int32_t)COS_THETA)>>15) - (int16_t)(((int32_t)Q * (int32_t)SIN_THETA)>>15);
	temp2 = (int16_t)(((int32_t)D * (int32_t)SIN_THETA)>>15) + (int16_t)(((int32_t)Q * (int32_t)COS_THETA)>>15);
	
	/* output limitation */
	if (temp1 > 32767)
	{
		temp1 = 32767;
	}
	else
	{
		if (temp1 < -32768)
		{
			temp1 = -32768;
		}
	}
	
	if (temp2 > 32767)
	{
		temp2 = 32767;
	}
	else
	{
		if (temp2 < -32768)
		{
			temp2 = -32768;
		}
	}
	

	
	//ALPHA = (int16)(temp1);
	//BETA  = (int16)(temp2);
	alpha[0] = (double) temp1;
  	beta[0] = (double) temp2;
  
  
}

static void end(python_block *block)
{
  /* double * realPar = block->realPar; */
  /* int * intPar    = block->intPar; */
  /* double *y = block->y[0]; */
  /* double *u = block->u[0]; */

}

void park_transf_inv_INT16_function(int flag, python_block *block)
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


