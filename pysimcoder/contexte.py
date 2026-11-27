p = 4
#K = 0.046/3
K = 0.046/1.5
J = 1.5E-4*3
inv_J = 1/J
L = (6.4E-4)/3	#6.4E-4
R = 0.46/3	#0.46
V_alim = 24.0

R_shunt=0.33
Gain_AOP=1.53
ADC=(1.0/(3.3*8.0))


#Gain_I = -R_shunt*Gain_AOP*ADC # Gain_I = -0.019125
Gain_I=-0.0015

PI=3.14159265359

G_rad_rpm = 60.0/(2.0*PI)

G_DUTY=(1.0/2048.0)

KP_PI_CURRENT=30000


Tt=0.001
