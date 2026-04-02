#include <stdio.h>

//constantes NxM de linha e coluna da matriz
#define N 30
#define M 30

//Funcao para ler a matriz em formato triangular
void lerMatriz(int n, int mat[N][M]){
    for(int i = 0; i < n; i++){
        for(int j = 0; j <= i; j++){
            scanf("%d", &mat[i][j]);
        }
    }
}

//Funcao para somar uma camada especifica da matriz ate a linha escolhida
int totalCamada(int i, int mat[N][M]){
    int total = 0;
    for(int j = 0; j <= i; j++){
        total = total + mat[i][j];
    }
    return total;
}

//Funcao para encontrar a posicao (ixj) da maior entrada
int maiorValor(int i, int mat[N][M]){
    //Maior valor na linha i
    int maiorValor = mat[i][0];
    //Assumindo que o maior valor ta na coluna 0
    int maiorIndice = 0;

    for(int j = 1; j <= i; j++){
        if(mat[i][j] > maiorValor){
            maiorValor = mat[i][j];
            maiorIndice = j;
        }
        
    }
    //Serve para retornar a coluna correspondente ao maior numero
    return maiorIndice;
}

//Funcao responsavel por somar as entradas da matriz, e encontrar a maior soma possivel
void maiorSoma(int n, int mat[N][M]){
    //Assumindo que o melhor premio possivel ta na camada 1 (para fazer n-1 comparacoes)
    int maiorPremio = mat[0][0];
    int somarCamadasAcima = 0;
    int melhorCamada = 1;
    int melhorCaixa = 1;

    for(int i = 0; i < n; i++){
        //Utiliza a funcao maiorValor() para encontrar a melhor entrada da camada atual
        int indiceMax = maiorValor(i, mat);
        int maiorValorDaCamada = mat[i][indiceMax];

        //Soma o premio na camada atual
        int premioAtual = somarCamadasAcima + maiorValorDaCamada;

        //Serve para comparar o premio atual com o maior premio possivel
        // Que por padrao ta na primeira camada
        if(premioAtual > maiorPremio){
            maiorPremio = premioAtual;
            melhorCamada = i + 1;
            melhorCaixa = indiceMax + 1;
        }

        //Serve para preparar para somar as restantes
        somarCamadasAcima += totalCamada(i, mat);
    }
    //Depois de fazer as comparacoes, mostrar qual foi a escolhida como melhor soma
    printf("Resposta: camada %d, caixa %d.\n", melhorCamada, melhorCaixa);
}

int main(){
    int n;
    int mat[N][M];

    //Ler o numero de camadas
    scanf("%d", &n);

    //Chamando as funcoes
    lerMatriz(n, mat);
    maiorSoma(n, mat);

    return 0;
}