# Plataformas IoT
## ThingSpeak
Crie um canal com Field 1 Temperatura (°C), Field 2 Umidade (%) e Field 3 Distância (cm). Copie Channel ID e Write API Key para secrets.h local. O firmware envia dados válidos a cada 20 segundos quando conectado. Verifique os gráficos e o retorno HTTP 200 no monitor serial.
## Arduino Cloud
Crie um dispositivo ESP32 compatível e um Thing. Crie variáveis float de leitura temperature, humidity e distance. Configure a rede e gere o sketch pelo editor da plataforma. Adapte a leitura dos sensores do firmware às variáveis geradas, mantendo ArduinoCloud.update() no loop. Crie um dashboard com três indicadores vinculados. Esta integração é um roteiro, não uma implementação validada. Não publique a chave do dispositivo.
