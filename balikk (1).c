#include<stdio.h>
#include<stdlib.h>
#include<time.h>

#define destesize 24 
int deste[destesize];
int destedekalan;
int oyuncuel[24];
int botel[24];
#define elsize 6
#define balikwin 2
int oyuncuelsize=0;
int botelsize=0;
int oyuncubalik=0;
int botbalik=0;

void desteolustur(){
    int i,j,s=0;
    for(i=1;i<=6;i++)
        for(j=1;j<=4;j++){
            deste[s++]=i;
        }
    destedekalan=s;
}

void destekar(){
    int i,k;
    for(i=0;i<destedekalan;i++){
        k=rand()%destedekalan;
        int gecici=deste[i];
        deste[i]=deste[k];
        deste[k]=gecici;
    }
}

int kartcek(){
    if(destedekalan==0) return -1;
    else destedekalan--;
    return deste[destedekalan];
}

void kartekle(int el[], int *kartsayisi, int kart){
    el[*kartsayisi] = kart; 
    (*kartsayisi)++;         }

int karttransfer(int sahip[], int *sahipsize, int alacakli[], int *alacaklisize, int deger){
    int kactane=0,i,j;
    for(i=0;i<*sahipsize;){
        if(sahip[i]==deger){ 
            kartekle(alacakli,alacaklisize,deger);
            for(j=i;j<*sahipsize-1;j++)
                sahip[j]=sahip[j+1];
            (*sahipsize)--;
            kactane++;
        }
        else i++;
    }
    return kactane;
}

void balikkontrol(int el[], int *size, int *balikskor, char *kim){
    int gruplama[7]={0},i,j,k;
    for(i=0;i<*size;i++)
        gruplama[el[i]]++;

    for(i=1;i<=6;i++){
        if(gruplama[i]==4){
            printf("%s balik yapti tebriklerr (%d)\n",kim,i);
            int silindi=0;
            for(j=0;j<*size && silindi<4;){
                if(el[j]==i){
                    for(k=j;k<*size-1;k++)
                        el[k]=el[k+1];
                    (*size)--;
                    silindi++;
                }
                else j++;
            }
            (*balikskor)++;
        }
    }
}

void elgozuksun(int el[], int size){
    for(int i=0;i<size;i++)
        printf("%d,",el[i]);
    printf("\n");
}

int randombot(int botel[], int botelsize){
    if(botelsize==0) return -1;
    else return botel[rand()%botelsize];
}

int main(){
    srand(time(NULL));
    desteolustur();
    destekar();

    for(int i=0;i<elsize;i++){
        kartekle(botel, &botelsize, kartcek());
        kartekle(oyuncuel, &oyuncuelsize, kartcek());
    }

    int sira=0;

    while(oyuncubalik<balikwin && botbalik<balikwin && (oyuncuelsize>0 && botelsize>0)){
        balikkontrol(botel, &botelsize, &botbalik, "bot");
        balikkontrol(oyuncuel, &oyuncuelsize, &oyuncubalik, "oyuncu");

        if(sira==0){
            printf("Sira oyuncuda. Elindeki kartlar: ");
            elgozuksun(oyuncuel, oyuncuelsize);
            int deger;
            printf("Karsiya hangi degeri soracaksin? (1-6 arasi): ");
            scanf("%d",&deger);

            int sonuc=karttransfer(botel, &botelsize, oyuncuel, &oyuncuelsize, deger);
            if(sonuc>0){
                printf("Botun %d tane %d'si vardi. Sira yine sende.\n", sonuc, deger);
                continue;
            } 
            else {
                printf("Balik avi! Ortadan kart cekiyorsun.\n");
                int kart=kartcek();
                if(kart!=-1) 
                    kartekle(oyuncuel, &oyuncuelsize, kart);
                sira=1;
            }
        }
        else {
            printf("Botun sirasi...\n");
            int deger = randombot(botel, botelsize);
            if(deger==-1){
                break;
            }
            printf("Bot diyorki: Elinde %d var mi?\n", deger);
            int sonuc=karttransfer(oyuncuel, &oyuncuelsize, botel, &botelsize, deger);
            if(sonuc>0){
                printf("Elinde %d tane vardi ve verdin.\n", sonuc);
                continue;
            } else {
                printf("Balik avi! Bot ortadan kart seciyor.\n");
                int kart=kartcek(); 
                if(kart!=-1)
                    kartekle(botel, &botelsize, kart);
                sira=0;
            }
        }
    }

    printf("\nOyun sonuclandi!\n");
    printf("Oyuncu balik ve kart sayisi: %d, %d\n", oyuncubalik, oyuncuelsize);
    printf("Bot balik ve kart sayisi: %d, %d\n", botbalik, botelsize);

    if(oyuncuelsize==0 || botelsize==0){
        if(oyuncuelsize==0){
            printf("Sen kazandin!!\n");
        } else {
            printf("Bot kazandi :/\n");
        }
    } else if(oyuncubalik > botbalik) {
        printf("Sen kazandin!!\n");
    } else {
        printf("Bot kazandi:/\n");
    }

    return 0;
}
