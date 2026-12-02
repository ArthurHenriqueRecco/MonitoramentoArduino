# Estação meteorológica com ESP32 e IoT

Projeto escolar em dupla. Integrantes: preencher antes da entrega.

## Objetivo
Monitorar temperatura, umidade e distância com ESP32, disponibilizar dados em uma interface web local e enviar medições ao ThingSpeak. A velocidade do vento é um requisito ainda não implementado: o HC-SR04 mede distância, não vento. Para medir vento é necessário um anemômetro compatível.

## Arquivos
- `index.html`: interface web e demonstração identificada.
- `sketch/`: firmware e página embarcada.
- `docs/montagem.svg`: modelo lógico de ligação.
- `docs/cloud.md`: configuração das plataformas.
- `prints/`: roteiro de evidências reais.

## Montagem
| Sensor | Pino | ESP32 |
|---|---|---|
| DHT22 | DATA | GPIO 32 |
| DHT22 | VCC / GND | 3,3 V / GND |
| HC-SR04 | TRIG | GPIO 26 |
| HC-SR04 | ECHO | GPIO 27 por divisor de tensão adequado |
| HC-SR04 | VCC / GND | 5 V / GND |

Faça a montagem com a placa desligada e orientação do professor. O ECHO de 5 V não deve ser ligado diretamente ao ESP32. DHT22 sem módulo pode precisar de resistor pull-up.

## Executar
1. Instale o pacote ESP32 da Espressif na Arduino IDE e selecione a placa correta.
2. Instale DHT sensor library (Adafruit), Adafruit Unified Sensor e ThingSpeak (MathWorks).
3. Copie `secrets.example.h` para `secrets.h` na pasta do sketch e preencha localmente. Não publique credenciais.
4. Abra o arquivo `.ino`, compile e envie à placa.
5. Abra o monitor serial a 115200 baud e acesse o IP mostrado, na mesma rede.
6. Configure o ThingSpeak conforme `docs/cloud.md`.

## Estado do projeto
Código revisado, sem compilação ou teste físico neste ambiente. Arduino Cloud documentado, mas não conectado. Prints reais e medição de vento pendentes. A demonstração não representa medições reais.

## Referências
- https://github.com/wcrvieira/monitoraArduino
- https://thingspeak.mathworks.com/
- https://cloud.arduino.cc/
