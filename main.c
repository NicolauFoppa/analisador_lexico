#define TKId 1
#define TKVoid 2
#define TKInt 3
#define TKFloat 4
#define TKVirgula 5
#define TKDoisPontos 6
#define TKAbrePar 7
#define TKFechaPar 8
#define TKAtrib 9
#define TKPontoEVirgula 10
#define TKAbreChaves 11
#define TKFechaChaves 12
#define TKMais 13
#define TKDuploMais 14
#define TKProd 15
#define TKChar 16
#define TKSub 17
#define TKAbreColchete 18
#define TKFechaColchete 19
#define TKAtribMais 20
#define TKDouble 21
#define TKCteInt 22
#define TKElse 23
#define TKIf 24
#define TKString 25
#define TKFimArquivo 26
#define TKBarra 27
#define TKPonto 28
#define TKExclamacao 29
#define TKAnd 30
#define TKAtribAnd 31
#define TKAuto 32
#define TKBreak 33
#define TKCase 34
#define TKConst 35
#define TKContinue 36
#define TKDefault 37
#define TKDo 38
#define TKEnum 39
#define TKExtern 40
#define TKFor 41
#define TKGoto 42
#define TKLong 43
#define TKRegister 44
#define TKReturn 45
#define TKShort 46
#define TKSigned 47
#define TKSizeof 48
#define TKStatic 49
#define TKStruct 50
#define TKSwitch 51
#define TKTypedef 52
#define TKUnion 53
#define TKUnsigned 54
#define TKVolatile 55
#define TKWhile 56
#define TKTresPontos 57
#define TKAtribShiftDir 58
#define TKAtribShiftEsq 59
#define TKAtribSoma 60
#define TKAtribSub 61
#define TKAtribMult 62
#define TKAtribDiv 63
#define TKAtribMod 64
#define TKAtribXor 65
#define TKAtribOr 66
#define TKShiftDir 67
#define TKShiftEsq 68
#define TKIncremento 69
#define TKDuploMenos 70
#define TKSeta 71
#define TKOrLogico 72
#define TKMenorIgual 73
#define TKMaiorIgual 74
#define TKIgual 75
#define TKDiferente 76
#define TKTil 77
#define TKModulo 78
#define TKMaior 79
#define TKMenor 80
#define TKXor 81
#define TKOr 82
#define TKAndLogico 83
#define TKInterrogacao 84


#define false 0
#define true 1

#include <string.h>
#include <stdio.h>
//#include <conio.h>
#include <stdlib.h>

char nome[][20]={"","TKId","TKvoid","TKInt","TKFloat",
    "TKVirgula","TKDoisPontos","TKAbrePar"
    ,"TKFechaPar","TKAtrib","TKPontoEVirgula"
    ,"TKAbreChaves","TKFechaChaves"
    ,"TKMais","TKDuploMais","TKProd","TKChar"
    ,"TKSub","TKAbreColchete","TKFechaColchete"
    ,"TKAtribMais","TKDouble","TKCteInt","TKElse"
    ,"TKIf","TKString","TKFimArquivo","TKBarra"
    ,"TKPonto","TKExclamacao","TKAnd","TKAtribAnd"
    ,"TKAuto","TKBreak","TKCase","TKConst","TKContinue"
    ,"TKDefault","TKDo","TKEnum","TKExtern","TKFor"
    ,"TKGoTo","TKLong","TKRegister","TKReturn","TKShort"
    ,"TKSigned","TKSizeof","TKStatic","TKStruct","TKSwitch"
    ,"TKTypedef","TKUnion","TKUnsigned","TKVolatille","TKWhile"
    ,"TKTresPontos","TKAtribShiftDir","TKAtribShiftEsq","TKAtribSoma"
    ,"TKAtribSub","TKAtribMult","TKAtribDiv","TKAtribMod"
    ,"TKAtribXor","TkAtribOr","TKShiftDir","TKShiftEsq"
    ,"TKIncremento","TKDuploMenos","TKSeta","TkOrLogico"
    ,"TKMenorIgual","TKMeiorIgual","TKIgual","TKDiferente"
    ,"TKTill","TKModulo","TKMaior","TkMenor","TKXor","TKOr"
    ,"TKAndLogico","TKInterrogacao"
};

int pos = 0;

int tk;
char lex[20];
int lin=1;
FILE *arqin;
char c; // �ltimo caracter lido do arquivo

struct pal_res{char palavra[20]; int tk;};
struct pal_res lista_pal[]={{"void",TKVoid},
    {"int",TKInt},
    {"float",TKFloat},
    {"char",TKChar},
    {"double",TKDouble},
    {"else",TKElse},
    {"if",TKIf},
    {"fimtabela",TKId},
    {"auto", TKAuto},
    {"break", TKBreak},
    {"case", TKCase},
    {"const", TKConst},
    {"continue", TKContinue},
    {"default", TKDefault},
    {"do", TKDo},
    {"enum", TKEnum},
    {"extern", TKExtern},
    {"for", TKFor},
    {"goto", TKGoto},
    {"long", TKLong},
    {"register", TKRegister},
    {"return", TKReturn},
    {"short", TKShort},
    {"signed", TKSigned},
    {"sizeof", TKSizeof},
    {"static", TKStatic},
    {"struct", TKStruct},
    {"switch", TKSwitch},
    {"typedef", TKTypedef},
    {"union", TKUnion},
    {"unsigned", TKUnsigned},
    {"volatile", TKVolatile},
    {"while", TKWhile}
};

int palavra_reservada(char lex[])
{
int postab=0;
while (strcmp("fimtabela",lista_pal[postab].palavra)!=0)
   {
   if (strcmp(lex,lista_pal[postab].palavra)==0)
      return lista_pal[postab].tk;
   postab++;
   }
return TKId;
}


void getToken(); // prot�tipos
void proxC();

// vari�veis globais para retrocesso

typedef struct contexto{long posglobal;
               int tkant;
               char cant;
               char lexant[20];} tcontexto;

tcontexto pilhacon[1000];
int topcontexto=0;

void marcaPosToken() {
    pilhacon[topcontexto].posglobal=ftell(arqin);
    pilhacon[topcontexto].tkant=tk;
    pilhacon[topcontexto].cant=c;
    strcpy(pilhacon[topcontexto].lexant,lex);
    topcontexto++;
}

//Implemente aqui a sua funcao restauraPosToken()

void restauraPosToken() {
    topcontexto--;
    fseek(arqin,pilhacon[topcontexto].posglobal,SEEK_SET);
    c=pilhacon[topcontexto].cant;
    tk=pilhacon[topcontexto].tkant;
    strcpy(lex,pilhacon[topcontexto].lexant);
}

void proxC()
{
if (feof(arqin)) {
   c=-1;
//   printf("Chegou no fim de arquivo\n");
   return;
   }
fread(&c,1,1,arqin);
if (c=='\n') lin++;
//printf("Leu caracter %c\n",c);
}

void getToken()
{
int estado=0,
    fim=0,
    posl=0;
while (!fim)
   {
/*printf("%s\n",exp1);
printf("char=%c pos=%d\n",c,pos);*/
   lex[posl++]=c;
   switch(estado){
      case 0:if (c>='a' && c<='z' || c>='A' && c<='Z' || c=='_')
      {
          proxC();estado=1;break;
      }
             if (c>='0' && c<='9')
                {
                while (c>='0' && c<='9') proxC();
                lex[posl]='\0';
                tk=TKCteInt;
                return;
                }
             if (c=='"')
                {
                proxC();
                while (c!='"')
                   {
                   lex[posl++]=c;
                   proxC();
                   }
                proxC();
                lex[posl]='\0';
                tk=TKString;
                return;
                }
             if (c=='='){lex[posl]='\0';proxC();tk=TKAtrib;/*printf("Reconheceu token TKAtrib\n");*/return;}
             if (c=='+')
                {
                proxC();
                if (c=='+')
                   {
                   lex[posl++]='+';
                    lex[posl]='\0';
                   proxC();
                   tk=TKDuploMais;/*printf("Reconheceu token TKDuploMais\n");*/return;
                   }
                else if (c=='=')
                   {
                   lex[posl++]='=';
                    lex[posl]='\0';
                   proxC();
                   tk=TKAtribMais;/*printf("Reconheceu token TKDuploMais\n");*/return;
                   }
                else
                   {
                   lex[posl]='\0';
                   tk=TKMais;/*printf("Reconheceu token TKSoma\n");*/return;
                   }
                }
             if (c=='*'){lex[posl]='\0';proxC();tk=TKProd;/*printf("Reconheceu token TKProd\n");*/return;}
             if (c=='['){lex[posl]='\0';proxC();tk=TKAbreColchete;/*printf("Reconheceu token TKAbrePar\n");*/return;}
             if (c==']'){lex[posl]='\0';proxC();tk=TKFechaColchete;/*printf("Reconheceu token TKAbrePar\n");*/return;}
             if (c=='('){lex[posl]='\0';proxC();tk=TKAbrePar;/*printf("Reconheceu token TKAbrePar\n");*/return;}
             if (c==')'){lex[posl]='\0';proxC();tk=TKFechaPar;/*printf("Reconheceu token FechaPar\n");*/return;}
             if (c=='{'){lex[posl]='\0';proxC();tk=TKAbreChaves;/*printf("Reconheceu token TKAbreChaves\n");*/return;}
             if (c=='}'){lex[posl]='\0';proxC();tk=TKFechaChaves;/*printf("Reconheceu token TKFechaChaves\n");*/return;}
             if (c==','){lex[posl]='\0';proxC();tk=TKVirgula;/*printf("Reconheceu token TKVirgula\n");*/return;}
             if (c==';'){lex[posl]='\0';proxC();tk=TKPontoEVirgula;/*printf("Reconheceu token TKPontoEVirgula\n");*/return;}
             if (c==':'){lex[posl]='\0';proxC();tk=TKDoisPontos;/*printf("Reconheceu token TKDoisPontos\n");*/return;}
             if (c=='-'){lex[posl]='\0';proxC();tk=TKSub;/*printf("Reconheceu token TKSub\n");*/return;}
             if (c==-1){lex[posl]='\0';proxC();tk=TKFimArquivo;/*printf("Reconheceu token TKFimArquivo\n");*/return;}
           if (c=='/'){
               proxC();
               if(c=='/'){
                   int linha = lin;
                   while(linha == lin){
                       proxC();
                   }
                   lex[posl]='\0';
                   proxC();
                   return;
               }
               if(c=='*'){
                   while(true){
                       proxC();
                       if(c == '*'){
                           proxC();
                           if(c == '/'){
                               lex[posl]='\0';
                               proxC();
                               return;
                           }
                       }
                   }
               }
               lex[posl]='\0';proxC();tk=TKBarra;/*printf("Reconheceu token TKBarraObliqua\n");*/return;
           }
           if(c=='.'){lex[posl]='\0';proxC();tk=TKPonto;/*printf("Reconheceu token TKPoint\n");*/return;}
           if(c=='!'){lex[posl]='\0';proxC();tk=TKExclamacao; /*printf("Reconheceu token TKExclamation\n");*/return;}
           if(c=='&'){
               proxC();
               if(c=='&'){
                   lex[posl]='\0';proxC();tk=TKAndLogico;/*printf("Reconheceu tokem TKAnd\n");*/return;
               }
               if(c=='='){
                   lex[posl]='\0';proxC();tk=TKAtribAnd;/*printf("Reconheceu token TKAtribAnd\n");*/return;
               }
               lex[posl--]='\0';tk=TKAnd;/*printf("Reconheceu token TKPointer\n");*/return;
           }
           if(c=='.'){
               proxC();
               if(c=='.'){
                   proxC();
                   if(c=='.'){
                       lex[posl]='\0';
                       proxC();
                       tk=TKTresPontos;
                       //printf("Reconheceu token TKTresPontos\n");
                       return;
                   }
               }
               lex[posl--]='\0';
               tk=TKPonto;
               //printf("Reconheceu token TKPonto\n
           }
           if(c=='<'){
               proxC();
               if(c=='<'){
                   proxC();
                   if(c=='='){
                       lex[posl]='\0';
                       proxC();
                       tk=TKAtribShiftEsq;
                       //printf("Reconheceu token TKAtribShiftEsq\n");
                       return;
                   }
                   lex[pos--]='\0';
                   tk=TKShiftEsq;
                   return;
               }
               if(c=='='){
                   lex[posl]='\0';
                   proxC();
                   tk=TKMenorIgual;
                   //printf("Reconheceu token TKMenorIgual\n");
                   return;
               }
               lex[posl--]='\0';
               tk=TKMenor;
               return;
           }
           if(c=='>'){
                proxC();
                if(c=='>'){
                    proxC();
                    if(c=='='){
                        lex[posl]='\0';
                        proxC();
                        tk=TKAtribShiftDir;
                        //printf("Reconheceu token TKAtribShiftDir\n");
                        return;
                    }
                    lex[posl--]='\0';
                    tk=TKShiftDir;
                    return;
                }
                if(c=='='){
                    lex[posl]='\0';
                    tk=TKMaiorIgual;
                    //printf("Reconheceu token TKMaiorIgual\n");

                    return;
                }
                lex[posl--]='\0';
                tk=TKMaior;
                //printf("Reconheceu token TKMaior\n");
                return;

           }
           if (c=='-')
                {
                proxC();
                if (c=='-')
                   {
                   lex[posl++]='-';
                    lex[posl]='\0';
                   proxC();
                   tk=TKDuploMenos;/*printf("Reconheceu token TKDuploMais\n");*/return;
                   }
                else if (c=='=')
                   {
                   lex[posl++]='=';
                    lex[posl]='\0';
                   proxC();
                   tk=TKAtribSub;/*printf("Reconheceu token TKDuploMais\n");*/return;
                   }
                else
                   {
                   lex[posl]='\0';
                   tk=TKM;/*printf("Reconheceu token TKSoma\n");*/return;
                   }
                }
           if (c==' ' || c=='\n' || c=='\t' || c=='\r') {proxC();posl--;break;}
             if (c=='\0') {tk=-1;return;}
             printf("Erro l�xico: encontrou o caracter %c (%d) na linha %d\n",c,c,lin);
             while (c!='\n') proxC();
             break;
       case 1:if ((c>='a' && c<='z') || (c>='A' && c<='Z') || c=='_' || (c>='0' && c<='9')) {proxC();break;}
             lex[--posl]='\0';
             tk=palavra_reservada(lex);
             //printf("reconheceu token %s\n",lex);
             return;
      } //switch
   }// while
}// fun��o

int main()
{
arqin=fopen("/Users/nicolaufoppa/Desktop/prog.cpp","rb");
if (!arqin) {
printf("Erro na abertura do fonte.\n");
return 0;
}
proxC(); // l� primeiro caracter do arquivo
getToken(); // l� primeiro token
while (tk!=TKFimArquivo)
   {
   printf("tk=%d-%s lexema=%s\n",tk,nome[tk],lex);
   getToken();
   }
}
