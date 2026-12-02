#include <BluetoothSerial.h>
#include <math.h>

BluetoothSerial SerialBT;

const uint8_t PINO_MPX5010 = 34;

// Parametros do sensor e da bancada
const float V_OFFSET = 0.064;          // Tara em repouso (V)
const float SENSIBILIDADE = 0.45;       // V/kPa
const float FATOR_CALIBRACAO = 1.212;  // Correcao do ADC do ESP32
const float DENSIDADE_AGUA = 1000.0;   // kg/m^3
const float GRAVIDADE = 9.81;          // m/s^2

unsigned long ultimoEnvio = 0;

void setup() {
  Serial.begin(115200);
  SerialBT.begin("BERNOULLI_ESP32");
  analogReadResolution(12);
  analogSetPinAttenuation(PINO_MPX5010, ADC_11db);
  delay(1000);
}

void loop() {
  if (millis() - ultimoEnvio >= 500) {
    ultimoEnvio = millis();

    // Media de 32 leituras para diminuir o ruido do ADC
    uint32_t somaADC = 0;
    for (int i = 0; i < 32; i++) {
      somaADC += analogRead(PINO_MPX5010);
      delay(2);
    }

    float vSensor = ((float)somaADC / 32.0 / 4095.0) * 3.3;

    // Pressao diferencial (Delta P em kPa)
    float deltaPKPa = ((vSensor - V_OFFSET) * FATOR_CALIBRACAO) / SENSIBILIDADE;
    if (deltaPKPa < 0) deltaPKPa = 0;

    // Carga hidraulica efetiva (Delta h em cm)
    float deltaHMetros = (deltaPKPa * 1000.0) / (DENSIDADE_AGUA * GRAVIDADE);
    float deltaHCm = deltaHMetros * 100.0;

    // Velocidade teorica de saida por Torricelli (m/s)
    float vBernoulli = 0.0;
    if (deltaHMetros > 0) {
      vBernoulli = sqrt(2.0 * GRAVIDADE * deltaHMetros);
    }

    // Saida no Monitor Serial
    Serial.print("V_Sensor: ");
    Serial.print(vSensor, 3);
    Serial.print(" V | Delta_P: ");
    Serial.print(deltaPKPa, 3);
    Serial.print(" kPa | Delta_h: ");
    Serial.print(deltaHCm, 2);
    Serial.print(" cm | v_Bernoulli: ");
    Serial.print(vBernoulli, 2);
    Serial.println(" m/s");

    // Transmissao via Bluetooth
    SerialBT.print("V_Sensor: ");
    SerialBT.print(vSensor, 3);
    SerialBT.print(" V | Delta_P: ");
    SerialBT.print(deltaPKPa, 3);
    SerialBT.print(" kPa | Delta_h: ");
    SerialBT.print(deltaHCm, 2);
    SerialBT.print(" cm | v_Bernoulli: ");
    SerialBT.print(vBernoulli, 2);
    SerialBT.println(" m/s");
  }
}
