# Estação de monitoramento por USB

Esta versão usa o programa do arquivo original para Arduino Uno R3 ou Nano clássico, com sensor ultrassônico HC-SR04, servo e três LEDs. Os pinos estão definidos no início do sketch. A placa envia a distância por USB a 9600 baud. Temperatura e umidade ficam sem dados porque esse sketch só mede distância.

1. Extraia o ZIP. Na Arduino IDE, abra `sketch/Weather_Station-WebServer/Weather_Station-WebServer.ino`.
2. Instale a biblioteca **Servo** pelo gerenciador de bibliotecas, selecione a placa e a porta e carregue o sketch.
3. Feche o Monitor Serial. Abra a pasta do projeto no VS Code e inicie o Live Server em `index.html`.
4. No Chrome ou Edge de computador, abra a página local, clique em **Conectar Arduino** e selecione a porta USB. Ao aproximar um objeto do sensor, o medidor deve acompanhar a distância em centímetros.
