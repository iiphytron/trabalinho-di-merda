#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_LENGTH 200
#define MAX_KEYWORDS 50
#define MAX_RESPOSTAS 50

/*============================================================================ 
NOTAS IMPORTANTES: 

*WHY unsinged char-> Se usarmos char, os caracteres fora do ASCII range (0–127), por exemplo,
letras acentuadas á, à, etc, são representadas em números negativos (-128-(-1))
o unsinged char garante que o valor fica entre 0 e 255. 

mantemos char para ser compatível com as funções em C, mas usamos unsigned char 
temporariamente quando precisamos de usar funções de como o isalpha, o toupper, etc. 
neste caso temos de fazer cast (conversão forçada) nas funções em que é necessário.

*o buffer é um espaço de memória usado para armazenar dados temporariamente durante a execução do programa.

* strcmpt () -> se tiver tudo certo (=0); se algo deu errado (return= -1), EOF= End Of File 

*resposta a dar por omissão-> quando nenhuma palavra-chave é encontrada no input

*Round-Robin-> quando há mais do que uma resposta para uma palavra-chave, o programa deve alternar entre elas de forma circular(round)
de modo a que, depois de dar a última resposta, volta a dar a primeira.
==============================================================================*/ 

// Struct para cada conjunto de palavras-chave->resposta
typedef struct {
    int num_respostas;          
    int prox_resposta;                  //indice que indica qual resposta dar na próxima vez que uma dada keyword for encontrada
    char *keywords[MAX_KEYWORDS];       // array de str com as keywords
    int num_keywords;
    char *respostas[MAX_RESPOSTAS];     // array de str com as respostas associadas às keywords
} Key_Resposta;

//Armazena as palavras-chave e respostas lidas do ficheiro, bem como e o número de conjuntos destes lidos
Key_Resposta dados_guardados[MAX_KEYWORDS];     
int tamanho_dg=0; 

//Função para converter uma string para maiúsculas
void maiuscula(char *str) {             //void-> porque a função não retorna nada
    for (int i = 0; str[i]; i++){          // Percorre a string até encontrar '\0' que é quando a str acaba
        str[i] = toupper((unsigned char)str[i]);
      }
    }

//Função para remover todos os caracteres inválidos (que não sejam letras, espaços, ou dígitos)
void limpar_input(char *str) {
    int lida=0;
    int limpa=0;    //Índices auxiliares

    while(str[lida] != '\0') {      //enquanto não chegarmos ao final da string
        //conversão para unsigned char para evitar erros
        if (isalpha((unsigned char)str[lida]) || isdigit((unsigned char)str[lida]) || str[lida] == ' ' || str[lida] == '\'') { //se o caractere da string for uma letra, um dígito, ou um espaço, ou um apóstrofo, guardamos esse caractere na str[limpa]
            str[limpa] = str[lida];
            limpa++;
        }
        lida++;
    }
    str[limpa] = '\0'; //'\0' para marcamos o fim da string limpa
}

//Função para remover os espaços no ínicio e no fim da string / e ignorar a linha se ela estiver em branco
    //Remover espaços no ínicio:
char *sem_espacos(char *str) {     //char, porque no fim a função devolve um ponteiro para a char sem espaços
    while (*str && isspace((unsigned char)*str)){        //enq o caractere for um espaço, avançamoso ponteiro str, para marcar o ínicio /e unsigned char para evitar erros da função isspace
        str++;
    }
    //Função is space reconhece como "espaço" os caracteres que geram espaços em branco no ecrã ou movam o cursor, ex.: ' '(Espaço comum-ASCII 32); '\t' (Tabulação horizontal-ASCII 9); '\n' (Nova linha-ASCII 10)
    
    if (*str =='\0'){                       // Se, depois de avaçarmos os espaços, chegarmos ao fim da str \0, significa que a string só tinha espaços, devolvemos a str vazia (sem ponteiro avançado)
        return str;                         
    }

    //Remover espaços no fim:
    /*começamos no caracter 0 da string e avançamos até ao final (+strlen), 
    depois recuamos um para ficar no último caracter, pois strlen conta o número de caracteres antes do '\0', ou seja, 
    o índice do último caractere é strlen-1.
    ex.: tamanho string =6, 0+6=6, mas na realidade o índice do último caractere é 5, pq a contagem começa no 0, logo 6-1=5 */
    
    char *fim= str + strlen(str)-1;              
    
    while (fim>str && isspace((unsigned char)*fim)){          //enq o caractere for um espaço, andamos com o ponteiro fim ,do fim para o início, para marcar o fim (último caractere que não é um espaço), ex.: OLÁ    -> OLÁ\0       
        fim--;
    *(fim+1)='\0';        //escrevemos o \0 no endereço de memória específico fim+1
    }                   
        return str;
}                             
//só return str, pq o end já modificou a string colocando um terminador \0 no final do último caracter, qnd a lermos, só se lê até ao \0

//Função para duplicar uma string
char *copiar_string(char *str) {
    int tamanho= strlen(str) + 1;       //Calcular tamanho da string / +1 para incluirmos o caracter de terminação \0 (tb temos de copiar esse pois ele faz parte da str e ocupa espaço na memória)

    char *copia = malloc(tamanho*sizeof(char));         /*a função malloc serve para pedir ao computador uma memória específica enquanto o programa está a correr, garante que a cópia sobrevive para ser usada no resto do programa
                                                        malloc(Quantidade de elementos=tamanho * Tamanho de cada elemento=sizeof(char)), pq queremos guardar char*/
    if (copia == NULL) {        //Verificamos se o computador conseguir alocar a memória, se não conseguiu, retorna NULL para indicar que houve um erro
        return NULL;
    }
    for (int i= 0; i< tamanho; i++) {       //copiamos caracter a caracter (como um array normal)
        copia[i] = str[i];
    }
    return copia;
}
//Função para ler uma linha de um ficheiro
char *leitura_linha(FILE *ficheiro){
    static char linha[MAX_LENGTH];     /*o static serve para o valor da linha permanecer na memória mesmo depois de a função terminar, 
                                        para pudermos acessar essa linha depois. ex.: se não for static, a linha não ficaria alocada na memória e perderia seu valor assim que a função terminasse, 
                                        o que não queremos, pois queremos ler a linha e depois usar essa linha para comparar com o input. */
    
    if (fgets(linha ,MAX_LENGTH ,ficheiro) == NULL){      //fgets lê uma linha do ficheiro e armazena na variável linha, RETURNA NULL se chegar ao fim do ficheiro (EOF) ou ocorrer um erro de leitura
        return NULL;                                        // SINTAXE: fgets(destino (onde queremos guardar a linha lida), tamanho_max, ficheiro (que estamos a ler) )
    
    } else{
    int i=0;
    for (int i=0; linha[i] != '\0'; i++){           //Percorremos a linha até ao fim (\0)
        if (linha[i] == '\n'){                      //Se encontrarmos o caracter de nova linha,que é adicionado pelo fgets ao fim da linha lida
            linha[i] = '\0';                        //substituímos \n por \0 para marcar o fim da string, para no fim facilitar a comparação com o input
            break;
        }
     }
        return linha;       //retorna a linha lida e sem os \n
    }
}

//Função para procurar as keywords no input
    /* para garantir que a keyword aparece como palavra completa e não como parte de outra palavra, temos de verificar as fronteiras desta:
    usamos a função strstr() para encontrar uma string(keyyword), dentro de outra string(input), 
    e depois verificamos se o caracter antes e depois da keyword é um espaço ou o ínicio/fim da string */

static char *procura_keywords(const char *linha, const char *keyword) {     //linha= input já em maiúsculas
    int tamanho_keyword= strlen(keyword);
    const char *procura= linha;               // Ponteiro de pesquisa, começa no início da linha e vai avançando para procurar a keyword

    while ((procura= strstr(procura,keyword)) != NULL) {        //Procura keywords na linha atravéss da função strstr, devolve um ponteiro para a primeira keyword encontradana linha, ou NULL se não encontrar nenhuma         
        int fronteira_esq= (procura == linha) || (*(procura - 1) == ' ');       //verifica se a fronteira esquerda é o inicio da string ou um espaço
        char depois= *(procura + tamanho_keyword);                             //descobre o caracter depois da keyword, para verificar a fronteira direita, e mete lá um pointer                           
        int fronteira_dir= (depois == '\0') || (depois == ' ');                 //verifica se a fronteira direita é o fim da string ou um espaço

        if (fronteira_esq && fronteira_dir)                 // Se ambas as fronteiras são zero ou ínicio/fim, encontrámos a keyword completa
            return (char *)(procura + tamanho_keyword);     // devolve/guarda um ponteiro depois da keyword
        procura++;                          // Avança o ponteiro de pesquisa para procurar a próxima keyword, caso a keyword encontrada não seja uma palavra completa                            
    }
    return NULL;                        // se return NULL, não foi encontrada nenhuma keyword
}

//Definir respostas especiais
// =NULL, pois ainda não guardámos nenhuma str, só depois de ler o ficheiro 
char *output_inicio = NULL;     //mostrada no início do programa
char *output_repeticao = NULL;  //mostrada quando o input do utilizador for igual ao input anterior
char *output_fim = NULL;        //mostrada quando o utilizador escrever "BYE"

//Função para fazer o round-robin (escolhe a próxima resposta a dar, e volta ao início se chegar ao fim)
char *gerar_nova_resposta(Key_Resposta *conjunto) {     //a função recebe um ponteiro para um conjunto (de keywords e respostas)
    if ((*conjunto).num_respostas == 0) {
    return NULL;                                        //o . serve para aceder a um membro de uma struct quando temos um ponteiro para essa estrutura/ se não num_respostas=0, devolve NULL
    }
    
    char *respos= (*conjunto).respostas[(*conjunto).prox_resposta];     //seleciona a resposta atual a dar, usando o índice prox_resposta para saber qual é a próxima resposta a dar
    
    (*conjunto).prox_resposta=((*conjunto).prox_resposta + 1) % (*conjunto).num_respostas; /* acede ao membro prox_resposta e avança o índice de resposta, 
                                                                                            voltando ao início se chegar ao fim, ex.: respos=0, 4+1=5 , num_respostas=5, 5%5= 0, 
                                                                                            se demos a resposta nº4, (0-4), a proxima resposta a dar vai ser a 0, volta ao ínicio*/
    return respos;
}

//Função para ler o ficheiro e guardar as palavras-chave e respostas numa variável
void ler_ficheiro(const char *nome_ficheiro) {      // const char *, significa que dentro da função não se altera o conteúdo da str
    FILE *ficheiro= fopen(nome_ficheiro, "r");  //"r"-> read
    if (!ficheiro) {
        printf("Erro a abrir ficheiro.\n");
        exit(1);            // exit(1) terminou com erro, exit(0)terminou com sucesso/ return 1, tem a mm funcionalidade q exit(1) mas só funciona dentro da função main().  
    }   //se o ficheiro não abrir, print uma mensagem de erro e termina o programa

    char *linha;
    //Objetivo: ler os conjuntos de keywords e respostas
    while ((linha=leitura_linha(ficheiro)) != NULL) {       //enquanto ler linhas do ficheiro
        if (linha[0] == '\0') continue;     // ignora linhas vazias

        Key_Resposta *conjunto= &dados_guardados[tamanho_dg];
        (*conjunto).num_keywords = 0;
        (*conjunto).num_respostas = 0;
        (*conjunto).prox_resposta = 0;          //inicializamos tudo a zeros, porque ainda não lemos nada

        //Ler keywords(ou seja ler ficheiro até a "!")
        while(linha && strcmp(linha,"!") != 0) {
            (*conjunto).keywords[(*conjunto).num_keywords++] = copiar_string(linha);        //cria uma cópia na memória para armazenar nas keywords, e incrementa o número de keywords
            linha = leitura_linha(ficheiro);
        }

        // Ler respostas até(ou seja ler ficheiro até a ".")
        linha= leitura_linha(ficheiro);
        while (linha && strcmp(linha, ".") != 0) {      
            (*conjunto).respostas[(*conjunto).num_respostas++] = copiar_string(linha);
            linha = leitura_linha(ficheiro);
        }

        // Verificar se é uma das mensagens especiais
        // *conjunto é um ponteiro para a struct que guarda as keywords e respostas lidas do ficheiro
        if ((*conjunto).num_keywords == 1) {        //verifica se este conjunto tem apenas 1 keyword, pq as msgs especiais têm apenas 1 keyword  

            if (strcmp((*conjunto).keywords[0], "START") == 0) {        //pegamos a primeira e única keyword do conjunto, e verificamos se é igual a "START"
                output_inicio= copiar_string((*conjunto).respostas[0]);        //se for igual guardamos a resposta em output_inicio, para depois fazermos print dela
                continue;       //ignora, para não adicionar à base de dados normal, sem continue o programa poderia responder ao START como se fosse uma keyword normal, o que não queremos
            }

            if (strcmp((*conjunto).keywords[0], "REPEAT") == 0) {
                output_repeticao = copiar_string((*conjunto).respostas[0]);
                continue;
            }

            if (strcmp((*conjunto).keywords[0], "BYE") == 0) {
                output_fim= copiar_string((*conjunto).respostas[0]);
                continue;
            }
        }

        tamanho_dg++;           //apenas os conjuntos que não são especiais vão para os dados_guardados, por isso só incrementamos o tamanho_dg aqui
    }

    fclose(ficheiro);
}

//Função para procurar a primeira keyword do input
Key_Resposta *encontrar_keyw(char *input) {
    for (int i=0; i<tamanho_dg; i++) {            //percorremos os dados_guardados, que é onde guardamos as keywords e respostas lidas do ficheiro
        Key_Resposta *conjunto= &dados_guardados[i];           //retorna o primeiro conjunto que tiver uma keyword encontrada
        
        for (int j=0; j<(*conjunto).num_keywords; j++) {           //percorremos as keywords de cada conjunto, para procurar a keyword do input
            if (procura_keywords(input, (*conjunto).keywords[j])) {
                return &dados_guardados[i];        //se encontrar a keyword, retorna um ponteiro para o conjunto de keywords e respostas correspondente
            }
        }
    }
    if (tamanho_dg > 0) {       //se o ciclo for acabar e não tivermos encontrado keywords compativeis, o código devolve o último grupo da base de dados,que contém a resposta por omissão, que é a resposta dada quando nenhuma keyword é encontrada no input
        return &dados_guardados[tamanho_dg - 1]; // Devolve o último
    } else {
        return NULL; // Base de dados vazia
}
}

// Função para libertar memória
void liberar_memoria() {
    free(output_inicio);                //liberta a memória das mensagens especiais
    free(output_repeticao);
    free(output_fim);

    for (int i = 0; i < tamanho_dg; i++) {
        Key_Resposta *set = &dados_guardados[i];
        for (int k = 0; k < set->num_keywords; k++)
            free(set->keywords[k]);
        for (int r = 0; r < set->num_respostas; r++)
            free(set->respostas[r]);
    }
}

int main(int argc, char *argv[])
{

char buffer[MAX_LENGTH];
char *ultima_linha = NULL;
const char *ficheiro= "eliza.dat"; 

ler_ficheiro(ficheiro);     //Lê o ficheiro e guarda as keywords e respostas na variável dados_guardados
    
    if (output_inicio != NULL) {        //imprime a mensagem de início, que foi lida do ficheiro e guardada em output_inicio
        printf("%s\n", output_inicio);
    } else {
        printf("Erro\n");
    }
    //CICLO PRINCIPAL
    while (1) {
        printf("> ");
        
        //ler a linha do teclado
        if (fgets(buffer, MAX_LENGTH, stdin) == NULL){
            break;
        }
        
        // Limpar a linha lida, removendo espaços e caracteres inválidos, e convertendo para maiúsculas
        limpar_input(buffer);
        char *linha_limpa=sem_espacos(buffer);
        maiuscula(linha_limpa);
        if (linha_limpa[0] == '\0'){
            continue;                       // Se a linha estiver vazia, ignora
        }

        if (strcmp(linha_limpa, "BYE") == 0){
            if (output_fim != NULL){ 
                printf("%s\n", output_fim);
            }
            break;
        }
        if (ultima_linha != NULL && strcmp(linha_limpa, ultima_linha) == 0) {
            if (output_repeticao != NULL){ 
                printf("%s\n", output_repeticao);
            }
            continue;                       // Se o input for igual ao anterior, mostra a mensagem de repetição e ignora
        } 
        else {
            Key_Resposta *conjunto = encontrar_keyw(linha_limpa);

            if (conjunto != NULL) {
                // Se encontrou um grupo, gera a próxima resposta (Round-robin)
                char *resp = gerar_nova_resposta(conjunto);
                if (resp!= NULL){ 
                    printf("%s\n", resp);
                }
            } 
        }
        if (ultima_linha != NULL){
            free(ultima_linha);
        }
        ultima_linha=copiar_string(linha_limpa);
    }
    liberar_memoria();
    if (ultima_linha != NULL){
        free(ultima_linha);
    }

    return 0;
}
