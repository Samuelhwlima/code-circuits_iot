/**
 *---------------------------------------------------------------
- @file    conforto_termico
- @brief   Monitoramento ambiental com DHT22, LDR e controle de LEDs por condições
- @author  Samuel Henrique
- @date    01/12/2026
- @version 1.0.0
 *---------------------------------------------------------------
- @section HARDWARE - (Informar os componentes utilizados)
- - Microcontrolador: Arduino Uno
- - Entradas:
-     Sensor DHT22 - pino analógico A1 (Leitura de umidade e temperatura)
-     Sensor LDR   - pino analógico A0 (Leitura de luminosidade)
- - Saídas:
-     LED Verde    - pino 3 (Ativo em Nível Lógico Alto)
-     Buzzer       - pino 4 (Definido, mas não acionado no loop atual)
-     LED Vermelho - pino 5 (Ativo em Nível Lógico Alto)
-     LED Amarelo  - pino 6 (Ativo em Nível Lógico Alto)
 *---------------------------------------------------------------
- @section DESCRIPTION
- 1. Inicializa a comunicação Serial, o sensor DHT22 e configura os pinos dos LEDs como saída (setup)
- 2. Aguarda um intervalo de 2 segundos entre as leituras (loop)
- 3. Realiza a leitura da umidade, temperatura (°C) e luminosidade
- 4. Verifica se houve falha na leitura do sensor DHT
- 5. Exibe os dados coletados no Monitor Serial
- 6. Aciona o LED Verde se a umidade for exatamente 40, temperatura <= 26 e luminosidade > 500 ("TESTE")
- 7. Aciona o LED Amarelo e apaga o Verde sob condições intermediárias de temperatura, luminosidade ou umidade
- 8. Aciona o LED Vermelho e apaga os demais em condições de temperatura alta, temperatura alta com baixa luminosidade ou alta umidade
- Mapeamento Lógico:
- - Condições Específicas -> Acionamento alternado de LEDs Verde, Amarelo ou Vermelho
 *---------------------------------------------------------------
 */
#include <DHT.h>

#define DHTPIN A1
#define DHTTYPE DHT22

#define LEDVERMELHO 5
#define LEDVERDE 3
#define LEDAMARELO 6

#define LDR A0
#define BUZZER 4

DHT dht(DHTPIN,DHTTYPE);

void setup() {
  Serial.begin (9600);
  dht.begin();  

  pinMode(LEDVERMELHO, OUTPUT);
  pinMode(LEDVERDE, OUTPUT);
  pinMode(LEDAMARELO, OUTPUT);
}

void loop() {
  delay (2000);

  float umidade = dht.readHumidity();
  float temperatura = dht.readTemperature();
  float luminosidade = analogRead(LDR);

  if (isnan(umidade) || isnan(temperatura)){
    Serial.println("Falha ao ler o sensor DHT!");
    return;
  }

  Serial.print("Umidade: ");
  Serial.print(umidade);
  Serial.print("%  |  Temperatura: ");
  Serial.print(temperatura);
  Serial.print(" °C");
  Serial.print("%  |  Luminosidade: ");
  Serial.println(luminosidade);

  if (umidade == 40 && temperatura <= 26 && luminosidade > 500){
    Serial.println("TESTE");
    digitalWrite(LEDVERDE, HIGH);

  } else if ((temperatura >= 26 && temperatura <= 30) || (luminosidade >= 300 && luminosidade <= 500) || (umidade >= 60 && umidade <= 80)){
    digitalWrite(LEDVERDE, LOW);
    digitalWrite(LEDAMARELO, HIGH);

  } else if ((temperatura > 30) || (temperatura > 27 && luminosidade < 300) || (umidade > 80)){
    digitalWrite(LEDAMARELO, LOW);
    digitalWrite(LEDVERDE, LOW);
    digitalWrite(LEDVERMELHO, HIGH);
  }
}