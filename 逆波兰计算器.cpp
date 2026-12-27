#include<stdio.h>
int calculate(int a,int b,char symbol){
	int temp_outcome;
	if(symbol=='+'){
		temp_outcome=a+b;
	}
	if(symbol=='-'){
		temp_outcome=a-b;
	}
	if(symbol=='*'){
		temp_outcome=a*b;
	}
	if(symbol=='/'){
		temp_outcome=a/b;
	}
	return temp_outcome;
}
int main(){
    int count=0;
    int index[100]={0};
    char element[100][10];
    int number[100]={0};
    char ch;
    int a=0;
    int b=0;
    int outcome;
    while((ch=getchar())!='\n' && ch!=EOF){
        if(ch!=' '){
            element[count][index[count]]=ch;
            index[count]++;
        }
        else{
        	count++;
		}
    }
    for(int i=0;i<=count;i++){
    	if(element[i][0]>='0'&&element[i][0]<='9'){
    		for(int j=0;j<index[i];j++){
    			number[i]=number[i]*10+(element[i][j]-'0');
			}
		}
	}
	/* ChatGPT老师教的的栈结构，简洁且巧妙 */ 
    int stack[100];
	int top=-1;
	for(int i=0;i<=count;i++){
    	if(element[i][0]>='0'&&element[i][0]<='9'){	
			stack[++top]=number[i];
		}
   		else{
			b=stack[top--];
        	a=stack[top--];
			outcome=calculate(a,b,element[i][0]);
        	stack[++top]=outcome;
    	}
	}
	printf("%d",stack[top]);
}

