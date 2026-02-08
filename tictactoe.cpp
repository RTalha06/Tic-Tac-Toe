#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

void printBoard(char x[3][3]) {
	for(int r=0; r<3; r++) {
		for(int c=0; c<3; c++){
		cout<<" "<<x[r][c]<<" ";
		if(c<2) cout<<"|";
	}
	cout<<endl;
	if(r<2) cout<<"---+---+---"<<endl;
	}
	cout<<"____________"<<endl<<endl;
}

void setStatus(int &x,char y[3][3],int r,int c) {
	bool status[4]= {true,true,true,true};
	x=1;
	int wstat[4]={0,0,0,0}, bstat[4]={0,0,0,0};
	for(int i=0; i<3; i++) {
		if(y[r][i]=='X') status[0]=false;
		if(y[i][c]=='X') status[1]=false;
		if(r==c && y[i][i]=='X') status[2]=false;
		if(r+c==2 && y[i][2-i]=='X') status[3]=false;
		
		//check for auto win
		if(i!=c && y[r][i]=='O') wstat[0]++;
		if(i!=r && y[i][c]=='O') wstat[1]++;
		if(i!=r && r==c && y[i][i]=='O') wstat[2]++;
		if(i!=r && r+c==2 && y[i][2-i]=='O') wstat[3]++;
		
        //Check to prevent auto loss
		if(i!=c && y[r][i]=='X') bstat[0]++;
		if(i!=r && y[i][c]=='X') bstat[1]++;
		if(i!=r && r==c && y[i][i]=='X') bstat[2]++;
		if(i!=r && r+c==2 && y[i][2-i]=='X') bstat[3]++;
	}
	for(int i=0; i<4; i++) {
		if(status[i]) x++;
	}
	for(int i=0;i<4;i++){
	    if(wstat[i]==2){
	       x=7;
	       break;
	    } 
	    if(bstat[i]==2) x=6;
	}
}

bool wincheck(char x[3][3]){
    for(int i=0;i<3;i++){
        if(x[i][0]!=' ' && x[i][0]==x[i][1] && x[i][1]==x[i][2]) return 1;
        if(x[0][i]!=' ' && x[0][i]==x[1][i] && x[1][i]==x[2][i]) return 1;
    }
    if(x[1][1]!=' '&&x[0][0]==x[1][1]&&x[1][1]==x[2][2]) return 1;
    if(x[1][1]!=' '&&x[2][0]==x[1][1]&&x[1][1]==x[0][2]) return 1;
    return 0;    
}

void chooseslot(int points[3][3], int slot[2]){
    int count[8]={0,0,0,0,0,0,0,0}, rpoint[8][9], cpoint[8][9], highest=0, ran;
    
    for(int r=0;r<3;r++){
        for(int c=0;c<3;c++){
            int score=points[r][c];
            rpoint[score][count[score]]=r;
            cpoint[score][count[score]]=c;
            count[score]++;
            if(score>highest) highest=score;
        }
    }
    
    ran=rand()%count[highest];
    slot[0]=rpoint[highest][ran];
    slot[1]=cpoint[highest][ran];
}

int main() {
    srand(time(0));
	char board[3][3]= {{' ',' ',' '},{' ',' ',' '},{' ',' ',' '}};
	string first;
	int empty=9, boardpos[3][3]={{1,2,3},{4,5,6},{7,8,9}};
	bool playerturn=true, gamedone=false;
		
	//Determine who gets the first turn
	cout<<"Do you want to go first?"<<endl;
	cin>>first;
	if(first=="no") playerturn=false;
    
    //Tictactoe Game
	while(empty>0&&!gamedone) {
		int points[3][3]= {0}, s[2];
			
		//Player's turn
        if(playerturn){
		    bool done=false;
		    while(!done) {
			    int r, c, pos;
			    bool found=false, exist=false;
			    while(!exist){
			        cout<<"Where do you want to place X?"<<endl;
			        cin>>pos;
			        if(pos>0&&pos<10){
			    for(int r1=0;r1<3&&!found;r1++){
			        for(int c1=0;c1<3;c1++){
			            if(boardpos[r1][c1]==pos){
			                r=r1;
			                c=c1;
			                found=true;
			                exist=true;
			                break;
			            }
			        }
			    }
			        }else cout<<"That position does not exist, please try again."<<endl;
			    }
			    if(board[r][c]==' ') {
				    board[r][c]='X';
				    printBoard(board);
				    --empty;
				    done=true;
			    } else {cout<<"That slot is taken, please try again"<<endl;}
		    }
        }
        playerturn=true;
		
		//Check if player won
		if(wincheck(board)){
		    cout<<"The player has won"<<endl;
		    gamedone=true;
		}
		
		//Computer's turn
		if(!gamedone&&empty>0){
		    for(int r1=0; r1<3; r1++) {
			    for(int c1=0; c1<3; c1++) {
				    if(board[r1][c1]==' ') setStatus(points[r1][c1],board,r1,c1);
			    }
		    }
		    chooseslot(points, s);
		    board[s[0]][s[1]]='O';
		    printBoard(board);
		    --empty;
        }
        
        //Check if Computer won
        if(wincheck(board)&&!gamedone){
            cout<<"The computer has won"<<endl;
            gamedone=true;
        }
        
        //Check for draw
        if(!gamedone&&empty==0){
            cout<<"It is a draw"<<endl;
        }
	}
	return 0;
}