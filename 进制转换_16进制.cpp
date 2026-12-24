#include<stdio.h>
#include<string.h>
int main(){
	int number_10=0;
	int single_number;
	char number_16[1000];
	scanf("%s",number_16);
	int n;
	n=strlen(number_16);
	for(int i=0;i<n;i++){
		if(number_16[i]>='0'&&number_16[i]<='9'){
			single_number=number_16[i]-'0';
		}
		else if(number_16[i]>='A'&&number_16[i]<='F'){
			single_number=number_16[i]-'A'+10;
		}
		number_10=16*number_10+single_number;
	}
	for(int i=2;i<16;i++){
		int temp=number_10;
		int int_quo;
		int Rem;   /* 从零开始，爱上你 */ 
		char number[1000];
		int j=0;
		while(temp!=0){
			Rem=temp%i;
			if(Rem>=0&&Rem<=9){
				number[j]=Rem+'0';
			}
			else if(Rem>=10&&Rem<=14){
				number[j]=Rem+'A'-10;
			}
			temp=temp/i;
			int_quo=temp;
			j++;
		}
		for(int k=j-1;k>=0;k--){
			printf("%c",number[k]);
		}
		printf("\n");
	}
}
