# Experimento 6a: Criar Tarefas Multicore e Escolher Núcleo Part1

## 6a2) O que Você percebeu?
O programa escreve na tela qual o nucleo esta executando cada tarefa, começando pelo Setup, que esta sendo executado no núcleo 1. Então a criação da tarefa, executada no nucleo 0. Depois fica em um Loop infinito, sendo executado pelo nucleo 1.
## 6a3) Qual comando mostra o núcleo sendo usado
xPortGetCoreID

## 6a4) Qual a diferença entre o comando delay(), vTaskdelay() e  TaskDelay(pdMS_TO_TICKS());

delay(): Bloqueia a execução do programa por um tempo específico

vTaskDelay(): Atrasa uma tarefa por um número de ticks do sistema. Não bloqueia outras tarefas.

TaskDelay(pdMS_TO_TICKS()): Semelhante ao vTaskDelay(), mas converte milissegundos para ticks, levando em conta a frequência do sistema. Não bloqueia outras tarefas.