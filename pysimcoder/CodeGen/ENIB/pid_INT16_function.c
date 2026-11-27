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
   int * intPar    = block->intPar;
   
  int32_t Kp = intPar[0];
  int32_t Ki = intPar[1];
  //int32_t Kd = intPar[2];
  int32_t fs_div = intPar[3];
   
  int32_t ui = intPar[4];
  int32_t mem_out = intPar[5];
  int32_t cpt = intPar[6];

   
   double *IN = block->u[0]; 
   double *OUT = block->y[0]; 
  
  int32_t up;

 // static double mem_out = 3;
  int16_t coeff;

  

  
  
  
  
  
  if( cpt == fs_div )
  {
    if (Ki == 0)
    {
      ui = 0;
     
    }
	else
    {
	  coeff = (int16_t)((int32_t)(Kp*Ki) >> 15);
      ui = ui + (int32_t)(coeff*(int32_t)IN[0]);
     
    }
 

  up =  (int32_t)Kp * (int32_t)IN[0]; // Kp*err

   // ((int32_t)I_OLD<<15)
  //I_OLD = ui;//(int16_t)(ui>>15);
  OUT[0] = (int16_t)(up>>15) + (int16_t)(ui>>15);
  mem_out = OUT[0];
  //OUT[0] = ui;
  
  cpt = 0;
  }
  
  else
  {
	  
	  OUT[0] = mem_out;
		
  
	}
  
  cpt++;
  
  //OUT[0] = cpt;
 
  intPar[4] = ui;
  intPar[5] = mem_out;
  intPar[6] = cpt;
  
  
}

static void update(python_block *block)
{


  
  
}

static void end(python_block *block)
{
  /* double * realPar = block->realPar; */
  /* int * intPar    = block->intPar; */
  /* double *y = block->y[0]; */
  /* double *u = block->u[0]; */

}

void pid_INT16_function(int flag, python_block *block)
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


