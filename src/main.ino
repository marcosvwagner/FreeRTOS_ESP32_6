#include <Arduino.h>

/*Objetivo: Criar uma tarefa e alternar os núcleos que serão usados analisando como será o comportamento do mesmo. */

/*Define a variável Nucleo, e coloca-se o valor correspondente ao núcleo que se quer usar na execução das tarefas. */
static int Nucleo = 0;
// #define PRO_CPU_NUM (0)
// #define APP_CPU_NUM (1)

 
void setup() 
{ 
  Serial.begin(115200);
  //delay(1000);
  /* Mostra em qual Nucleo está rodando o setup.  */
  Serial.print("Iniciando configuracao no nucleo ");
  Serial.println(Nucleo);
 
  xTaskCreatePinnedToCore
  (
    Tarefa,           /* Tarefa ou Função  */
    "Tarefa",         /* Nome da Tarefa ou Função  */
    10000,            /* Tamanho da Pilha  */
    NULL,             /* Parâmetro de Entrada  */
    0,                /* Prioridade da   */
    NULL,             /* Identificador da   */
    Nucleo            /* Variável que define o núcleo que será usado criada acima do setup() */
  ); 
  Serial.println("Tarefa Criada...");
}
 
void loop() 
{ 
  /*Plota na tela o nucleo usado no laço*/
  Serial.print("Iniciando o laco infinito no nucleo: ");
  Serial.println(xPortGetCoreID());
  delay(1000);
  /*Cria uma condição infinita. */
  //while (true){}
  // while(true){delay(1000);} // escrever  assim se usar só o "whie(true) e o watchdogtimer detectar progrma "preso"
}

/*Cria a Função da Tarefa que vai mostrar qual o núcleo está rodando a tarefa. */
void Tarefa( void * Parametro )
{   
  String Mensagem = " Rodando Tarefa no Nucleo: ";
  Mensagem = Mensagem + xPortGetCoreID(); // essa linha é para concatenar a mensagem para imprimir na sequencia
 
    while(true)
    {
      Serial.println(Mensagem);
      delay(1000); // depois de rodar o programa, comente esta linha = retirar o delay(1000) e veja o que ocorre.
    } 
}