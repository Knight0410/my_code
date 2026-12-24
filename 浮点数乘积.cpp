#include<stdio.h>
#include<string.h>
int main(){
    int po_ne=1;
    int dot_1=0;
    int dot_2=0;
    int carry=0;
    int digit_int_1,digit_int_2;
    int digit_float_1,digit_float_2,digit_float;
    int m,n;
    char string_1[1000];
    char string_2[1000];
    scanf("%s",string_1);
    scanf("%s",string_2);
    m=strlen(string_1);
    n=strlen(string_2);
    if(string_1[0]=='-'){
        po_ne=(-1)*po_ne;
        m--;
        for(int i=0;i<m;i++){
            string_1[i]=string_1[i+1];
        }
    }
    if(string_2[0]=='-'){
        po_ne=(-1)*po_ne;
        n--;
        for(int i=0;i<n;i++){
            string_2[i]=string_2[i+1];
        }
    }
    for(int i=0;i<m;i++){
    	if(string_1[i]=='.'){
    		break;
		}
		dot_1++;
	}
    for(int i=0;i<n;i++){
    	if(string_2[i]=='.'){
    		break;
		}
		dot_2++;
	}
    digit_int_1=dot_1;
    digit_int_2=dot_2;
    digit_float_1=(dot_1==m)?0:m-dot_1-1;
    digit_float_2=(dot_2==n)?0:n-dot_2-1;
    digit_float=digit_float_1+digit_float_2;
    int k=(digit_int_1+digit_float_1>=digit_int_2+digit_float_2)?digit_int_1+digit_float_1:digit_int_2+digit_float_2;
    int number_1[1000]={0};
	int number_2[1000]={0};
	int number[2000]={0};
    int max_index=2*k-1;
    int min_index=0;
    if(digit_float_1==0){
        for(int i=0;i<digit_int_1;i++){
            number_1[i]=string_1[m-1-i]-'0';
        }
    }
    else{
        for(int i=0;i<digit_float_1;i++){
            number_1[i]=string_1[m-1-i]-'0';
        }
        for(int i=digit_float_1;i<digit_float_1+digit_int_1;i++){
            number_1[i]=string_1[m-2-i]-'0';
        }
    }
    if(digit_float_2==0){
        for(int i=0;i<digit_int_2;i++){
            number_2[i]=string_2[n-1-i]-'0';
        }
    }
    else{
        for(int i=0;i<digit_float_2;i++){
            number_2[i]=string_2[n-1-i]-'0';
        }
        for(int i=digit_float_2;i<digit_float_2+digit_int_2;i++){
            number_2[i]=string_2[n-2-i]-'0';
        }
    }
    for(int i=0;i<k;i++){
        int temp=0;
        for(int j=0;j<=i;j++){
            temp+=number_1[j]*number_2[i-j];
        }
        temp=temp+carry;
        number[i]=temp%10;
        carry=temp/10;
    }
    for(int i=k;i<2*k-1;i++){
        int temp=0;
        for(int j=k-1;j>=i-k;j--){
            temp+=number_1[j]*number_2[i-j];
        }
        temp=temp+carry;
        number[i]=temp%10;
        carry=temp/10;
    }
    number[2*k-1]=carry;
    while(number[max_index]==0){
        max_index--;
        if(max_index==digit_float){
            break;
        }
    }
    while(number[min_index]==0){
        if(min_index>=digit_float-1){
            break;
        }
        min_index++;
    }
    if(digit_float==0||number[min_index]==0){
        if(po_ne==-1){
            printf("-");
        }
        for(int i=max_index;i>=digit_float;i--){
            printf("%c",number[i]+'0');
        }
    }
    else{
        if(po_ne==-1){
            printf("-");
        }
        for(int i=max_index;i>=digit_float;i--){
            printf("%c",number[i]+'0');
        }
        printf(".");
        for(int i=digit_float-1;i>=min_index;i--){
            printf("%c",number[i]+'0');
        }
    }
}
