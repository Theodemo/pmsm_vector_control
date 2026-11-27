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

#define	ZERO99	0x7FFF
#define	ZERO5	0x4000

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
  	int16_t Sector = 0;
int16_t Va,Vb,Vc;
int16_t t1,t2;
int16_t T0 =0;
int16_t T1 =0;
int16_t T2 =0;
int16_t DUTY1 = 0;
int16_t DUTY2 = 0;
int16_t DUTY3 = 0;
	
  /* double * realPar = block->realPar; */
  /* int * intPar    = block->intPar; */
   double *duty1 = block->y[0]; 
   double *duty2 = block->y[1]; 
   double *duty3 = block->y[2]; 
   
   double *va = block->u[0]; 
    double *vb = block->u[1]; 
     double *vc = block->u[2]; 
   
   int16_t VA = (int16_t ) va[0];
   int16_t VB = (int16_t ) vb[0];  
   int16_t VC = (int16_t ) vc[0];

// 60 degree Sector determination
	if (VA> 0)
       Sector = 1;
    if (VB> 0)
       Sector = Sector + 2;
    if (VC> 0)
       Sector = Sector + 4;

	Va=VA;
	Vb=VB+Va;
	Vc=VC+Va;
	
    if (Sector==0)  // Sector 0: this is special case for (Ualpha,Ubeta) = (0,0)
    {
       T0 = ZERO5; // 0.5
       T1 = ZERO5;
       T2 = ZERO5;
    }
	else if (Sector==1)  // Sector 1: t1=Z and t2=Y (abc ---> Tb,Ta,Tc)
    {
       t1 = Vc;
       t2 = Vb;            
       T1 = ZERO99 - t1 - t2;//arm_sub_q31(&zero99,&t1,&interne,1);arm_sub_q31(&interne,&t2,&T[1],1);
       T1 = T1>>1;      	// tbon = (1-t1-t2)/2      
       T0=T1 + t1;			//arm_add_q31(&T[1],&t1,&T[0],1);	// taon = tbon+t1
       T2=T0 + t2;			//arm_add_q31(&T[0],&t2,&T[2],1);// tcon = taon+t2            
    }
    else if (Sector==2)  // Sector 2: t1=Y and t2=-X (abc ---> Ta,Tc,Tb)
    {
       t1 = Vb;
       t2 = -Va;    
       T0 = ZERO99 - t1 - t2;// //arm_sub_q31(&zero99,&t1,&interne,1);arm_sub_q31(&interne,&t2,&T[0],1);
       T0 = T0>>1;      // taon = (1-t1-t2)/2
       T2 = T0+t1;		//arm_add_q31(&T[0],&t1,&T[2],1);	// tcon = taon+t1
       T1 = T2+t2;		//arm_add_q31(&T[2],&t2,&T[1],1);	// tbon = tcon+t2
    }	
    else if (Sector==3)  // Sector 3: t1=-Z and t2=X (abc ---> Ta,Tb,Tc)
    {
       t1 = -Vc;
       t2 = Va;
       T0 = ZERO99 - t1 - t2;// arm_sub_q31(&zero99,&t1,&interne,1);// arm_sub_q31(&interne,&t2,&T[0],1);    
       T0 = T0>>1;      	// taon = (1-t1-t2)/2
       T1 = T0 + t1;		// arm_add_q31(&T[0],&t1,&T[1],1); // tbon = taon+t1
       T2 = T1 + t2;		// arm_add_q31(&T[1],&t2,&T[2],1);// tcon = tbon+t2
    }
    else if (Sector==4)  // Sector 4: t1=-X and t2=Z (abc ---> Tc,Tb,Ta)
    {
       t1 = -Va;
       t2 = Vc;
       T2 = ZERO99 - t1 - t2;// arm_sub_q31(&zero99,&t1,&interne,1);// arm_sub_q31(&interne,&t2,&T[2],1);
       T2 = T2>>1;      			// tcon = (1-t1-t2)/2
       T1 = T2 + t1;	// arm_add_q31(&T[2],&t1,&T[1],1);	// tbon = tcon+t1
       T0 = T1 + t2;	// arm_add_q31(&T[1],&t2,&T[0],1); // taon = tbon+t2
    }
    else if (Sector==5)  // Sector 5: t1=X and t2=-Y (abc ---> Tb,Tc,Ta)
    {
       t1 = Va;
       t2 = -Vb;
       T1 = ZERO99 - t1 - t2;// arm_sub_q31(&zero99,&t1,&interne,1);// arm_sub_q31(&interne,&t2,&T[1],1);
       T1=T1>>1;      	// tbon = (1-t1-t2)/2
       T2 = T1 + t1;	// arm_add_q31(&T[1],&t1,&T[2],1);	// tcon = tbon+t1
       T0 = T2 + t2;	// arm_add_q31(&T[2],&t2,&T[0],1);	// taon = tcon+t2
    }
    else if (Sector==6)  // Sector 6: t1=-Y and t2=-Z (abc ---> Tc,Ta,Tb)
    {
       t1 = -Vb;
       t2 = -Vc;
       T2 = ZERO99 - t1 - t2;// arm_sub_q31(&zero99,&t1,&interne,1);// arm_sub_q31(&interne,&t2,&T[2],1);
       T2 = T2>>1;      	// tcon = (1-t1-t2)/2
       T0 = T2 + t1;		// arm_add_q31(&T[2],&t1,&T[0],1);// taon = tcon+t1
       T1 = T0 + t2;		// arm_add_q31(&T[0],&t2,&T[1],1);// tbon = taon+t2
    }    
// Convert the unsigned GLOBAL_Q format (ranged (0,1)) -> signed GLOBAL_Q format (ranged (-1,1))
	DUTY1 = (T0 - ZERO5) << 1;
	DUTY2 = (T1 - ZERO5) << 1;
	DUTY3 = (T2 - ZERO5) << 1;
	
	duty1[0]=(double) DUTY1;
	duty2[0]=(double) DUTY2;  
	duty3[0]=(double) DUTY3;
}

static void update(python_block *block)
{
  /* double * realPar = block->realPar; */
  /* int * intPar    = block->intPar; */
  /* double *y = block->y[0]; */
  /* double *u = block->u[0]; */
  	int16_t Sector = 0;
int16_t Va,Vb,Vc;
int16_t t1,t2;
int16_t T0 =0;
int16_t T1 =0;
int16_t T2 =0;
int16_t DUTY1 = 0;
int16_t DUTY2 = 0;
int16_t DUTY3 = 0;
	
  /* double * realPar = block->realPar; */
  /* int * intPar    = block->intPar; */
   double *duty1 = block->y[0]; 
   double *duty2 = block->y[1]; 
   double *duty3 = block->y[2]; 
   
   double *va = block->u[0]; 
    double *vb = block->u[1]; 
     double *vc = block->u[2]; 
   
   int16_t VA = (int16_t ) va[0];
   int16_t VB = (int16_t ) vb[0];  
   int16_t VC = (int16_t ) vc[0];

// 60 degree Sector determination
	if (VA> 0)
       Sector = 1;
    if (VB> 0)
       Sector = Sector + 2;
    if (VC> 0)
       Sector = Sector + 4;

	Va=VA;
	Vb=VB+Va;
	Vc=VC+Va;
	
    if (Sector==0)  // Sector 0: this is special case for (Ualpha,Ubeta) = (0,0)
    {
       T0 = ZERO5; // 0.5
       T1 = ZERO5;
       T2 = ZERO5;
    }
	else if (Sector==1)  // Sector 1: t1=Z and t2=Y (abc ---> Tb,Ta,Tc)
    {
       t1 = Vc;
       t2 = Vb;            
       T1 = ZERO99 - t1 - t2;//arm_sub_q31(&zero99,&t1,&interne,1);arm_sub_q31(&interne,&t2,&T[1],1);
       T1 = T1>>1;      	// tbon = (1-t1-t2)/2      
       T0=T1 + t1;			//arm_add_q31(&T[1],&t1,&T[0],1);	// taon = tbon+t1
       T2=T0 + t2;			//arm_add_q31(&T[0],&t2,&T[2],1);// tcon = taon+t2            
    }
    else if (Sector==2)  // Sector 2: t1=Y and t2=-X (abc ---> Ta,Tc,Tb)
    {
       t1 = Vb;
       t2 = -Va;    
       T0 = ZERO99 - t1 - t2;// //arm_sub_q31(&zero99,&t1,&interne,1);arm_sub_q31(&interne,&t2,&T[0],1);
       T0 = T0>>1;      // taon = (1-t1-t2)/2
       T2 = T0+t1;		//arm_add_q31(&T[0],&t1,&T[2],1);	// tcon = taon+t1
       T1 = T2+t2;		//arm_add_q31(&T[2],&t2,&T[1],1);	// tbon = tcon+t2
    }	
    else if (Sector==3)  // Sector 3: t1=-Z and t2=X (abc ---> Ta,Tb,Tc)
    {
       t1 = -Vc;
       t2 = Va;
       T0 = ZERO99 - t1 - t2;// arm_sub_q31(&zero99,&t1,&interne,1);// arm_sub_q31(&interne,&t2,&T[0],1);    
       T0 = T0>>1;      	// taon = (1-t1-t2)/2
       T1 = T0 + t1;		// arm_add_q31(&T[0],&t1,&T[1],1); // tbon = taon+t1
       T2 = T1 + t2;		// arm_add_q31(&T[1],&t2,&T[2],1);// tcon = tbon+t2
    }
    else if (Sector==4)  // Sector 4: t1=-X and t2=Z (abc ---> Tc,Tb,Ta)
    {
       t1 = -Va;
       t2 = Vc;
       T2 = ZERO99 - t1 - t2;// arm_sub_q31(&zero99,&t1,&interne,1);// arm_sub_q31(&interne,&t2,&T[2],1);
       T2 = T2>>1;      			// tcon = (1-t1-t2)/2
       T1 = T2 + t1;	// arm_add_q31(&T[2],&t1,&T[1],1);	// tbon = tcon+t1
       T0 = T1 + t2;	// arm_add_q31(&T[1],&t2,&T[0],1); // taon = tbon+t2
    }
    else if (Sector==5)  // Sector 5: t1=X and t2=-Y (abc ---> Tb,Tc,Ta)
    {
       t1 = Va;
       t2 = -Vb;
       T1 = ZERO99 - t1 - t2;// arm_sub_q31(&zero99,&t1,&interne,1);// arm_sub_q31(&interne,&t2,&T[1],1);
       T1=T1>>1;      	// tbon = (1-t1-t2)/2
       T2 = T1 + t1;	// arm_add_q31(&T[1],&t1,&T[2],1);	// tcon = tbon+t1
       T0 = T2 + t2;	// arm_add_q31(&T[2],&t2,&T[0],1);	// taon = tcon+t2
    }
    else if (Sector==6)  // Sector 6: t1=-Y and t2=-Z (abc ---> Tc,Ta,Tb)
    {
       t1 = -Vb;
       t2 = -Vc;
       T2 = ZERO99 - t1 - t2;// arm_sub_q31(&zero99,&t1,&interne,1);// arm_sub_q31(&interne,&t2,&T[2],1);
       T2 = T2>>1;      	// tcon = (1-t1-t2)/2
       T0 = T2 + t1;		// arm_add_q31(&T[2],&t1,&T[0],1);// taon = tcon+t1
       T1 = T0 + t2;		// arm_add_q31(&T[0],&t2,&T[1],1);// tbon = taon+t2
    }    
// Convert the unsigned GLOBAL_Q format (ranged (0,1)) -> signed GLOBAL_Q format (ranged (-1,1))
	DUTY1 = (T0 - ZERO5) << 1;
	DUTY2 = (T1 - ZERO5) << 1;
	DUTY3 = (T2 - ZERO5) << 1;
	
	duty1[0]=(double) DUTY1;
	duty2[0]=(double) DUTY2;  
	duty3[0]=(double) DUTY3;
}

static void end(python_block *block)
{
  /* double * realPar = block->realPar; */
  /* int * intPar    = block->intPar; */
  /* double *y = block->y[0]; */
  /* double *u = block->u[0]; */

}

void space_vector_INT16_function(int flag, python_block *block)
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


