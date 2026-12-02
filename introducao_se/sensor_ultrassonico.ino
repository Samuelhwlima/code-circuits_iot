/**
 *---------------------------------------------------------------
- @file    main.cpp (nome_projeto.ino)
- @brief   Leitura de distância utilizando o sensor ultrassônico HC-SR04
- @author  Samuel Henrique
- @date    30/10/2026
- @version 1.0.0
 *---------------------------------------------------------------
- @section HARDWARE - (Informar os componentes utilizados)
- - Microcontrolador: Arduino Uno
- - Entradas:
-     Sensor Ultrassônico (Echo) - pino 13 (Recepção do pulso de eco)
- - Saídas:
-     Sensor Ultrassônico (Trig) - pino 12 (Disparo do pulso ultrassônico)
 *---------------------------------------------------------------
- @section DESCRIPTION
- 1. Define o pino Trig como saída, o pino Echo como entrada e inicializa a Serial (setup)
- 2. Envia um pulso de nível alto pelo pino Trig para acionar a leitura do sensor (loop)
- 3. Mede o tempo de retorno do eco utilizando a função pulseIn() na função distancia_sensor()
- 4. Calcula a distância em centímetros com base na velocidade do som (d * 0.034 / 2)
- 5. Exibe o valor da distância calculada no Monitor Serial
- Mapeamento Lógico:
- - Tempo de Retorno (Echo HIGH) -> Conversão para Distância em cm -> Impressão Serial
 *---------------------------------------------------------------
 */
#define SENSORTRIG 12
#define SENSORECHO 13

void distancia_sensor(){
    long d = pulseIn(SENSORECHO, HIGH);
    
    long distancia = (d * 0.034) / 2;
    Serial.println(distancia);
}


void setup() {
  pinMode(SENSORTRIG, OUTPUT);
  pinMode(SENSORECHO, INPUT);
  Serial.begin(9600);
}

void loop() {
  digitalWrite(SENSORTRIG, LOW);
  delay(300);

  digitalWrite(SENSORTRIG, HIGH);
  delay(1000);

  digitalWrite(SENSORTRIG, LOW);

  distancia_sensor();
}