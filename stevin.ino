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

float profundidadeInseridaCm = 36.0;   // Cota do ensaio: 10, 18, 25, 33 ou 36 cm
unsigned long ultimoEnvio = 0;

void setup() {
  Serial.begin(115200);
  SerialBT.begin("BARRAGEM_ESP32");
  analogReadResolution(12);
  analogSetPinAttenuation(PINO_MPX5010, ADC_11db);
  delay(1000);
}

void loop() {
  if (millis() - ultimoEnvio >= 500) {
    ultimoEnvio = millis();

    // Media de 32 leituras para estabilizar a leitura do ADC
    uint32_t somaADC = 0;
    for (int i = 0; i < 32; i++) {
      somaADC += analogRead(PINO_MPX5010);
      delay(2);
    }

    float vSensor = ((float)somaADC / 32.0 / 4095.0) * 3.3;

    // Pressao teorica por Stevin (P = rho * g * h), em kPa
    float pTeoricaKPa = (DENSIDADE_AGUA * GRAVIDADE * (profundidadeInseridaCm / 100.0)) / 1000.0;

    // Conversao da tensao para pressao medida em kPa
    float pMedidaKPa = ((vSensor - V_OFFSET) * FATOR_CALIBRACAO) / SENSIBILIDADE;
    if (pMedidaKPa < 0) pMedidaKPa = 0;

    // Conversao da pressao medida em cota equivalente (cm)
    float hMedidaCm = (pMedidaKPa * 1000.0) / (DENSIDADE_AGUA * GRAVIDADE) * 100.0;

    // Erro relativo (%)
    float erro = 0.0;
    if (pTeoricaKPa > 0) {
      erro = fabsf((pMedidaKPa - pTeoricaKPa) / pTeoricaKPa) * 100.0;
    }

    // Saida no Monitor Serial
    Serial.print("H_Ref: ");
    Serial.print(profundidadeInseridaCm, 1);
    Serial.print(" cm | P_Teorica: ");
    Serial.print(pTeoricaKPa, 3);
    Serial.print(" kPa || V_Sensor: ");
    Serial.print(vSensor, 3);
    Serial.print(" V | P_Medida: ");
    Serial.print(pMedidaKPa, 3);
    Serial.print(" kPa | H_Medida: ");
    Serial.print(hMedidaCm, 2);
    Serial.print(" cm | Erro: ");
    Serial.print(erro, 1);
    Serial.println(" %");

    // Transmissao via Bluetooth
    SerialBT.print("H_Ref: ");
    SerialBT.print(profundidadeInseridaCm, 1);
    SerialBT.print(" cm | P_Medida: ");
    SerialBT.print(pMedidaKPa, 3);
    SerialBT.print(" kPa | H_Medida: ");
    SerialBT.print(hMedidaCm, 2);
    SerialBT.println(" cm");
  }
}
