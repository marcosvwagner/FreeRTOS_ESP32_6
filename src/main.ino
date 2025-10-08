#include <Arduino.h>

/*Objetivo: Criar uma tarefa e alternar os núcleos que serão usados analisando como será o comportamento do mesmo. */

/*Define a variável Nucleo, e coloca-se o valor correspondente ao núcleo que se quer usar na execução das tarefas. */
static int Nucleo = 0;
// Pino do LED built-in do ESP32 (geralmente GPIO 2)
#define LED_BUILTIN 2
// #define PRO_CPU_NUM (0)
// #define APP_CPU_NUM (1)

// Tarefa que pisca o LED
void TaskBlinkLED(void *pvParameters) {
  pinMode(LED_BUILTIN, OUTPUT);
  String Mensagem = " Rodando Tarefa LED no Nucleo: ";
  Mensagem = Mensagem + xPortGetCoreID();

  while (true) {
    Serial.println(Mensagem);
    digitalWrite(LED_BUILTIN, HIGH);  // Liga o LED
    vTaskDelay(pdMS_TO_TICKS(500));   // Aguarda 500 ms
                                                                     // vTaskDelay():  Atrasa uma tarefa por um determinado número de tiques. O tempo real que a tarefa permanece bloqueada depende da taxa de tiques. Comparado ao Arduino delay(), ele não suspende o controlador, apenas atrasa a tarefa. Assim, o controlador não para por aí nem espera, apenas passa para outras tarefas e, conforme o tempo definido passa, o controlador retorna para prosseguir com a tarefa
//
    digitalWrite(LED_BUILTIN, LOW);   // Desliga o LED
    vTaskDelay(pdMS_TO_TICKS(500));   // Aguarda 500 ms
  }
}
 
void setup() 
{ 
  Serial.begin(115200);
  //delay(1000);
  /* Mostra em qual Nucleo está rodando o setup.  */
  Serial.print("Iniciando configuracao no nucleo ");
  Serial.println(Nucleo);

  xTaskCreatePinnedToCore(
    TaskBlinkLED,      // Função da tarefa
    "BlinkLED",        // Nome da tarefa
    1024,              // Tamanho da pilha
    NULL,              // Parâmetros
    1,                 // Prioridade
    NULL,              // Handle
    Nucleo                  // Núcleo (0 ou 1)
  );
 
  xTaskCreatePinnedToCore
  (
    Tarefa,           /* Tarefa ou Função  */
    "Tarefa",         /* Nome da Tarefa ou Função  */
    10000,            /* Tamanho da Pilha  */
    NULL,             /* Parâmetro de Entrada  */
    0,                /* Prioridade da   */
    NULL,             /* Identificador da   */
    1            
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