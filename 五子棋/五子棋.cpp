#include<stdio.h>
#include<windows.h>
#include<conio.h>
#include<graphics.h>
#include<mmsystem.h>
#include<time.h>
#include<io.h>
#include<direct.h>
#pragma comment(lib,"winmm.lib")
#define margin_lr 80 
#define margin_tb 50
#define grid 60
#define size 15
typedef struct{
	int x,y;
	int width,height;
	const char* text;
	COLORREF color;
}Button;
typedef struct{
	int pre_col;
	int pre_row;
	int score;
}Artificial_Intelligence;
typedef struct{
	time_t timestamp;
	int history_mode; 
	int history_go_col[225];
	int history_go_row[225];
	int history_go_count;
	int history_winner=0;
}Record;
int go_board[size][size];
int mode;
int go_col[225];
int go_row[225];
int go_count;
int chance[3];
int winner;  
int dx[4]={1,0,1,1};
int dy[4]={0,1,1,-1};
Button bto[15]={
	{540,620,200,50,_T("退出游戏"),RGB(200,215,255)}, /* 0 */
	{100,480,200,50,_T("玩家对弈"),RGB(200,215,255)}, /* 1 */
	{400,480,200,50,_T("人机大战"),RGB(200,215,255)}, /* 2 */
	{700,480,200,50,_T("智械危机"),RGB(200,215,255)}, /* 3 */
	{260,620,200,50,_T("查看复盘"),RGB(200,215,255)}, /* 4 */
	{225,475,200,50,_T("执黑"),RGB(240,255,240)}, /* 5 */
	{575,475,200,50,_T("执白"),RGB(255,240,240)}, /* 6 */
	{130,925,150,50,_T("悔棋"),RGB(200,215,255)}, /* 7 */
	{720,925,150,50,_T("认输"),RGB(200,215,255)}, /* 8 */
	{350,925,300,50,_T("该黑棋下了"),RGB(240,255,240)}, /* 9 */
	{350,925,300,50,_T("该白棋下了"),RGB(255,240,240)}, /* 10 */
	{260,620,200,50,_T("回到菜单"),RGB(215,213,255)}, /* 11 */
	{400,925,200,50,_T("继续"),RGB(200,215,255)}, /* 12 */
	{400,450,200,100,_T("平局"),RGB(230,230,230)}, /* 13 */
	{400,620,200,50,_T("回到菜单"),RGB(215,213,255)}, /* 14 */
}; /* 我知道硬编码不优雅，但是没办法，它太好用了 */ 
Artificial_Intelligence ai[size][size];
Record rcd;
IMAGE inter_img;
IMAGE win_img;
IMAGE lose_img;
void playbgm(void){
	mciSendString("open \"bgm.mp3\" alias bgm",NULL,0,NULL);
	mciSendString("setaudio bgm volume to 30",NULL,0,NULL);
	mciSendString("play bgm repeat",NULL,0,NULL);
}
void stone_click(void){
	mciSendString("close effect",NULL,0,NULL);
	mciSendString("open \"click.mp3\" alias effect",NULL,0,NULL);
	mciSendString("play effect from 0",NULL,0,NULL);
}
void happy(void){
	mciSendString("close win",NULL,0,NULL);
	mciSendString("open \"winner.mp3\" alias win",NULL,0,NULL);
	mciSendString("play win from 0",NULL,0,NULL);
	putimage(150,150,&win_img);
}
void sad(void){
	mciSendString("close lose",NULL,0,NULL);
	mciSendString("open \"loser.mp3\" alias lose",NULL,0,NULL);
	mciSendString("play lose from 0",NULL,0,NULL);
	putimage(150,250,&lose_img);
}
void wallpaper(void){
	cleardevice();
	putimage(0,0,&inter_img);
}
void draw_board(void){
    setbkcolor(RGB(222,184,135));
    cleardevice(); 
    setlinecolor(RGB(120,85,45));
    setlinestyle(PS_SOLID, 4);
    rectangle(margin_lr-18,margin_tb-18,margin_lr+(size-1)*grid+18,margin_tb+(size-1)*grid+18);
    setlinestyle(PS_SOLID,2);
    setlinecolor(RGB(60,45,30));
    for (int i=0;i<size;i++){
        int x=margin_lr+i*grid;
        line(x,margin_tb,x,margin_tb+(size-1)*grid);
        int y=margin_tb+i*grid;
        line(margin_lr,y,margin_lr+(size-1)*grid,y);
    }
    setlinestyle(PS_SOLID,1);
    int star[5][2]={{3,3},{11,3},{7,7},{3,11},{11,11}};
    setfillcolor(RGB(60,45,30));
    for (int i=0; i<5;i++) {
        solidcircle(margin_lr+star[i][0]*grid,margin_tb+star[i][1]*grid,6);
    }
    setbkmode(TRANSPARENT);
    settextstyle(16,0,_T("等线"));
    settextcolor(RGB(90,65,40));
    for (int i=0;i<size;i++){
        char buf[4];
        sprintf(buf,"%c",'A'+i);
        outtextxy(margin_lr+i*grid-5,margin_tb-42,buf);
        sprintf(buf,"%d",i+1);
        outtextxy(margin_lr-42, margin_tb+i*grid-8,buf);
    }
}
void draw_go(int player,int px,int py){
	if(player==1){
		setfillcolor(RGB(0,0,0));
	}
	else if(player==2){
		setfillcolor(RGB(255,255,255));
	}
	solidcircle(px,py,grid/2-5);
}
void draw_highlight(int px,int py){
	setfillcolor(RGB(0,150,255));
	solidcircle(px,py,grid/2-23);
}
void draw_button(int start,int end){
	settextcolor(RGB(30,30,30));
	setbkmode(TRANSPARENT);
	settextstyle(20,0,_T("等线"));
	for(int i=start;i<=end;i++){
		setlinecolor(RGB(30,30,30));
		setlinestyle(PS_SOLID,2);
		setfillcolor(bto[i].color);
		fillrectangle(bto[i].x,bto[i].y,bto[i].x+bto[i].width,bto[i].y+bto[i].height);
		int tw=textwidth(bto[i].text); 
		int th=textheight(bto[i].text); 
		outtextxy(bto[i].x+(bto[i].width-tw)/2,bto[i].y+(bto[i].height-th)/2,bto[i].text);
	}
}
int hit_button(const MOUSEMSG* msg,int index){
	if(msg->x>=bto[index].x&&msg->x<=bto[index].x+bto[index].width&&msg->y>=bto[index].y&&msg->y<=bto[index].y+bto[index].height){
		return 1;
	}
	return 0;
}
int five(int player,int target,int col,int row){
	int virtual_player;
	if(target){
		virtual_player=player;
	}
	else{
		virtual_player=3-player;
	}
	for(int k=0;k<4;k++){
		int count=1;
		int nc,nr;
		for(int i=1;i<5;i++){
			nc=col+dx[k]*i;
			nr=row+dy[k]*i;
			if(nc<0||nr<0||nc>=size||nr>=size){
				break;
			}
			if(go_board[nr][nc]!=virtual_player){
				break;
			}
			count++;
		}
		for(int i=1;i<5;i++){
			nc=col-dx[k]*i;
			nr=row-dy[k]*i;
			if(nc<0||nr<0||nc>=size||nr>=size){
				break;
			}
			if(go_board[nr][nc]!=virtual_player){
				break;
			}
			count++;
		}
		if(count>=5){
			return 1;
		}
	}
	return 0;
}
int logic(int player,int target,int type,int stones,int col,int row){
	int virtual_player;
	if(target){
		virtual_player=player;
	}
	else{
		virtual_player=3-player;
	}
	int direction[4];
	int number=0;
	int forward[4]={1,1,1,1};
	int backward[4]={1,1,1,1};
	int nc,nr;
	for(int k=0;k<4;k++){
		direction[k]=0;
		int count=1;
		for(int i=1;i<stones;i++){
			nc=col+dx[k]*i;
			nr=row+dy[k]*i;
			if(nc<0||nr<0||nc>=size||nr>=size){
				break;
			}
			if(go_board[nr][nc]!=virtual_player){
				break;
			}
			count++;
			forward[k]++;
		}
		for(int i=1;i<stones;i++){
			nc=col-dx[k]*i;
			nr=row-dy[k]*i;
			if(nc<0||nr<0||nc>=size||nr>=size){
				break;
			}
			if(go_board[nr][nc]!=virtual_player){
				break;
			}
			count++;
			backward[k]++;
		}
		if(count==stones){
			direction[k]=1;
		}
	}
	if(type){
		for(int k=0;k<4;k++){
			if(direction[k]){
				nc=col+dx[k]*forward[k];
				nr=row+dy[k]*forward[k];
				if(nc<0||nr<0||nc>=size||nr>=size){
					continue;
				}
				if(go_board[nr][nc]!=0){
					continue;
				}
				nc=col-dx[k]*backward[k];
				nr=row-dy[k]*backward[k];
				if(nc<0||nr<0||nc>=size||nr>=size){
					continue;
				}
				if(go_board[nr][nc]!=0){
					continue;
				}
				number++;
			}
		}
	}
	else{
		for(int k=0;k<4;k++){
			int endpoint=0;
			if(direction[k]){
				nc=col+dx[k]*forward[k];
				nr=row+dy[k]*forward[k];
				if(nc<0||nr<0||nc>=size||nr>=size){
					endpoint++;
				}
				else if(go_board[nr][nc]!=0){
					endpoint++;
				}
				nc=col-dx[k]*backward[k];
				nr=row-dy[k]*backward[k];
				if(nc<0||nr<0||nc>=size||nr>=size){
					endpoint++;
				}
				else if(go_board[nr][nc]!=0){
					endpoint++;
				}
				if(endpoint==1){
					number++;
				}
			}
		}
	}
	return number;
}
int judge_winner(int player,int col,int row){
	if(five(player,1,col,row)){
		winner=player;
		return 1;
	}
	return 0;
}
int menu(void){
	BeginBatchDraw();
	wallpaper();
	draw_button(0,4);
	EndBatchDraw();
	while(1){
		MOUSEMSG msg=GetMouseMsg();
		if(msg.uMsg==WM_LBUTTONDOWN){
			for(int i=0;i<5;i++){
				if(hit_button(&msg,i)){
					return i;
				}
			}
		}
	Sleep(20);
	}
}
void check(void){
	BeginBatchDraw();
	wallpaper();
	draw_button(0,0);
	draw_button(11,11);
	EndBatchDraw();
	while(1){
		MOUSEMSG msg=GetMouseMsg();
		if(msg.uMsg==WM_LBUTTONDOWN){
			if(hit_button(&msg,0)){
				exit(0);
			}
			if(hit_button(&msg,11)){
				return;
			}		
		}
		Sleep(20);
	}	
}
void reminder(int go_count){
	int i=go_count%2;
	if(i==0){
		draw_button(9,9);
	}
	if(i==1){
		draw_button(10,10);
	}
}
void Re_0(void)/* 从零开始 爱上你 */{
	go_count=0;
	chance[0]=0;
	chance[1]=1;
	chance[2]=1;
	winner=0; 
	for(int i=0;i<225;i++){
		go_col[i]=0;
		go_row[i]=0;
	}
	for(int i=0;i<size;i++){
		for(int j=0;j<size;j++){
			go_board[i][j]=0;
		}
	}
}
int retract(int player,const MOUSEMSG* msg){
	if(hit_button(msg,7)){
		if(chance[player]&&go_count>2){
			chance[player]--;
			int c1=go_col[go_count-1];
			int r1=go_row[go_count-1];
			int c2=go_col[go_count-2];
			int r2=go_row[go_count-2];
			go_board[r1][c1]=0;
			go_board[r2][c2]=0;
			go_count=go_count-2;
			draw_board();
			for(int i=0;i<go_count;i++){
				int player=1+i%2;
				int px=margin_lr+go_col[i]*grid;
				int py=margin_tb+go_row[i]*grid;
				draw_go(player,px,py);
			}
			return 1;
		}
		else{
			MessageBox(GetHWnd(),_T("不可悔棋"),_T("提示"),MB_OK); 
			return 0;
		} 
	}
	return 0;
}
int concede(int player,const MOUSEMSG* msg){
	if(hit_button(msg,8)){
		winner=3-player;
		return 1;
	}
	return 0;
}
int human_place_stone(const MOUSEMSG* msg,int *col,int *row){
	if(msg->uMsg!=WM_LBUTTONDOWN){
		return 0;
	}
	if(msg->x<margin_lr-20||msg->x>(size-1)*grid+margin_lr+20||msg->y<margin_tb-20||msg->y>(size-1)*grid+margin_tb+20){
		return 0;
	}
	for(int i=0;i<size;i++){
		if((msg->x>margin_lr+i*grid+20&&msg->x<margin_lr+i*grid+40)||(msg->y>margin_tb+i*grid+20&&msg->y<margin_tb+i*grid+40)){
			return 0;
		}
	} /* 棋子只能落在以格点为中心 40×40的正方形区域内 */ 
	int c=(msg->x-margin_lr+grid/2)/grid;
	int r=(msg->y-margin_tb+grid/2)/grid;
	if(go_board[r][c]!=0){
		return 0;
	}
	*col=c;
	*row=r;
	return 1;	
}
void ai_place_stone(int player,int *col,int *row){
	Artificial_Intelligence best;
	int biggest_score=0;
	for(int i=0;i<size;i++){
		for(int j=0;j<size;j++){
			ai[i][j].pre_col=j;
			ai[i][j].pre_row=i;
			ai[i][j].score=0;
			if(go_board[i][j]==0){
				/* 对于target，1表示attack，0表示defend      对于type，1表示alive，0表示sleeping */ 
				ai[i][j].score+=five(player,1,j,i)*100000000;
				ai[i][j].score+=five(player,0,j,i)*9000000;
				ai[i][j].score+=logic(player,1,1,4,j,i)*1000000;
				ai[i][j].score+=logic(player,1,1,3,j,i)*100000;
				ai[i][j].score+=logic(player,1,1,2,j,i)*10000;
				ai[i][j].score+=logic(player,1,0,4,j,i)*200000;
				ai[i][j].score+=logic(player,1,0,3,j,i)*20000;
				ai[i][j].score+=logic(player,1,0,2,j,i)*2000;
				ai[i][j].score+=logic(player,0,1,4,j,i)*800000;
				ai[i][j].score+=logic(player,0,1,3,j,i)*80000;
				ai[i][j].score+=logic(player,0,1,2,j,i)*8000;
				ai[i][j].score+=logic(player,0,0,4,j,i)*160000;
				ai[i][j].score+=logic(player,0,0,3,j,i)*16000;
				ai[i][j].score+=logic(player,0,0,2,j,i)*1600;
				ai[i][j].score+=100-(i-7)*(i-7)-(j-7)*(j-7);
			}
		}
	}
	for(int i=0;i<size;i++){
		for(int j=0;j<size;j++){
			if(ai[i][j].score>biggest_score){
				biggest_score=ai[i][j].score;
				best=ai[i][j];
			}
		}
	}
	*col=best.pre_col;
	*row=best.pre_row;
	if(go_count!=0){
		Sleep(400);
	}
}
void make_move(int player,int col,int row){
	stone_click();
	go_col[go_count]=col;
	go_row[go_count]=row;
	go_count++;
	if(player==1){
		go_board[row][col]=1;
	}
	if(player==2){
		go_board[row][col]=2;
	}
	int px;
	int py;
	px=margin_lr+col*grid;
	py=margin_tb+row*grid;
	draw_go(player,px,py);
	draw_highlight(px,py);
	if(go_count>1){
		px=margin_lr+go_col[go_count-2]*grid;
		py=margin_tb+go_row[go_count-2]*grid;
		draw_go(3-player,px,py);
	}
}
void record_game(void){
	rcd.timestamp=time(0);
	rcd.history_mode=mode;
	rcd.history_go_count=go_count;
	rcd.history_winner=winner;
	for(int i=0;i<go_count;i++){
		rcd.history_go_col[i]=go_col[i];
		rcd.history_go_row[i]=go_row[i];
	}
	char filename[64];
	sprintf(filename,"replays/%lld.dat",(long long)rcd.timestamp);
	FILE *fp=fopen(filename,"wb");
	if(fp==NULL){
		return;
	}
	fwrite(&rcd,sizeof(rcd),1,fp);
	fclose(fp);
}
void load_record(const char* filename){
	if(filename==NULL){
		return;
	}
	FILE *fp=fopen(filename,"rb");
	if(fp==NULL){
		return;
	}
	fread(&rcd,sizeof(rcd),1,fp);
	fclose(fp);
}
char* select_record(void){
	static char file[20][64];
	int file_count=0;
	int deleted=0;
	char buf[80];
	struct _finddata_t data;
	intptr_t handle=_findfirst("replays/*.dat",&data);
	if(handle!=-1){
		do{
			sprintf(file[file_count],"replays/%s",data.name);
			file_count++;
			if(file_count>=20){
				break;
			}
		}while(_findnext(handle,&data)==0);
		_findclose(handle);
	}
	while(1){
		deleted=0;
		BeginBatchDraw();
		wallpaper();
		draw_button(11,11);
		if (file_count==0){
			setfillcolor(RGB(200,230,255));
			fillrectangle(540,90,780,175);
            setbkmode(TRANSPARENT);
            settextstyle(24,0,_T("等线"));
            settextcolor(RGB(0,0,0));
            outtextxy(590,120,_T("暂无对局记录"));
        }
		for(int i=0;i<file_count;i++){
			FILE* fp=fopen(file[i],"rb");
			if(fp){
				fread(&rcd,sizeof(rcd),1,fp);
				fclose(fp);
			}
			int top=90+i*30;
			int bottom=120+i*30;
			setfillcolor(RGB(230,250,255));
			fillrectangle(590,top,880,bottom);
			setlinecolor(RGB(30,30,30));
			rectangle(590,top,880,bottom);
			line(810,top,810,bottom);
			const char* mode_name[4]={" ","玩家对弈","人机大战","智械危机"};
			const char* winner_name[3]={"平局","黑胜","白胜"};
			sprintf(buf,"%s %d步 %s",mode_name[rcd.history_mode],rcd.history_go_count,winner_name[rcd.history_winner]);
			settextstyle(24,0,_T("等线"));
			settextcolor(RGB(30,30,30));
			outtextxy(600,5+top,buf);
			settextcolor(RGB(230,30,70));
			settextstyle(24,0,_T("等线"));
			outtextxy(820,5+top,_T("删除"));
		}
		EndBatchDraw();
		while(1){
			MOUSEMSG msg=GetMouseMsg();
			if(msg.uMsg==WM_LBUTTONDOWN){
				if(hit_button(&msg,11)){
					return NULL;
				}
				for(int i=0;i<file_count;i++){
					int top=90+i*30;
					int bottom=120+i*30;
					if(msg.x>=590&&msg.x<=800&&msg.y>=top&&msg.y<=bottom){
						return file[i];
					}
					if(msg.x>=810&&msg.x<=880&&msg.y>=top&&msg.y<=bottom){
						remove(file[i]);
						for(int j=i; j<file_count-1; j++){
							strcpy(file[j], file[j+1]);
    					}
						file_count--;
						deleted=1;
						break;
					}
				}
			}
			if(deleted){
				break;
			}
		}
	}
}
void pvp(void){
	mode=1;
	Re_0();
	int player=1;
	int col,row;
	draw_board();
	while(1){
	BeginBatchDraw();
	draw_button(7,8);
	reminder(go_count);
	EndBatchDraw();
		MOUSEMSG msg=GetMouseMsg();
		if(msg.uMsg==WM_LBUTTONDOWN){
			if(retract(player,&msg)){
				continue;
			}
			if(concede(player,&msg)){
				sad();
				Sleep(1800);
				break;
			}
			if(human_place_stone(&msg,&col,&row)){
				make_move(player,col,row);
					if(judge_winner(player,col,row)){
						happy();
						Sleep(1800);
						break;
					}
				player=3-player;
			}
		}
		if(go_count==225){
			draw_button(13,13);
			Sleep(1800);
			break;
		}
	}
	record_game();
	check();
}
int pve(void){
	mode=2;
	BeginBatchDraw();
	wallpaper();
	draw_button(5,6);
	draw_button(14,14);
	EndBatchDraw();
	while(1){
		MOUSEMSG msg=GetMouseMsg();
		if(msg.uMsg==WM_LBUTTONDOWN){
			if(hit_button(&msg,5)){
				return 1;
			}
			if(hit_button(&msg,6)){
				return 2;
			}
			if(hit_button(&msg,14)){
				return 0;
			}
		}
	}
}
void pve_black(void){
	Re_0();
	int player=1;
	int col,row;
	draw_board();
	while(1){
		BeginBatchDraw();
		draw_button(7,8);
		reminder(go_count);
		EndBatchDraw();
		if(player==1){
			MOUSEMSG msg=GetMouseMsg();
			if(msg.uMsg==WM_LBUTTONDOWN){
				if(retract(player,&msg)){
					continue;
				}
				if(concede(player,&msg)){
					sad();
					Sleep(1800);
					break;
				}
				if(human_place_stone(&msg,&col,&row)){
					make_move(player,col,row);
						if(judge_winner(player,col,row)){
							happy();
							Sleep(1800);
							break;
						}
					player=3-player;
				}
			}
		}
		if(player==2){
			ai_place_stone(player,&col,&row);
			make_move(player,col,row);
			if(judge_winner(player,col,row)){
				sad();
				Sleep(1000);
				break;
			}
			player=3-player;
		}
		if(go_count==225){
			draw_button(13,13);
			Sleep(1800);
			break;
		}
	}
	record_game();
	check();
}
void pve_white(void){
	Re_0();
	int player=1;
	int col,row;
	draw_board();
	while(1){
		BeginBatchDraw();
		draw_button(7,8);
		reminder(go_count);
		EndBatchDraw();
		if(player==2){
			MOUSEMSG msg=GetMouseMsg();
			if(msg.uMsg==WM_LBUTTONDOWN){
				if(retract(player,&msg)){
					continue;
				}
				if(concede(player,&msg)){
					sad();
					Sleep(1800);
					break;
				}
				if(human_place_stone(&msg,&col,&row)){
					make_move(player,col,row);
						if(judge_winner(player,col,row)){
							happy();
							Sleep(1800);
							break;
						}
					player=3-player;
				}
			}
		}
		if(player==1){
			ai_place_stone(player,&col,&row);
			make_move(player,col,row);
			if(judge_winner(player,col,row)){
				sad();
				Sleep(1800);
				break;
			}
			player=3-player;
		}
		if(go_count==225){
			draw_button(13,13);
			Sleep(1800);
			break;
		}
	}
	record_game();
	check();
}
void eve(void){
	mode=3;
	Re_0();
	int player=1;
	int col,row;
	draw_board();
	while(1){
		BeginBatchDraw();
		draw_button(7,8);
		reminder(go_count);
		EndBatchDraw();
		if(player==1){
			ai_place_stone(player,&col,&row);
			make_move(player,col,row);
			if(judge_winner(player,col,row)){
				Sleep(1800);
				break;
			}
			player=3-player;
		}
		if(player==2){
			ai_place_stone(player,&col,&row);
			make_move(player,col,row);
			if(judge_winner(player,col,row)){
				Sleep(1800);
				break;
			}
			player=3-player;
		}
		if(go_count==225){
			draw_button(13,13);
			Sleep(1800);
			break;
		}
	}
	record_game();
	check();
}
void review(void){
	char* f=select_record();
	if(f==NULL){
		return;
	}
	load_record(f);
	draw_board();
	draw_button(12,12);
	if(rcd.history_go_count==0){
		Sleep(2000);
		check();
	}
	for(int i=0;i<rcd.history_go_count;i++){
		int player=1+i%2;
		int px=margin_lr+rcd.history_go_col[i]*grid;
		int py=margin_tb+rcd.history_go_row[i]*grid;
		draw_go(player,px,py);
		stone_click();
		if(i<rcd.history_go_count-1){
			while(1){
				MOUSEMSG msg=GetMouseMsg();
				if(msg.uMsg==WM_LBUTTONDOWN){
					if(hit_button(&msg,12)){
						break;
					}
				}
			}	
		}
		if(i==rcd.history_go_count-1){
			Sleep(2000);
			check();
		}
	}
}
int main(void){
	_mkdir("replays"); /* 创建文件夹，保证用户可以查看复盘 */ 
	initgraph(1000,1000);
	loadimage(&inter_img,_T("interface.png"));
	loadimage(&win_img,_T("win.png"));
	loadimage(&lose_img,_T("lose.png"));
	playbgm();	
	while(1){
		int choice=menu();
		if(choice==0){
			closegraph();
			return 0;
		}
		if(choice==1){
			pvp();
		}
		if(choice==2){
			int color=pve();
			if(color==1){
				pve_black();
			}
			if(color==2){
				pve_white();
			}
		}
		if(choice==3){
			eve();
		}
		if(choice==4){
			review();
		}
   	}
}
