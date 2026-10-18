#include <math.h>
#include "raylib.h"
#define N_O_ROT 33

int main()
{
	char o1,o2,o3;
	int x_cen,y_cen,u,v;
	int motion_arr[N_O_ROT][3]=
	{
		51,125,184,
		30,-123,93,	//1
		51,125,184,
		-28,-65,93,	//2
		51,125,184,
		27,122,31,	//3
		51,125,184,
		64,63,53,		//4
		51,125,184,
		19,-137,118,	//5
		51,125,184,
		-39,-74,113,	//6
		51,125,184,
		-19,136,62,		//7
		51,125,184,
		39,74,67,			//8
		51,125,184,
		-28,-121,149,	//9
		51,125,184,
		-63,-64,128, 	//10
		51,125,184,
		-28,122,87,		//11
		51,125,184,
		28,65,87,			//12
		51,125,184,
		-70,-94,164,	 //13
		51,125,184,
		-108,-21,130,	//14
		51,125,184,
		-22,93,109,		//15
		51,125,184,
		39,27,114,			//16
		51,125,184
	};
	int ef_x,ef_y;		//end effector
	float x,y;
	float j1_l,j1_x,j1_y,j1_phi;	//joint 1
	float j2_l,j2_x,j2_y,j2_phi;	//joint 2
	float j3_l,j3_x,j3_y,j3_phi;	//joint 3
	int i,k1,k2,k3;

	InitWindow(640, 480, "SCARA Simulator");
	SetTargetFPS(60);

	x_cen=GetScreenWidth()/2;
	y_cen=GetScreenHeight()/2;

	/*initialize all joint variable*/
	j1_l=100;j1_x=j1_l;j1_y=0;j1_phi=0;
	j2_l=50;j2_x=j2_l;j2_y=0;j2_phi=0;
	j3_l=10;j3_x=j3_l;j3_y=0;j3_phi=0;
	i=0;

	/*using forward kinmatics*/
	/*knowing l1,l2,l3 and theta1,theta2,theta3, calculate end effector*/

/*	x=j1_l*cos(motion_arr[2]*PI/180);
	x=x+j2_l*cos(motion_arr[1]*PI/180 + motion_arr[2]*PI/180);
	x=x+j3_l*cos(motion_arr[0]*PI/180 + motion_arr[1]*PI/180 + motion_arr[2]*PI/180);
	y=j1_l*sin(motion_arr[2]*PI/180);
	y=y+j2_l*sin(motion_arr[1]*PI/180 + motion_arr[2]*PI/180);
	y=y+j3_l*sin(motion_arr[0]*PI/180 + motion_arr[1]*PI/180 + motion_arr[2]*PI/180);
	sprintf(buffer,"ACTUAL x = %f and y = %f",x,y);
	outtextxy(10,460,buffer);*/
	i=0;
	k1=k2=k3=0;
	o1=o2=o3=0;
	while(!WindowShouldClose() && !IsKeyPressed(KEY_ESCAPE))
	{
			BeginDrawing();
			ClearBackground(BLACK);
			DrawCircleLines(x_cen, y_cen, (int)(j1_l+j2_l+j3_l+20), WHITE);

			if((o1==0)&(i<N_O_ROT))	//calculate new position for joint 3
			{	//joint 3 is dependent on prev j3_phi,j2_phi,j1_phi
				j3_x = (j3_l)*cos((j3_phi+j2_phi+j1_phi)*PI/180) ;
				j3_y = (j3_l)*sin((j3_phi+j2_phi+j1_phi)*PI/180) ;
				if(j3_phi == motion_arr[i][0])	//if animation is over
					o1=1;  		//switch to next joint
				else
					j3_phi= (motion_arr[i][0]>k3)? j3_phi+1 : j3_phi-1;
			}
			if((o2==0)&(i<N_O_ROT))	//calculate new position for joint 2
			{	//joint 2 is dependent on prev j2_phi,j1_phi
				j2_x = (j2_l)*cos((j2_phi+j1_phi)*PI/180) ;
				j2_y = (j2_l)*sin((j2_phi+j1_phi)*PI/180) ;
				//along with joint 2 joint 3 will also move
				j3_x = (j3_l)*cos((j3_phi+j2_phi+j1_phi)*PI/180) ;
				j3_y = (j3_l)*sin((j3_phi+j2_phi+j1_phi)*PI/180) ;
				if(j2_phi == motion_arr[i][1])	//if animation is over
					o2=1; 	//switch to next joint
				else
					j2_phi=(motion_arr[i][1]>k2)?j2_phi+1:j2_phi-1;
			}
			if((o3==0)&(i<N_O_ROT))	//calculate new position of joint 1
			{	//joint 1 is dependent only on prev j1_phi
				j1_x = (j1_l)*cos(j1_phi*PI/180) ;
				j1_y = (j1_l)*sin(j1_phi*PI/180) ;
				//along with joint 1 joint 2 will also move
				j2_x = (j2_l)*cos((j2_phi+j1_phi)*PI/180) ;
				j2_y = (j2_l)*sin((j2_phi+j1_phi)*PI/180) ;
				//along with joint 1&2 joint 3 will also move
				j3_x = (j3_l)*cos((j3_phi+j2_phi+j1_phi)*PI/180) ;
				j3_y = (j3_l)*sin((j3_phi+j2_phi+j1_phi)*PI/180) ;
				if(j1_phi == motion_arr[i][2])	//if animation is over
					o3=1;   //point to joint 3
				else
					j1_phi=(motion_arr[i][2]>k1)?j1_phi+1:j1_phi-1 ;
			}

			if((o1)&&(o2)&&(o3))
			{
				o1=o2=o3=0;
				i+=1;	//switch to next motion array
				k1=j1_phi;
				k2=j2_phi;
				k3=j3_phi;
			}

			DrawText(TextFormat("END EFFECTOR x = %f and y = %f",j3_x+j2_x+j1_x,j3_y+j2_y+j1_y), 10, 450, 10, WHITE);
			DrawText(TextFormat("THETA1 = %f THETA2 = %f THETA3 = %f",j1_phi,j2_phi,j3_phi), 10, 460, 10, WHITE);

			/*draw joint 1*/
			x=x_cen;
			y=y_cen;
			DrawLine((int)x, (int)y, (int)(x+j1_x), (int)(y-j1_y), WHITE);
			DrawCircle((int)x, (int)y, 3, WHITE);
			/*draw joint 2*/
			x=x+j1_x;
			y=y-j1_y;
			DrawLine((int)x, (int)y, (int)(x+j2_x), (int)(y-j2_y), WHITE);
			DrawCircle((int)x, (int)y, 3, WHITE);
			/*draw joint 3*/
			x=x+j2_x;
			y=y-j2_y;
			DrawLine((int)x, (int)y, (int)(x+j3_x), (int)(y-j3_y), WHITE);
			DrawCircle((int)x, (int)y, 3, WHITE);
			/*draw end effector*/
//			circle(x+j3_x,y-j3_y,5);
			x=x+j3_x;
			y=y-j3_y;
			DrawLine((int)x, (int)y, (int)(x+20*cos((-90+j3_phi+j2_phi+j1_phi)*PI/180)), (int)(y-20*sin((-90+j3_phi+j2_phi+j1_phi)*PI/180)), MAGENTA);
			DrawLine((int)x, (int)y, (int)(x+20*cos((90+j3_phi+j2_phi+j1_phi)*PI/180)), (int)(y-20*sin((90+j3_phi+j2_phi+j1_phi)*PI/180)), MAGENTA);
			/*draw frame*/
			for(u=0;u<8;u++)
			{
				for(v=0;v<2;v++)
					DrawRectangleLines(x_cen-100+u*20, y_cen-150+v*50, 20, 50, GREEN);
			}
			/*draw source*/
			DrawRectangleLines(x_cen-70, y_cen+20, 20, 50, GREEN);
			EndDrawing();
//			if(j==0)
//				delay(100);
	}
	/* clean up */
	CloseWindow();
}
