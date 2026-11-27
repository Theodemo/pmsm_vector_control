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
  /* double *y = block->y[0]; */
  /* double *u = block->u[0]; */
    
   double *y1 = block->y[0]; 
   double *y2 = block->y[1]; 
  
   double *u1 = block->u[0]; 
   double *u2 = block->u[1]; 
   double *u3 = block->u[2]; 
   double *u4 = block->u[3]; 
           
  int16_t ALPHA = (int16_t) (  u1[0] ) ;
  int16_t BETA = (int16_t) (  u2[0] ) ;
  int16_t SIN_THETA = (int16_t) (  u3[0] ) ;
  int16_t COS_THETA = (int16_t) (  u4[0] ) ;
  
  	int32_t temp1;
	int32_t temp2;


	
	temp1 =  (int16_t)(((int32_t)ALPHA * (int32_t)COS_THETA)>>15) +  (int16_t)(((int32_t)BETA  * (int32_t)SIN_THETA)>>15);
	temp2 =  (int16_t)(((int32_t)BETA  * (int32_t)COS_THETA)>>15) -  (int16_t)(((int32_t)ALPHA * (int32_t)SIN_THETA)>>15);
	
		/* output limitation */
	if (temp1 > INT16_MAX)
	{
		temp1 = INT16_MAX;
	}
	else
	{
		if (temp1 < -INT16_MAX)
		{
			temp1 = -INT16_MAX;
		}
	}
	
	if (temp2 > INT16_MAX)
	{
		temp2 = INT16_MAX;
	}
	else
	{
		if (temp2 < -INT16_MAX)
		{
			temp2 = -INT16_MAX;
		}
	}
	
	//D = (int16)(temp1);
	//Q = (int16)(temp2);
	
	y1[0] = (double)(temp1);
	y2[0] = (double)(temp2);
}

static void update(python_block *block)
{
  /* double * realPar = block->realPar; */
  /* int * intPar    = block->intPar; */
  /* double *y = block->y[0]; */
  /* double *u = block->u[0]; */
  
  
  /* double * realPar = block->realPar; */
  /* int * intPar    = block->intPar; */
  /* double *y = block->y[0]; */
  /* double *u = block->u[0]; */
    
   double *y1 = block->y[0]; 
   double *y2 = block->y[1]; 
  
   double *u1 = block->u[0]; 
   double *u2 = block->u[1]; 
   double *u3 = block->u[2]; 
   double *u4 = block->u[3]; 
           
  int16_t ALPHA = (int16_t) (  u1[0] ) ;
  int16_t BETA = (int16_t) (  u2[0] ) ;
  int16_t SIN_THETA = (int16_t) (  u3[0] ) ;
  int16_t COS_THETA = (int16_t) (  u4[0] ) ;
  
  	int32_t temp1;
	int32_t temp2;


	
	temp1 =  (int16_t)(((int32_t)ALPHA * (int32_t)COS_THETA)>>15) +  (int16_t)(((int32_t)BETA  * (int32_t)SIN_THETA)>>15);
	temp2 =  (int16_t)(((int32_t)BETA  * (int32_t)COS_THETA)>>15) -  (int16_t)(((int32_t)ALPHA * (int32_t)SIN_THETA)>>15);
	
		/* output limitation */
	if (temp1 > INT16_MAX)
	{
		temp1 = INT16_MAX;
	}
	else
	{
		if (temp1 < -INT16_MAX)
		{
			temp1 = -INT16_MAX;
		}
	}
	
	if (temp2 > INT16_MAX)
	{
		temp2 = INT16_MAX;
	}
	else
	{
		if (temp2 < -INT16_MAX)
		{
			temp2 = -INT16_MAX;
		}
	}
	
	//D = (int16)(temp1);
	//Q = (int16)(temp2);
	
	y1[0] = (double)(temp1);
	y2[0] = (double)(temp2);
  
  
  
  
}

static void end(python_block *block)
{
  /* double * realPar = block->realPar; */
  /* int * intPar    = block->intPar; */
  /* double *y = block->y[0]; */
  /* double *u = block->u[0]; */

}

void park_transf_INT16_function(int flag, python_block *block)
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


