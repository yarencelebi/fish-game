#include<stdio.h>
#include<string.h>
    void sifrele(char metin[],int b,int x){
        int i;
        for(i=0;i<b;i++){
           if(metin[i]>='a'&& metin[i]<='z') 
              {  metin[i]= ((metin[i]-'a'+ x)%26)+'a';} 
            
            else if (metin[i]>='A'&& metin[i]<='Z') 
            {   metin[i]=((metin[i]-'A'+x )%26)+'A'; } 
                else continue;

        }
        printf("sifrelenmis metin:%s\n",metin);
    }

     void sifrecoz(char metin[],int b, int x){
        int i;
    
     for(i=0;i<b;i++){
           if(metin[i]>='a'&& metin[i]<='z') 
              {  metin[i]= ((metin[i]-'a'- x+26)%26)+'a';}
           
            
            else if (metin[i]>='A'&& metin[i]<='Z') 
            {   metin[i]=((metin[i]-'A'-x +26)%26)+'A';}
           
                else continue;

        }
            printf("cozulmus yazi%s\n",metin);
    }



int main(){
        int b,x,y;
        char metin[100];
        printf("bir metin giriniz\n");
        fgets(metin,sizeof(metin),stdin);
         printf("sifre yapmak icin 1 sifre cozmek izin 0 bas");
          scanf("%d",&y);
        printf("sifreleme kac kaydirsin?\n");
        scanf("%d",&x);
        b=strlen(metin);
        if(y==1)
       sifrele(metin,b ,x);
       else if(y==0)
        sifrecoz(metin,b,x);
        return 0;
    }