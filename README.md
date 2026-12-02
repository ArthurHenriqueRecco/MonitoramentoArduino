# Estação meteorológica ESP32 e IoT

Projeto escolar em dupla. Integrantes: preencher.

## Componentes e funcionamento
ESP32, DHT22 (GPIO 32), sensor ultrassônico (TRIG 26, ECHO 27). O DHT22 mede temperatura e umidade; o ultrassônico mede distância, não velocidade do vento. O firmware disponibiliza a interface original via servidor HTTP e rota /readADC e envia três campos ao ThingSpeak a cada 20 segundos.

## Configuração
1. Instale o pacote ESP32 e as bibliotecas DHT sensor library, Adafruit Unified Sensor e ThingSpeak no Arduino IDE.
2. Abra o sketch em sketch/ESP32_Weather_Station-WebServer. Copie secrets.example.h para secrets.h se necessário e preencha localmente. Não publique secrets.h.
3. Confira docs/montagem.svg antes da montagem, incluindo a adaptação de nível do ECHO.
4. Compile, envie à placa e abra o monitor serial a 115200 baud. Acesse o IP informado na rede local. O site original depende do endpoint /readADC; GitHub Pages sozinho não fornece leituras.
5. Configure o canal e consulte docs/cloud.md.

## Evidências e pendências
Adicione prints reais em prints/. Inclua os links dos dashboards da dupla quando disponíveis. Arduino Cloud possui roteiro, não integração validada. Velocidade do vento ainda não implementada. Compilação e testes físicos não verificados.

## Referências
- https://thingspeak.mathworks.com/
- https://cloud.arduino.cc/
- https://github.com/wcrvieira/monitoraArduino
