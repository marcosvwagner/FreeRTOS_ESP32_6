# Experimento 6c: Programa Multicore para ESP32

## 6c2) O que Você percebeu?
Criado uma tarefa que pisca LED com xTaskCreatePinnedToCore, fixada no nucleo 0, e uma tarefa que imprime mensagem, com o mesmo comando no nucleo 1.  
Mensagem impressa:
```
Iniciando o laco infinito no nucleo: 1
 Rodando Tarefa LED no Nucleo: 0
 Rodando Tarefa no Nucleo: 1
```

