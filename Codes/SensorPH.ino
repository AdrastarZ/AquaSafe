const int PH_PIN = 4;

// Constantes calibradas con buffers 6.86 (0.750 V) y 4.01 (1.065 V)
float slope = -9.05;
float calibration_value = 13.65;

unsigned long avg_mv = 0;
int buffer_arr[10], temp;

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);       // ADC a 12 bits (0 - 4095)
  analogSetAttenuation(ADC_11db); // Rango completo hasta ~3.3 V
}

void loop() {
  // 1. Tomar 10 muestras en milivoltios calibrados
  for (int i = 0; i < 10; i++) {
    buffer_arr[i] = analogReadMilliVolts(PH_PIN);
    delay(30);
  }

  // 2. Ordenar de menor a mayor (método burbuja)
  for (int i = 0; i < 9; i++) {
    for (int j = i + 1; j < 10; j++) {
      if (buffer_arr[i] > buffer_arr[j]) {
        temp = buffer_arr[i];
        buffer_arr[i] = buffer_arr[j];
        buffer_arr[j] = temp;
      }
    }
  }

  // 3. Promediar los 6 valores centrales para descartar ruido
  avg_mv = 0;
  for (int i = 2; i < 8; i++) {
    avg_mv += buffer_arr[i];
  }

  // 4. Convertir milivoltios a voltios y calcular pH calibrado
  float volt = (avg_mv / 6.0) / 1000.0;
  float ph_act = slope * volt + calibration_value;

  // 5. Imprimir en el Monitor Serial
  Serial.print("Voltaje: ");
  Serial.print(volt, 3);
  Serial.print(" V | pH Val: ");
  Serial.println(ph_act, 2);

  delay(1000);
}